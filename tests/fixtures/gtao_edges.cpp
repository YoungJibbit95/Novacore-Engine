// Used by check_gtao_edges.py. First exercise the existing GTAO regressions
// with the candidate selected. Then compare both kernels on the same virtual
// depth attachment, independently projected in double precision.
#define NOVACORE_GTAO_EDGE_CONTACTS 1
#include "gtao_regression.inc"
#undef NOVACORE_GTAO_EDGE_CONTACTS

namespace {
namespace probe {
enum class Depth { D24, D32 };
struct Scene {
    Depth format = Depth::D32;
    double z = 4;
    vec2 tilt{}, shift{};
    vec2 axis{0, 1};
    double start = 0.5, width = 1, height = 0;
    bool clear = false;
} scene;

void reset(int width = 1921, int height = 1081, float scale = .72f) {
    scene = {};
    extent = {width, height};
    receiver = extent / 2;
    settings = {};
    settings.rayScale = {scale * width / height, scale};
}

float sampleDepth(ivec2 p) {
    check(!any(lessThan(p, ivec2(0))) && !any(greaterThanEqual(p, extent)), "depth read outside attachment");
    const double x = p.x - receiver.x - double(scene.shift.x);
    const double y = p.y - receiver.y - double(scene.shift.y);
    const double along = x * scene.axis.x + y * scene.axis.y;
    const bool band = along >= scene.start && along < scene.start + scene.width;
    if (band && scene.clear) return 1.f;
    // Intersect a tilted plane or a parallel strip with the view ray.
    const double dx = 2 * x * settings.rayScale.x / extent.x;
    const double dy = 2 * y * settings.rayScale.y / extent.y;
    const double denom = 1 - dx * scene.tilt.x - dy * scene.tilt.y;
    if (denom <= 0) return 1.f;
    const double z = (scene.z - (band ? scene.height : 0)) / denom;
    const double nearZ = settings.nearPlane, farZ = settings.farPlane;
    if (z >= farZ || z < nearZ) return 1.f;
    const double raw = farZ * (z - nearZ) / (z * (farZ - nearZ));
    if (scene.format == Depth::D24) return float(std::round(raw * 16777215.) / 16777215.);
    return float(raw);
}

ivec2 visited[18];
int duplicates;
vec4 texelFetch(int, ivec2 p, int) {
    if (fetches >= 18) {
        check(false, "exceeded the eighteen horizon fetches");
        return vec4(1);
    }
    for (int i = 0; i < fetches; ++i) {
        if (!any(visited[i] != p)) {
            ++duplicates;
            break;
        }
    }
    visited[fetches++] = p;
    return {sampleDepth(p), 0, 0, 0};
}

vec4 textureGather(int, vec2 at, int) {
    ++gathers;
    vec2 p = at * vec2(extent) - .5f;
    ivec2 base = {int(std::floor(p.x)), int(std::floor(p.y))};
    return {sampleDepth(base + ivec2{0, 1}), sampleDepth(base + 1),
            sampleDepth(base + ivec2{1, 0}), sampleDepth(base)};
}

namespace control {
#define NOVACORE_GTAO_EDGE_CONTACTS 0
#include "gtao_kernel.inc"
#undef NOVACORE_GTAO_EDGE_CONTACTS
}
namespace edges {
#define NOVACORE_GTAO_EDGE_CONTACTS 1
#include "gtao_kernel.inc"
#undef NOVACORE_GTAO_EDGE_CONTACTS
}
#if defined(GTAO_HAS_REFERENCE)
namespace original {
#include "gtao_original.inc"
}
#endif

struct Result {
    float darkening;
    int fetchCount, gatherCount, repeats;
};

Result read(void (*shader)()) {
    uv = (vec2(receiver) + .5f) / vec2(extent);
    fetches = gathers = duplicates = 0;
    factor = vec4(-1);
    shader();
    check(factor.r >= .21999f && factor.r <= 1.f && factor.r == factor.g && factor.g == factor.b &&
          factor.a == 1.f, "finite, bounded visibility with neutral alpha");
    check(gathers <= 2 && fetches <= 18, "two gathers plus eighteen fetches");
    return {1.f - factor.r, fetches, gathers, duplicates};
}

struct Pair { Result a, b; };
Pair compare() {
    Pair result{read(control::shade), read(edges::shade)};
#if defined(GTAO_HAS_REFERENCE)
    const auto old = read(original::shade);
    check(old.darkening == result.a.darkening && old.fetchCount == result.a.fetchCount &&
          old.gatherCount == result.a.gatherCount && old.repeats == result.a.repeats, "control diverged from reference");
#endif
    check(result.b.fetchCount <= result.a.fetchCount && result.b.gatherCount <= result.a.gatherCount,
          "candidate added a depth read");
    check(result.b.repeats == 0, "a horizon texel supported itself");
    return result;
}

void checkAdjacent() {
    reset();
    scene.height = .025;
    const double footprint = 2. * settings.rayScale.y * (scene.z - scene.height) / extent.y;
    const double h = scene.height - .002;
    // Independent cosine-weighted integral over one 45 degree sector at
    // a known physical step. Here the contact proximity is exactly one.
    const double expected = .125 * h * h / (scene.height * scene.height + footprint * footprint);
    for (float direction : {-1.f, 1.f}) {
        scene.axis = {0, direction};
        const auto horizontal = compare();
        scene.axis = {direction, 0};
        const auto vertical = compare();
        const float gapA = abs(horizontal.a.darkening - vertical.a.darkening);
        const float gapB = abs(horizontal.b.darkening - vertical.b.darkening);
        check(horizontal.a.darkening < .001f, "control exposes the missing horizontal contact");
        check(std::abs(horizontal.b.darkening - expected) < .002, "adjacent contact sector integral");
        check(gapB + .06f < gapA, "one-pixel contact anisotropy");
        std::printf("25 mm adjacent contact %+.0f, horizontal %.6f -> %.6f, vertical %.6f -> %.6f\n",
                    direction, horizontal.a.darkening, horizontal.b.darkening,
                    vertical.a.darkening, vertical.b.darkening);
    }
    scene.axis = {0, 1};
    for (double height : {-.3, .001, .21, 1.1}) {
        scene.height = height;
        check(compare().b.darkening < .001f, "adjacent contact rejected outside its physical interval");
    }
    scene.clear = true;
    check(compare().b.darkening < .001f, "clear neighbor is not a contact");
}

void checkMotion() {
    reset();
    scene.axis = {1, 0};
    scene.start = 1.75;
    scene.width = .5;
    scene.height = .30;
    float lowA = 1, lowB = 1, highA = 0, highB = 0;
    for (int i = 0; i < 8; ++i) {
        scene.shift = phase(i);
        const auto [a, b] = compare();
        lowA = min(lowA, a.darkening);
        lowB = min(lowB, b.darkening);
        highA = max(highA, a.darkening);
        highB = max(highB, b.darkening);
    }
    check(highB > .04f && highB - lowB < .8f * (highA - lowA), "reduce slat flicker without erasing it");
    std::printf("slat, eight jitter phases, peak-to-peak %.6f -> %.6f\n", highA - lowA, highB - lowB);
    scene.shift = 0;
    scene.width = 60;
    scene.start = 1.5;
    const auto wall = compare();
    check(wall.b.darkening > .35f && abs(wall.b.darkening - wall.a.darkening) < .001f, "supported wall preserved");

    reset();
    scene.height = .025;
    // Move through the exact point where the oblique inner tap changes
    // from two rows away to one. Keep the strip fixed in projected pixels.
    const double boundary = .95 * extent.y * .055 * std::sqrt(.75) / (3. * settings.rayScale.y);
    scene.z = boundary * .999;
    const auto before = compare();
    scene.z = boundary * 1.001;
    const auto after = compare();
    const float jumpA = abs(after.a.darkening - before.a.darkening);
    const float jumpB = abs(after.b.darkening - before.b.darkening);
    check(jumpB + .015f < jumpA, "smooth inner ring transition with distance");
    std::printf("projected row transition at %.3f m, jump %.6f -> %.6f\n", boundary, jumpA, jumpB);
}

void checkMovingSilhouettes() {
    // Translate a half-pixel-wide foreground slat over a fixed receiver.
    // Its height is outside the contact region. Do not lose any frame in
    // which a visible sample originally contributed to the horizon.
    reset();
    scene.height = .30;
    scene.width = .5;
    for (vec2 axis : {vec2{1, 0}, vec2{0, 1}, vec2{.6f, .8f}, vec2{-.6f, .8f}}) {
        scene.axis = axis;
        float variationA = 0, variationB = 0, previousA = 0, previousB = 0;
        int covered = 0;
        for (int i = 0; i < 64; ++i) {
            scene.start = .75 + i / 18.;
            scene.shift = phase(i % 8);
            const auto [a, b] = compare();
            if (i > 0) {
                variationA += abs(a.darkening - previousA);
                variationB += abs(b.darkening - previousB);
            }
            check((a.darkening > .001f) == (b.darkening > .001f), "silhouette coverage changed");
            covered += b.darkening > .001f;
            previousA = a.darkening;
            previousB = b.darkening;
        }
        std::printf("moving slat (%.1f,%.1f), %d/64 covered, total variation %.6f -> %.6f\n",
                    axis.x, axis.y, covered, variationA, variationB);
        check(covered > 0 && variationB < .8f * variationA, "moving slat temporal variation");
    }
}

void checkPrecision() {
    float worstA = 0, worstB = 0;
    int count = 0;
    for (ivec2 size : {ivec2{1920, 1080}, ivec2{1280, 720}, ivec2{721, 1281}, ivec2{854, 480}}) {
        for (float scale : {.52f, .72f, 1.15f}) {
            reset(size.x, size.y, scale);
            for (float nearZ : {.01f, .05f}) {
                settings.nearPlane = nearZ;
                for (auto format : {Depth::D24, Depth::D32}) {
                    scene.format = format;
                    for (int depth : {12, 24, 32, 40}) {
                        scene.z = depth;
                        for (vec2 tilt : {vec2{.09f, .301f}, vec2{.59f, -.41f}, vec2{1.4f, -2.f}}) {
                            scene.tilt = tilt;
                            for (int phaseIndex = 0; phaseIndex < 8; ++phaseIndex) {
                                scene.shift = phase(phaseIndex);
                                const auto [a, b] = compare();
                                worstA = max(worstA, a.darkening);
                                worstB = max(worstB, b.darkening);
                                ++count;
                            }
                        }
                    }
                }
            }
        }
    }
    std::printf("%d D24/D32 plane samples, peak false darkening %.7f -> %.7f\n", count, worstA, worstB);
    check(worstB < .003f && worstB <= worstA + 1e-5f, "quantized plane self-shadow");
}

void checkRange() {
    reset();
    settings.farPlane = 4.08f;
    for (float direction : {-1.f, 1.f}) {
        scene.tilt = {2.f * direction, 0};
        const auto [a, b] = compare();
        check(a.darkening > .001f && b.darkening < .001f, "far clip does not close an inclined plane");
        std::printf("far clip %+.0f false darkening %.6f -> %.6f\n", direction, a.darkening, b.darkening);
    }
    reset(321, 241, 1.f);
    scene.z = .95 * extent.y / 9.; // 4.5 pixels of projected reach.
    scene.height = .30;
    const auto [a, b] = compare();
    check(a.repeats == 6 && a.fetchCount == 18 && b.fetchCount == 12, "one distinct inner tap on each side");
    check(b.darkening > 0 && b.darkening < a.darkening, "a repeated thin blocker cannot become a solid wall");
    std::printf("short reach, samples %d -> %d, darkening %.6f -> %.6f\n",
                a.fetchCount, b.fetchCount, a.darkening, b.darkening);

    reset();
    scene.width = 80;
    scene.height = .12;
    for (double z : {43.99, 44.01, 200., 201.}) {
        scene.z = z;
        const auto sample = compare().b;
        check(sample.darkening < .001f, "far fade");
        if (z > 44) check(sample.fetchCount == 0 && sample.gatherCount == 1, "sky and distance early return");
    }
    scene.z = 4;
    settings.strength = .95f;
    const float linear = 1.f - compare().b.darkening;
    settings.encoded = 1;
    check(std::abs((1.f - compare().b.darkening) - std::pow(linear, 1. / 2.2)) < 2e-6, "encoded attenuation");
    settings.strength = 0;
    check(compare().b.darkening == 0, "neutral at zero strength");
    settings.strength = 1;
    for (ivec2 p : {ivec2{0, 0}, ivec2{1, 1}, extent - 2, extent - 1}) {
        receiver = p;
        const auto sample = compare().b;
        if (p.x == 0 || p.x == extent.x - 1)
            check(!sample.gatherCount && !sample.fetchCount, "border before gather");
    }
}
} // namespace probe
} // namespace

int main() {
    checkProjection();
    checkContacts();
    checkJitteredEdges();
    checkCornerError();
    checkIntegration();
    probe::checkAdjacent();
    probe::checkMotion();
    probe::checkMovingSilhouettes();
    probe::checkPrecision();
    probe::checkRange();
    return failures ? EXIT_FAILURE : EXIT_SUCCESS;
}
