// Used by check_mesh_hiz.py. Compile the production GLSL arithmetic twice
// with Clang vector swizzles and the real CPU producer of binding 3.
#include "MeshHiZ.hpp"
#include "MeshDrawMath.hpp"
#include "mesh_hiz_scene.hpp"
#include "postprocessing/history/WorldHistory.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <limits>

namespace {
using namespace novacore::render::detail;

int failures = 0;
void check(bool valid, const char* message) {
    if (!valid && failures++ < 10) std::fprintf(stderr, "FAIL: %s\n", message);
}

using uint = unsigned;
using vec2 = float __attribute__((ext_vector_type(2)));
using vec4 = float __attribute__((ext_vector_type(4)));
using ivec2 = int __attribute__((ext_vector_type(2)));
using bvec4 = int __attribute__((ext_vector_type(4)));
using uvec2 = uint __attribute__((ext_vector_type(2)));
using uvec4 = uint __attribute__((ext_vector_type(4)));
struct mat4 {
    Mat4 matrix = identity();
    vec4 operator[](int i) const {
        return {matrix.at(0,i), matrix.at(1,i), matrix.at(2,i), matrix.at(3,i)};
    }
    vec4 operator*(vec4 v) const {
        return (*this)[0] * v.x + (*this)[1] * v.y + (*this)[2] * v.z + (*this)[3] * v.w;
    }
};

float abs(float v) { return std::abs(v); }
vec2 abs(vec2 v) { return __builtin_elementwise_abs(v); }
vec4 abs(vec4 v) { return __builtin_elementwise_abs(v); }
vec2 floor(vec2 v) { return {std::floor(v.x), std::floor(v.y)}; }
vec2 min(vec2 a, vec2 b) { return __builtin_elementwise_min(a,b); }
vec2 max(vec2 a, vec2 b) { return __builtin_elementwise_max(a,b); }
ivec2 min(ivec2 a, ivec2 b) { return __builtin_elementwise_min(a,b); }
ivec2 max(ivec2 a, ivec2 b) { return __builtin_elementwise_max(a,b); }
float min(float a, float b) { return std::min(a,b); }
float max(float a, float b) { return std::max(a,b); }
ivec2 clamp(ivec2 v, ivec2 a, ivec2 b) { return max(a, min(v,b)); }
ivec2 equal(ivec2 a, ivec2 b) { return a == b; }
ivec2 notEqual(ivec2 a, ivec2 b) { return a != b; }
ivec2 lessThan(vec2 a, vec2 b) { return a < b; }
bvec4 lessThan(vec4 a, vec4 b) { return a < b; }
ivec2 greaterThan(ivec2 a, ivec2 b) { return a > b; }
ivec2 greaterThan(vec2 a, vec2 b) { return a > b; }
bvec4 greaterThanEqual(vec4 a, vec4 b) { return a >= b; }
bvec4 lessThanEqual(vec4 a, vec4 b) { return a <= b; }
bvec4 isnan(vec4 v) { return v != v; }
bvec4 isinf(vec4 v) { return abs(v) == std::numeric_limits<float>::infinity(); }
bool any(ivec2 v) { return v.x || v.y; }
bool any(bvec4 v) { return v.x || v.y || v.z || v.w; }
bool all(ivec2 v) { return v.x && v.y; }
bool all(bvec4 v) { return v.x && v.y && v.z && v.w; }
vec2 make2(int v) { return float(v); }
vec2 make2(float v) { return v; }
vec2 make2(ivec2 v) { return __builtin_convertvector(v, vec2); }
vec2 make2(uvec2 v) { return __builtin_convertvector(v, vec2); }
vec4 make4(float v) { return v; }
vec4 make4(float x, float y, float z, float w) { return {x,y,z,w}; }
ivec2 makeInt2(int v) { return v; }
ivec2 makeInt2(int x, int y) { return {x,y}; }
ivec2 makeInt2(vec2 v) { return __builtin_convertvector(v, ivec2); }

MeshHiZPacket packet{};
uvec4 hizInfo{};
struct Reads {
    int count = 0;
    std::array<int, 12> addresses{};

    float operator[](int offset) {
        if (offset < 0 || offset >= int(packet.depth.size()) || count >= int(addresses.size())) {
            check(false, "query exceeded packet or read budget");
            return 1.F;
        }
        for (int i = 4; i < count; ++i) check(addresses[i] != offset, "duplicate child read");
        addresses[count++] = offset;
        return packet.depth[offset];
    }
} hizDepth;

#define vec2(...) make2(__VA_ARGS__)
#define vec4(...) make4(__VA_ARGS__)
#define ivec2(...) makeInt2(__VA_ARGS__)
namespace control {
#define NOVACORE_MESH_HIZ_REFINE 0
#include "mesh_hiz_query.inc"
#undef NOVACORE_MESH_HIZ_REFINE
}
namespace refined {
#define NOVACORE_MESH_HIZ_REFINE 1
#include "mesh_hiz_query.inc"
#undef NOVACORE_MESH_HIZ_REFINE
}
#undef ivec2
#undef vec4
#undef vec2

constexpr int w = kMeshHiZWidth, h = kMeshHiZHeight;
constexpr float errorScale = 0x1p-18F, bias = .000002F;
// All synthetic rectangles use identity and z = .75, with no z extent.
constexpr float nearest = (.75F - 1.75F * errorScale) / (1.F + 2.F * errorScale);
constexpr float tie = nearest - bias;
static_assert(tie + bias == nearest);
int compared = 0, additional = 0, peak = 0;

void bindPacket() {
    const auto& a = packet.header;
    hizInfo = {a[0], a[1], a[2], a[3]};
}

void fill(float depth) {
    beginMeshHiZ(packet, 1921, 1079);
    packet.header[3] = 1;
    std::fill_n(packet.depth.begin(), w*h, depth);
}

void finish() {
    finishMeshHiZ(packet);
    bindPacket();
}

struct Rect { int left, top, right, bottom; };

// Independently scan all base cells inside the outward-aligned level
// footprint. No parent offsets, masks, partial strips or shader indexing.
bool covered(Rect r, int step) {
    const int endX = (r.right / step + 1) * step;
    const int endY = (r.bottom / step + 1) * step;
    for (int y = r.top / step * step; y < endY; ++y)
        for (int x = r.left / step * step; x < endX; ++x)
            if (!(nearest > packet.depth[y*w+x] + bias)) return false;
    return true;
}

void compare(Rect r) {
    // Both endpoints are 1/4 cell inside their tiles before the guard.
    const vec4 center{float(r.left+r.right+1)/w - 1, float(r.top+r.bottom+1)/h - 1, .75F, 1};
    const vec4 extent{(r.right-r.left+.5F)/w, (r.bottom-r.top+.5F)/h, 0, 0};
    int step = 1;
    while (r.right/step - r.left/step > 1 || r.bottom/step - r.top/step > 1) step *= 2;
    const bool a = covered(r, step);
    const bool b = covered(r, std::max(1, step/2));
    hizDepth.count = 0;
    const bool old = control::meshHiZOccluded({}, center, extent);
    check(hizDepth.count == 4 && old == a, "coarse projection or max-depth mismatch");
    hizDepth.count = 0;
    const bool trial = refined::meshHiZOccluded({}, center, extent);
    if (trial != b && !failures)
        std::fprintf(stderr, "box [%d,%d]-[%d,%d] step %d reads %d\n",
                     r.left, r.top, r.right, r.bottom, step, hizDepth.count);
    check(trial == b && (!old || trial), "refinement differs from complete one-level coverage");
    check(!trial || covered(r, 1), "query hid an uncovered leaf");
    check(hizDepth.count >= 4 && hizDepth.count <= 12, "depth read bound");
    if (old || step == 1) check(hizDepth.count == 4, "unnecessary child fetch");
    peak = std::max(peak, hizDepth.count);
    additional += trial && !old;
    ++compared;
}

void checkRectangles() {
    // Every nonempty subrectangle in a 2x2 group of parents, starting
    // at both ends of each level. Include the 4x2 -> 2x1 transition.
    for (int step = 1; step <= 32; step *= 2) {
        const int nx = 4, ny = std::min(4, h / step);
        for (int ox : {0, w/step - nx}) for (int oy : {0, h/step - ny}) {
            for (int hole = -1; hole < nx*ny; ++hole) {
                fill(.25F);
                if (hole >= 0) {
                    const int x = (ox + hole%nx + 1)*step - 1;
                    const int y = (oy + hole/nx + 1)*step - 1;
                    packet.depth[y*w+x] = hole % 2 ? 1.F : tie;
                }
                finish();
                for (int x = 0; x < nx; ++x) for (int y = 0; y < ny; ++y)
                    for (int xx = x; xx < nx; ++xx) for (int yy = y; yy < ny; ++yy)
                        compare({(ox+x)*step, (oy+y)*step, (ox+xx+1)*step-1, (oy+yy+1)*step-1});
            }
        }
    }
    // All four parents straddle a hole, each needs its two inside cells.
    fill(1.F);
    for (int y : {31,32}) for (int x = 62; x <= 65; ++x) packet.depth[y*w+x] = .25F;
    finish();
    compare({62,31,65,32});
    check(hizDepth.count == 12 && peak == 12 && additional > 0, "exercise the tight child bound");
    // Leave one hole inside a fine cell but outside the exact object.
    // One level of refinement must stop even though a deeper test could win.
    fill(.25F);
    packet.depth[31*w+60] = 1.F;
    finish();
    compare({61,31,66,32});
    check(covered({61,31,66,32},1) && !covered({61,31,66,32},2), "one-level stopping fixture");
}

void checkBiasAndBadData() {
    for (const float d : {std::nextafter(tie, 0.F), tie, std::nextafter(tie, 1.F)}) {
        fill(.25F);
        packet.depth[31*w+62] = d;
        packet.depth[30*w+62] = 1.F;
        finish();
        compare({62,31,65,32});
        check(covered({62,31,65,32},1) == (d < tie), "strict depth comparison at one ULP");
    }
    const vec4 center{0,0,.75F,1}, extent{1.75F/64,.75F/32,0,0};
    for (const float bad : {-1.F, 1.25F, INFINITY, -INFINITY, NAN}) {
        fill(.25F);
        packet.depth[30*w+62] = 1.F;
        finish();
        // Corrupt a consulted parent or either endpoint of its strip.
        for (int offset : {w*h+15*(w/2)+31, 31*w+62, 31*w+63}) {
            const float saved = packet.depth[offset];
            packet.depth[offset] = bad;
            hizDepth.count = 0;
            check(!refined::meshHiZOccluded({},center,extent), "invalid consulted depth must fail open");
            packet.depth[offset] = saved;
        }
    }
}

void checkGuards() {
    fill(.001F);
    finish();
    const vec4 center{0,0,.75F,1}, extent{.05F,.05F,0,0};
    const auto visible = [](mat4 m, vec4 c, vec4 e) {
        hizDepth.count = 0;
        check(!refined::meshHiZOccluded(m,c,e) && !hizDepth.count, "invalid projection reached the hierarchy");
    };
    for (uvec4 bad : {uvec4{0,1920,1080,1}, uvec4{2,1920,1080,1}, uvec4{1,0,1080,1}, uvec4{1,1920,0,1},
                      uvec4{1,1920,1080,0}, uvec4{1,1920,1080,129}}) {
        hizInfo = bad;
        visible({},center,extent);
    }
    bindPacket();
    for (float sign : {-1.F, 1.F}) {
        visible({}, vec4{sign*(1-1.F/1921),0,.75F,1}, vec4{});
        visible({}, vec4{0,sign*(1-1.F/1079),.75F,1}, vec4{});
    }
    visible({}, vec4{0,0,.01F,1}, vec4{0,0,.01F,0});
    visible({}, vec4{0,0,.99F,1}, vec4{0,0,.01F,0});
    visible({}, vec4{0,0,.75F,0}, extent);
    visible({}, center, vec4{-.01F,0,0,0});
    mat4 eye{};
    eye.matrix.at(3,3) = 0;
    visible(eye,center,extent);
    for (float bad : {NAN, INFINITY, -INFINITY}) {
        mat4 m{};
        m.matrix.at(0,2) = bad;
        visible(m,center,extent);
        visible({}, vec4{0,bad,.75F,1}, extent);
        visible({}, center, vec4{bad,0,0,0});
    }
}

void checkSceneSequence() {
    using namespace mesh_hiz_fixture;
    for (auto scene : sequence) {
        const auto frame = makeFrame(scene, {});
        const auto projection = cameraViewProjection(frame.camera3D, 640, 360);
        beginMeshHiZ(packet,640,360);
        if (frame.gpuMeshHiZ) addMeshHiZWorldBoxes(packet, projection, frame.worldBoxes);
        finish();
        const auto& target = frame.worldMeshes.front();
        const mat4 clip{multiply(projection,mesh_draw::modelMatrixForMesh(target))};
        const vec4 center{0,0,0,1}, extent{.6F,.5F,0,0};
        hizDepth.count = 0;
        const bool old = target.color[3] >= 1 && control::meshHiZOccluded(clip,center,extent);
        hizDepth.count = 0;
        const bool trial = target.color[3] >= 1 && refined::meshHiZOccluded(clip,center,extent);
        check(old == hidden(scene,false) && trial == hidden(scene,true), "manual Vulkan probe expectations");
        if (!packet.header[0]) check(hizDepth.count == 0, "stale packet read after cut");
    }
}

void checkMotion() {
    // Keep the eye between the wall's side planes. Every ray that hits
    // any face of the solid box must then intersect its front rectangle.
    // This check uses world-space rays, not the shader or pyramid math.
    using namespace mesh_hiz_fixture;
    auto frame = makeFrame(Scene::Low, {});
    frame.temporalResolve = true;
    auto& target = frame.worldMeshes.front();
    const auto& wall = frame.worldBoxes.front();
    const double front = double(wall.center.z) - wall.halfExtents.z;
    const vec4 center{0,0,0,1}, extent{.6F,.5F,0,0};
    for (const auto size : {ivec2{640,360}, ivec2{1367,769}, ivec2{1921,1079}}) {
        int extra = 0, exposed = 0;
        for (unsigned phase = 0; phase < 8; ++phase) {
            for (int step = -24; step <= 24; ++step) {
                auto& eye = frame.camera3D.position;
                eye = {.003F*step, -.001F*step, 0};
                target.position = {.05F*step, .01F*step, 10};
                target.scale.x = phase % 2 ? .4F : -.4F;
                target.yawDegrees = 1.5F*step;
                target.rollDegrees = -.75F*step;
                const auto p = historyParams(frame, {}, size.x, size.y, phase);
                const auto camera = jitterProjection(cameraViewProjection(frame.camera3D, size.x, size.y),
                                                     {p.sampling[0], p.sampling[1]});
                beginMeshHiZ(packet,size.x,size.y);
                addMeshHiZWorldBoxes(packet,camera,frame.worldBoxes);
                finish();
                const auto model = mesh_draw::modelMatrixForMesh(target);
                const mat4 clip{multiply(camera,model)};
                hizDepth.count = 0;
                const bool old = control::meshHiZOccluded(clip,center,extent);
                hizDepth.count = 0;
                const bool trial = refined::meshHiZOccluded(clip,center,extent);
                check(!old || trial, "lost a coarse rejection under jitter");
                if (!trial) { ++exposed; continue; }
                extra += !old;
                for (double x : {-double(extent.x), double(extent.x)}) for (double y : {-.5,.5}) {
                    const auto point = [&](int row) {
                        return model.at(row,0)*x + model.at(row,1)*y + model.at(row,3);
                    };
                    const double t = (front - eye.z) / (point(2) - eye.z);
                    check(t > 0 && t < 1 &&
                          std::abs(eye.x + t*(point(0)-eye.x) - wall.center.x) <= wall.halfExtents.x &&
                          std::abs(eye.y + t*(point(1)-eye.y) - wall.center.y) <= wall.halfExtents.y,
                          "moving silhouette escaped the real wall");
                }
            }
        }
        check(extra > 0 && exposed > 0, "moving case needs both refinement and reveal");
    }
}
} // namespace

int main() {
    checkRectangles();
    checkBiasAndBadData();
    checkGuards();
    checkSceneSequence();
    checkMotion();
    std::printf("Hi-Z synthetic rectangles %d, additional rejections %d, peak reads %d, failures %d\n",
                compared, additional, peak, failures);
    return failures ? EXIT_FAILURE : EXIT_SUCCESS;
}
