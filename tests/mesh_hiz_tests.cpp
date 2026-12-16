#include "../engine/src/render/vulkan/passes/mesh/MeshHiZ.hpp"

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
    finishMeshHiZ(packet);
    check(packet.header[0] && packet.depth[32 * w + 64] < .61F, "solid central occluder");
    check(packet.depth[0] == 1 && packet.depth[32 * w + 31] == 1, "silhouette guard");
    checkHierarchy(packet);
    beginMeshHiZ(packet, 1921, 1079);
    finishMeshHiZ(packet);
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
    box.color[3] = 1;
    addMeshHiZWorldBoxes(packet, identity(), std::span(&box, 1));
    check(packet.header[3] == 1, "opaque procedural box");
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
    for (float angle : {-.93F, -.35F, .02F, .62F, 1.34F})
        for (float offset : {-.9F, .1F, 2.4F})
            checkCoverage(angle, offset, .001F * angle);
    return failures != 0;
}
