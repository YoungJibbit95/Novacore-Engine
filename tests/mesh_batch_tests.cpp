#include "../engine/src/render/vulkan/passes/mesh/MeshInstanceBatch.hpp"
#include "../engine/src/render/vulkan/passes/mesh/StaticMeshBatch.hpp"

#include <array>
#include <cstdint>
#include <limits>
#include <random>

namespace {
struct Span {
    std::uint64_t buffer, offset;
    std::uint32_t count;
};

constexpr bool adjacentDrawsKeepOrder() {
    using novacore::render::detail::extendMeshInstanceBatch;
    constexpr int same = 1;
    constexpr int other = 2;
    constexpr std::size_t commandBytes = 20;
    Span batch{1, 100, 1};
    const auto extend = [&](Span next, int nextState) {
        return extendMeshInstanceBatch(batch, same, next, nextState, commandBytes);
    };
    if (!extend({1, 120, 3}, same) || batch.count != 4) return false;
    if (extend({1, 180, 1}, other) || extend({2, 180, 1}, same)) return false;
    if (extend({1, 200, 1}, same) || extend({1, 160, 1}, same) || extend({1, 180, 0}, same)) return false;
    if (!extend({1, 180, 1}, same) || batch.count != 5 || batch.offset != 100) return false;
    batch.count = 0;
    return !extend({1, 100, 1}, same);
}
static_assert(adjacentDrawsKeepOrder());

using namespace novacore::render::detail;

bool testDisjointPlacementOrder() {
    const MeshFootprint a{-.8F, -.5F, -.2F, .2F}, b{.5F, .8F, -.2F, .2F};
    StaticMeshBatch<int, int> batch;
    std::array<int, 3> order{};
    unsigned n = 0;
    const auto emit = [&](int i) { order[n++] = i; };
    for (const auto& middle : {a, b, MeshFootprint{}, MeshFootprint{-.5F, .4F, 0, .1F}}) {
        batch.push(1, a, 0);
        batch.push(2, middle, 1);
        batch.push(1, a, 2);
        n = 0;
        batch.flush(emit);
        if (n != 3 || batch.size() || order[0] != 0 ||
            order[1] != (a.overlaps(middle) ? 1 : 2) ||
            order[2] != (a.overlaps(middle) ? 2 : 1)) return false;
    }

    // Exhaust the queue repeatedly. Every pair of overlapping surfaces
    // must keep its original writer even after multiple insertions.
    std::mt19937 random{913};
    std::array<MeshFootprint, batch.capacity> rects{};
    std::array<unsigned, batch.capacity> positions{};
    for (unsigned round = 0; round < 500; ++round) {
        for (unsigned i = 0; i < batch.capacity; ++i) {
            const float x = static_cast<float>(random() % 16) * .1F - .8F;
            const float y = static_cast<float>(random() % 16) * .1F - .8F;
            rects[i] = {x, x + .2F, y, y + .2F};
            batch.push(static_cast<int>(random() % 5), rects[i], static_cast<int>(i));
        }
        n = 0;
        positions.fill(0);
        batch.flush([&](int i) { positions[i] = ++n; });
        if (n != batch.capacity) return false;
        for (unsigned i = 0; i < n; ++i) {
            if (!positions[i]) return false;
            for (unsigned j = 0; j < i; ++j)
                if (rects[i].overlaps(rects[j]) && positions[j] >= positions[i]) return false;
        }
    }
    return true;
}

bool testPivotGuard() {
    std::mt19937 random{861};
    std::uniform_real_distribution<float> unit(-1.F, 1.F);
    unsigned rejected = 0;
    for (unsigned i = 0; i < 8192; ++i) {
        auto vp = identity();
        vp.at(0,0) = .65F;
        vp.at(3,2) = 1.F;
        vp.at(3,3) = 0.F;
        vp.at(0,3) = 200.F * unit(random);
        vp.at(2,3) = -.1F;
        const auto frustum = cameraFrustum(vp);
        const novacore::math::Vec3 position{100.F*unit(random), 3.F*unit(random), 100.F*unit(random)};
        const novacore::math::Vec3 scale{1.F + 2.F*unit(random), -1.F, 3.F*unit(random)};
        const bool grass = i % 2;
        CameraBounds local{{unit(random), 4.F*unit(random), unit(random)}, {2.F, .3F, 1.F}, true};
        if (!outsideMeshSides(frustum, local, position, scale, grass)) continue;
        ++rejected;
        const auto yaw = unit(random)*3.F;
        auto model = identity();
        model.at(0,0) = std::cos(yaw)*scale.x;
        model.at(0,2) = std::sin(yaw)*scale.z;
        model.at(2,0) = -std::sin(yaw)*scale.x;
        model.at(2,2) = std::cos(yaw)*scale.z;
        model.at(1,1) = scale.y;
        model.at(0,3) = position.x;
        model.at(1,3) = position.y;
        model.at(2,3) = position.z;
        if (grass)
            local.extent = local.extent + novacore::math::Vec3{.23F / std::abs(scale.x), .23F, .23F / std::abs(scale.z)};
        if (frustum.classify(worldCameraBounds(local, model)) != FrustumRelation::Outside) return false;
    }
    const auto frustum = cameraFrustum(identity());
    const CameraBounds box{{}, {1.F, 1.F, 1.F}, true};
    return rejected > 3000 && !outsideMeshSides(frustum, {}, {50.F, 0, 0}, {1,1,1}, false) &&
        !outsideMeshSides(frustum, box, {2.F, 0, 0}, {1,1,1}, false) &&
        !outsideMeshSides(frustum, box, {std::numeric_limits<float>::infinity(), 0, 0}, {1,1,1}, true);
}

bool testProjection() {
    auto clip = identity();
    clip.at(0,0) = -2.F;
    clip.at(0,2) = .2F;
    clip.at(0,3) = -1.F;
    clip.at(1,3) = .7F;
    clip.at(3,2) = .8F;
    clip.at(3,3) = 5.F;
    const CameraBounds local{{.3F, .2F, -.5F}, {.1F, .4F, 1.F}, true};
    const auto project = [&] { return meshFootprint(clip, local, 2.F / 1919.F, 2.F / 1079.F); };
    const auto rect = project();
    if (rect.right >= 0 || rect.top <= 0) return false;
    for (float x : {.2F, .4F}) for (float y : {-.2F, .6F}) for (float z : {-1.5F, .5F}) {
        const auto c = transformAffinePoint(clip, {x,y,z});
        const float w = clip.at(3,2) * z + clip.at(3,3);
        if (c.x / w <= rect.left || c.x / w >= rect.right ||
            c.y / w <= rect.top || c.y / w >= rect.bottom) return false;
    }
    const auto blocked = [&] {
        const auto r = project();
        return r.left == -1 && r.right == 1 && r.top == -1 && r.bottom == 1;
    };
    clip.at(3,3) = .9F;
    if (!blocked()) return false;
    clip.at(3,3) = 5.F;
    clip.at(1,3) = 7.F;
    if (!blocked()) return false;
    clip.at(1,3) = std::numeric_limits<float>::quiet_NaN();
    return blocked();
}
} // namespace

int main() { return adjacentDrawsKeepOrder() && testDisjointPlacementOrder() && testProjection() && testPivotGuard() ? 0 : 1; }
