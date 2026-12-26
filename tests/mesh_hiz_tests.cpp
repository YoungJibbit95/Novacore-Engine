#include "../engine/src/render/vulkan/passes/mesh/MeshHiZ.hpp"
#include "../engine/src/render/camera/CameraMath.hpp"
#include "fixtures/mesh_hiz_scene.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <iostream>
#include <limits>

namespace {
using namespace novacore::render::detail;
using novacore::math::Vec3;
using novacore::render::RenderBox3D;
int failures = 0;
void check(bool valid, const char* name) {
    if (!valid) { std::cerr << name << '\n'; ++failures; }
}

void checkTopology() {
    std::array<Vec3, 8> p{};
    for (unsigned i = 0; i < p.size(); ++i)
        p[i] = {(i & 1) ? .5F : -.5F, (i & 2) ? .5F : -.5F, (i & 4) ? .5F : -.5F};
    std::array<std::uint32_t, 36> triangles{
        0,2,6,0,6,4, 1,3,7,1,7,5, 0,1,5,0,5,4, 2,3,7,2,7,6, 0,1,3,0,3,2, 4,5,7,4,7,6};
    check(isSolidUnitBox(p, triangles), "complete triangulated cube");
    check(!isSolidUnitBox(p, std::span(triangles).first<33>()), "missing triangle");
    triangles[4] = 2; // The two triangles now overlap and leave a hole.
    check(!isSolidUnitBox(p, triangles), "adjacent missing corners");
    triangles[4] = 6;
    triangles[0] = 100;
    check(!isSolidUnitBox(p, triangles), "out of range");
    triangles[0] = 0;
    p[0].x = std::nextafter(-.5F, 0.0F);
    check(!isSolidUnitBox(p, triangles), "imprecise cuboid bounds");
    p[0].x = std::numeric_limits<float>::quiet_NaN();
    check(!isSolidUnitBox(p, triangles), "nonfinite topology");
}

constexpr int w = kMeshHiZWidth, h = kMeshHiZHeight;
void checkHierarchy(const MeshHiZPacket& packet) {
    unsigned offset = 0;
    bool matches = true;
    for (unsigned sw = w, sh = h; sw > 1; sw /= 2, sh = std::max(1U, sh / 2)) {
        const auto* src = packet.depth.data() + offset;
        offset += sw * sh;
        for (unsigned y = 0; y < std::max(1U, sh / 2); ++y) {
            for (unsigned x = 0; x < sw / 2; ++x) {
                float upper = 0;
                for (unsigned dy = 0; dy < std::min(sh, 2U); ++dy)
                    for (unsigned dx = 0; dx < 2; ++dx)
                        upper = std::max(upper, src[(2*y + dy) * sw + 2*x + dx]);
                matches &= packet.depth[offset + y * sw / 2 + x] == upper;
            }
        }
    }
    check(matches && offset + 1 == packet.depth.size(), "complete max-depth pyramid");
    check(packet.depth.back() == 1, "uncovered background survives every reduction");
}

void checkLifetimeAndInvalidInputs() {
    MeshHiZPacket packet{};
    auto matrix = identity();
    matrix.at(2, 2) = .2F;
    matrix.at(2, 3) = .5F;
    beginMeshHiZ(packet, 1921, 1079);
    addMeshHiZUnitBox(packet, matrix);
    check(!packet.header[0], "no incomplete pyramid can be used");
    check(finishMeshHiZ(packet) == 62 * 30, "covered tile counter excludes silhouette padding");
    check(packet.header[0] && packet.depth[32 * w + 64] < .61F, "solid central occluder");
    check(packet.depth[0] == 1 && packet.depth[32 * w + 31] == 1, "silhouette guard");
    checkHierarchy(packet);
    beginMeshHiZ(packet, 1921, 1079);
    check(finishMeshHiZ(packet) == 0, "inactive frame has no coverage");
    check(!packet.header[0] && packet.depth[32 * w + 64] == 1, "no history survives a camera cut");
    beginMeshHiZ(packet, 0, 0);
    addMeshHiZUnitBox(packet, matrix);
    check(!packet.header[3], "zero framebuffer");
    beginMeshHiZ(packet, 1920, 1080);
    matrix.at(2, 3) = .1F;
    addMeshHiZUnitBox(packet, matrix);
    matrix.at(2, 3) = .95F;
    addMeshHiZUnitBox(packet, matrix);
    matrix.at(2, 3) = std::numeric_limits<float>::infinity();
    addMeshHiZUnitBox(packet, matrix);
    matrix.at(2, 3) = .5F;
    matrix.at(3, 3) = -.5F;
    addMeshHiZUnitBox(packet, matrix);
    check(!packet.header[3], "near, far, nonfinite and eye-clipped occluders");
    RenderBox3D box{{0,0,.4F}, {.5F,.5F,.1F}};
    box.color[3] = .5F;
    addMeshHiZWorldBoxes(packet, identity(), std::span(&box, 1));
    check(!packet.header[3], "transparent box");
    box.color[3] = std::numeric_limits<float>::quiet_NaN();
    addMeshHiZWorldBoxes(packet, identity(), std::span(&box, 1));
    check(!packet.header[3], "nonfinite alpha");
    box.color[3] = 1;
    addMeshHiZWorldBoxes(packet, identity(), std::span(&box, 1));
    check(packet.header[3] == 1, "opaque procedural box");
}

void checkObliqueCoverage() {
    // A long diagonal barrier. A single rectangle at its centre misses
    // both ends. Its outer AABB would also hide the two open corners.
    auto clip = identity();
    clip.at(0,0) = 1.2F; clip.at(1,0) = .8F;
    clip.at(0,1) = -.15F; clip.at(1,1) = .25F;
    clip.at(2,2) = .2F; clip.at(2,3) = .5F;
    MeshHiZPacket packet{};
    beginMeshHiZ(packet, 1367, 769);
    addMeshHiZUnitBox(packet, clip);
    addMeshHiZUnitBox(packet, clip);
    const auto covered = finishMeshHiZ(packet);
    check(packet.depth[40*w+89] < .5F && packet.depth[23*w+38] < .5F, "both ends of a tilted face occlude");
    check(packet.depth[23*w+89] == 1 && packet.depth[40*w+38] == 1, "empty corners retain far depth");
    unsigned counted = 0;
    bool enclosed = true;
    for (int y = 0; y < h; ++y) for (int x = 0; x < w; ++x) {
        if (packet.depth[y*w+x] == 1.F) continue;
        ++counted;
        // Invert the projected 2x2 basis for every expanded tile corner.
        for (int i : {0, 1}) for (int j : {0, 1}) {
            double u = 2.*(x+i)/w - 1 + (i ? 2. : -2.)/1367;
            double v = 2.*(y+j)/h - 1 + (j ? 2. : -2.)/769;
            enclosed &= std::abs((.25*u+.15*v)/.42) <= .5 && std::abs((1.2*v-.8*u)/.42) <= .5;
        }
    }
    check(enclosed && covered == counted && counted > 500, "whole tiles only, overlapping boxes counted once");
    checkHierarchy(packet);
}

void checkPartialParents() {
    using namespace mesh_hiz_fixture;
    MeshHiZPacket packet{};
    const auto prepare = [&](Scene scene) {
        const auto frame = makeFrame(scene, {});
        beginMeshHiZ(packet, 640, 360);
        addMeshHiZWorldBoxes(packet, cameraViewProjection(frame.camera3D, 640, 360), frame.worldBoxes);
        finishMeshHiZ(packet);
    };
    prepare(Scene::Low);
    check(packet.header[0] == 1 && packet.header[3] == 1, "low wall contributes");
    checkHierarchy(packet);
    for (int x = 62; x <= 65; ++x) {
        for (int y = 30; y <= 33; ++y) {
            const auto leaf = packet.depth[y * w + x];
            check(y == 31 || y == 32 ? leaf < .996F : leaf == 1, "two interior rows and open overhang");
            check(packet.depth[w * h + (y / 2) * (w / 2) + x / 2] == 1, "coarse tile remains open");
        }
    }
    prepare(Scene::Tall);
    for (int y : {15, 16}) for (int x : {31, 32})
        check(packet.depth[w * h + y * (w / 2) + x] < .996F, "positive coarse control");
    prepare(Scene::Gap);
    check(packet.header[0] && packet.depth[31 * w + 64] == 1 && packet.depth[32 * w + 64] == 1,
          "two separated occluders cannot fill a slit");
    for (auto scene : {Scene::NearClip, Scene::AlphaWall, Scene::Empty}) {
        prepare(scene);
        check(!packet.header[0] && packet.depth[32 * w + 64] == 1, "disabled pyramid ignores stale levels");
    }
}

void checkBoxLimit() {
    MeshHiZPacket packet{};
    beginMeshHiZ(packet, 1921, 1079);
    RenderBox3D box{{0, 0, .6F}, {.1F, .1F, .05F}};
    for (unsigned i = 0; i < kMeshHiZMaxBoxes; ++i)
        addMeshHiZWorldBoxes(packet, identity(), std::span(&box, 1));
    const float prior = packet.depth[32 * w + 64];
    box.center.z = .2F;
    addMeshHiZWorldBoxes(packet, identity(), std::span(&box, 1));
    finishMeshHiZ(packet);
    check(packet.header[3] == 128 && prior > .5F && prior < .7F && packet.depth[32 * w + 64] == prior,
          "the 129th box cannot contribute coverage");
}

// Independent slab-ray reference for a perspective camera (clip.w = world.z,
// clip.z = world.z-1) and a rotated, mirrored, nonuniformly scaled unit box.
// Check every marked tile's four extremities as well as its centre.
void checkCoverage(float angle, float cx, float jitter) {
    const float sn = std::sin(angle), cs = std::cos(angle);
    auto model = identity();
    model.at(0,0) = -2 * cs; model.at(0,2) = sn;
    model.at(2,0) =  2 * sn; model.at(2,2) = cs;
    model.at(1,1) = 1.25F; model.at(0,3) = cx; model.at(2,3) = 3;
    auto projection = identity();
    projection.at(0,2) = jitter;
    projection.at(2,3) = -1; projection.at(3,2) = 1; projection.at(3,3) = 0;
    MeshHiZPacket packet{};
    beginMeshHiZ(packet, 1367, 769);
    addMeshHiZUnitBox(packet, multiply(projection, model));
    finishMeshHiZ(packet);
    check(packet.header[0] != 0, "test covers real tiles");
    bool allCovered = true;
    for (int y = 0; y < h; ++y) for (int x = 0; x < w; ++x) {
        const double depth = packet.depth[y*w+x];
        if (depth == 1) continue;
        for (const auto& uv : std::array<std::array<double,2>,5>{{{0,0},{1,0},{0,1},{1,1},{.5,.5}}}) {
            const double dx = 2*(x+uv[0])/w - 1 - jitter, dy = 2*(y+uv[1])/h - 1;
            const std::array<double,3> origin{(-cx*cs + 3*sn) / -2, 0, -cx*sn - 3*cs};
            const std::array<double,3> dir{(dx*cs - sn) / -2, dy / 1.25, dx*sn + cs};
            double enter = 0, exit = 1e6;
            for (unsigned a = 0; a < 3; ++a) {
                if (std::abs(dir[a]) < 1e-12) {
                    if (std::abs(origin[a]) > .5) exit = -1;
                    continue;
                }
                const double t0 = (-.5 - origin[a]) / dir[a], t1 = (.5 - origin[a]) / dir[a];
                enter = std::max(enter, std::min(t0, t1)); exit = std::min(exit, std::max(t0, t1));
            }
            allCovered &= enter <= exit && enter > 1 && 1.0 - 1.0/enter <= depth;
        }
    }
    check(allCovered, "every marked tile lies behind an actual solid face");
}
}

int main() {
    checkTopology();
    checkLifetimeAndInvalidInputs();
    checkObliqueCoverage();
    checkPartialParents();
    checkBoxLimit();
    for (float angle : {-.93F, -.35F, .02F, .62F, 1.34F})
        for (float offset : {-.9F, .1F, 2.4F})
            checkCoverage(angle, offset, .001F * angle);
    return failures != 0;
}
