#include "local_irradiance_shader.hpp"
#include "novacore/render/LocalIrradianceBake.hpp"

#include <cmath>
#include <cstdio>
#include <cstdlib>

namespace {
using namespace irradiance_test;
using namespace novacore::render;
using Probe = std::array<std::uint32_t, 4>;
constexpr vec3 up{0, 1, 0};
constexpr IrradianceBox ground{{0, -.25f, 0}, {8, .25f, 8}, {.45f, .45f, .45f}};

void check(bool valid, const char* message) {
    if (!valid) {
        std::fprintf(stderr, "irradiance shader: %s\n", message);
        std::exit(1);
    }
}

void packingAndInterpolation() {
    const Probe sky{0x281e140au, 0xffff3c32u, 0xffffffffu, 0xff030201u};
    LocalIrradianceField field{{-1, 3, 5}, {2, 1, .5f}, {3, 4, 5}, std::vector<Probe>(60, sky)};
    for (unsigned i = 0; i < 6; ++i) {
        const vec3 axis[] = {{1,0,0}, {-1,0,0}, {0,0,1}, {0,0,-1}, up, -up};
        const vec3 result = sample(field, vec3{1,4,6}, axis[i]);
        for (int c = 0; c < 3; ++c)
            check(std::abs(result[c] * 255 - (10 * (i+1) + c+1)) < .0001f, "direction or byte order");
    }
    for (unsigned i = 0; i < field.probes.size(); ++i)
        field.probes[i] = {0, 0xffff0000u, 0xffffffffu, 0xff000000u + i};
    float previous = -1;
    for (int i = 0; i <= 200; ++i) {
        const float x = i * .01f;
        const vec3 value = sample(field, vec3{-1 + x * 2, 4.5f, 6.25f}, up);
        const float index = x + 3 * (1.54f + 4 * 2.5f);
        check(std::abs(value.x * 255 - index) < .0001f && value.x > previous, "grid seam or addressing");
        previous = value.x;
    }
    field.probes.assign(60, {0xffffffffu, 0xffffffffu, 0xffffffffu, 0x00ffffffu});
    check(sample(field, vec3{1,4,6}, up).x == 0, "invalid solid borrowed sky");
    check(sample(field, vec3{1,4,7.375f}, up).x == .5f, "grid boundary fade");
    check(sample(field, vec3{1,4,8}, up).x == 1 && !local_irradiance.probes.count, "outside read");
}

void realShelter() {
    std::vector<IrradianceBox> boxes{ground};
    const auto floorLight = [&] {
        auto field = bakeLocalIrradiance(boxes);
        return sample(*field, vec3{.08f, 0, -.17f}, up).x;
    };
    const float open = floorLight();
    boxes.push_back({{0, 3.2f, 0}, {4, .2f, 4}, {.4f, .4f, .4f}});
    const float gallery = floorLight();
    boxes.push_back({{1.5f, 1.5f, 0}, {.05f, 1.5f, 4}, {1,0,0}});
    const auto flank = bakeLocalIrradiance(boxes);
    vec3 side = sample(*flank, vec3{.2f, 1.54f, .1f}, vec3{1,0,0});
    check(side.x > side.z && side.x < sample(*flank, vec3{.2f, 1.54f, .1f}, vec3{-1,0,0}).x, "side wall");
    boxes.push_back({{-1.5f, 1.5f, 0}, {.05f, 1.5f, 4}, {}});
    boxes.push_back({{0, 1.5f, 1.5f}, {4, 1.5f, .05f}, {}});
    boxes.push_back({{0, 1.5f, -1.5f}, {4, 1.5f, .05f}, {}});
    const float closed = floorLight();
    boxes[1].center.x = 8;
    const float courtyard = floorLight();
    std::printf("Floor RGB.r / ambient: outside %.5f, gallery %.5f, enclosed %.5f, courtyard %.5f\n",
                open, gallery, closed, courtyard);
    check(open > .95f && gallery > 0 && gallery < open && closed == 0 &&
          courtyard > closed && courtyard < open, "floor / roof separation");
}

void partitions() {
    // Both endpoints are valid. A trilinear lookup would send red to the
    // other side. The tilted case crosses a plane before either axis hits it.
    const Probe red{0, 0xffff0000u, 0xffffffffu, 0xff0000ffu};
    const Probe black{0, 0xffff0000u, 0xffffffffu, 0xff000000u};
    LocalIrradianceField field{{}, {1, 1, 1}, {2, 2, 2}, std::vector<Probe>(8, black)};
    for (unsigned axis = 0; axis < 3; ++axis) {
        for (int sign : {0, 1}) {
            for (unsigned i = 0; i < 8; ++i) {
                auto& p = field.probes[i];
                const int high = (i >> axis) & 1;
                p = (high == sign) ? red : black;
                // Barrier at 0.5. 42 / 255 * 3 is the near face of the wall.
                const unsigned shift = 8 * ((axis == 0 ? 0 : 2) + high);
                p[axis == 1 ? 1 : 2] -= (255u - 42u) << shift;
            }
            vec3 point{.25f, .5f, .75f}, n{};
            n[(axis+1)%3] = 1;
            point[axis] = sign ? .45f : .55f;
            check(sample(field, point, n).x == 0, "partition leak");
            point[axis] = 1 - point[axis];
            check(sample(field, point, n).x > .9999f, "valid side lost");
        }
    }
    field.probes.assign(8, black);
    for (unsigned i : {0u, 2u}) {
        field.probes[i] = red;
        field.probes[i][2] = 0xff44ff44u; // x + z = 0.8
    }
    check(sample(field, vec3{.46f,.5f,.46f}, up).x == 0, "diagonal leak");
    check(sample(field, vec3{.32f,.5f,.32f}, up).x > .4f, "diagonal front lost");
}

void obliqueRooms() {
    // At 15 and 75 degrees one horizontal clearance saturates. Ignoring
    // that intercept leaks color even though the wall is uninterrupted.
    constexpr int samples = 201 * 16;
    for (float yaw : {0.f, 15.f, 30.f, 45.f, 60.f, 75.f, 90.f}) {
        const float radians = yaw * std::numbers::pi_v<float> / 180.f;
        const float c = std::cos(radians), s = std::sin(radians);
        std::vector<IrradianceBox> boxes{ground,
            {{.175f,3,0}, {.01f,3,12}, {}, yaw},
            {{.175f + c*1.3f,3,-s*1.3f}, {.1f,3,11}, {1,0,0}, yaw}};
        const auto red = bakeLocalIrradiance(boxes);
        boxes.back().albedo = {0,0,1};
        const auto blue = bakeLocalIrradiance(boxes);
        int positive = 0;
        for (int i = -100; i <= 100; ++i) {
            const float tangent = .05f * i;
            const vec3 center{.175f + s*tangent, 1.4f, c*tangent};
            for (int j = 1; j <= 16; ++j) {
                const vec3 step = vec3{c, 0, -s} * (.05f*j);
                const auto change = [&](vec3 p) {
                    return std::abs(sample(*red, p, up).x - sample(*blue, p, up).x);
                };
                check(change(center - step) < 1.e-6f, "closed wall transmitted color");
                positive += change(center + step) > 1.e-4f;
            }
        }
        check(positive > .99f * samples, "real reflection lost");
        std::printf("Wall %.0f degrees: no leak in %d positions, visible %d\n", yaw, samples, positive);
    }
}
} // namespace

int main() {
    packingAndInterpolation();
    realShelter();
    partitions();
    obliqueRooms();
    std::puts("Packed irradiance: 6 directions, 201 positions, 6 axial partitions, yawed wall, <=8 reads");
}
