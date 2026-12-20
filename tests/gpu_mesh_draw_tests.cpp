#include "../engine/src/render/vulkan/passes/mesh/MeshCullBatch.hpp"

#include "../engine/src/render/vulkan/resources/mesh/MeshIndexPacking.hpp"

#include <array>
#include <iostream>
#include <limits>

namespace {
using namespace novacore::render::detail;

static_assert(meshCullHeader(0).x == 0 && meshCullHeader(0).count == 0);
static_assert(meshCullHeader(1).x == 1 && meshCullHeader(64).x == 1 && meshCullHeader(65).x == 2);
static_assert(meshCullHeader(kMeshCommandCapacity).x == 256);
static_assert(meshCullHeader(65).y == 1 && meshCullHeader(65).z == 1 && meshCullHeader(65).count == 65);
static_assert(!meshBatchFits(0, 0) && meshBatchFits(0, kMeshCommandCapacity));
static_assert(meshBatchFits(kMeshCommandCapacity - 24, 24));
static_assert(!meshBatchFits(kMeshCommandCapacity - 23, 24));
static_assert(!meshBatchFits(kMeshCommandCapacity, 1));
static_assert(!meshBatchFits(1, std::numeric_limits<std::size_t>::max()));
static_assert(!meshBatchFits(std::numeric_limits<std::size_t>::max(), 1));

constexpr bool compatibleSlices() {
    // Two compatible runs meet at 63, then another change at 96. Split
    // around group boundary 64 and respect a narrower device limit of 20.
    MeshRunStarts starts{};
    const auto emit = [&](std::uint32_t first, std::uint32_t remaining) {
        while (remaining) {
            const auto size = meshDrawSlice(first, remaining, 20, true);
            markMeshRun(starts, first);
            first += size;
            remaining -= size;
        }
    };
    emit(0, 63);
    emit(63, 33);
    emit(96, 7);
    return starts[0] == ((1U << 20) | 1U) &&
        starts[1] == ((1U << 8) | (1U << 28) | (1U << 31)) &&
        starts[2] == ((1U << 20) | 1U) && starts[3] == 1U;
}
static_assert(compatibleSlices());
static_assert(meshDrawSlice(62, 17, 100, true) == 2);
static_assert(meshDrawSlice(62, 17, 100, false) == 17);
static_assert(meshDrawSlice(62, 17, 1, false) == 1);
static_assert(meshDrawSlice(kMeshCommandCapacity - 1, 1, 100, true) == 1);

bool indexStreams() {
    constexpr std::array<std::uint32_t, 6> full{0, 1, 65536, 65535, 7, 8};
    if (!compactMeshIndices(full).empty() || !compactMeshIndices({}).empty()) return false;
    const auto lod = compactMeshIndices(std::span{full}.last<3>());
    if (lod != std::vector<std::uint16_t>{65535, 7, 8, 0}) return false;
    constexpr std::array<std::uint32_t, 6> twoTriangles{42, 0, 5, 5, 65535, 42};
    const auto stream = compactMeshIndices(twoTriangles);
    return std::ranges::equal(stream, twoTriangles) &&
           std::ranges::equal(std::span{stream}.subspan(3, 3), std::span{twoTriangles}.last<3>());
}

bool packet() {
    auto clip = identity();
    clip.at(0, 0) = -0.5F;
    clip.at(0, 3) = 2.0F;
    clip.at(1, 2) = 0.00013F; // subpixel jitter
    const CameraBounds bounds{{1, -3, 5}, {0, 0.5F, 2}, true};
    const auto candidate = meshCullCandidate(clip, bounds, {768, 1536}, 1);
    return candidate.clip.value == clip.value && candidate.clip.value[12] == 2.0F &&
        candidate.center == std::array{1.0F, -3.0F, 5.0F, 1.0F} &&
        candidate.extent == std::array{0.0F, 0.5F, 2.0F, 0.0F} &&
        candidate.cull == 1 && candidate.firstIndex == 768 && candidate.indexCount == 1536 &&
        candidate.firstInstance == 1;
}

bool conservativeDraws() {
    const auto clip = identity();
    const auto skin = meshCullCandidate(clip, {}, {0, 300}, 1, true);
    const auto viewModel = meshCullCandidate(clip, {}, {0, 90}, 0);
    if (skin.cull || skin.firstInstance != 1 || skin.indexCount != 300 ||
        viewModel.cull || viewModel.firstInstance != 0 || viewModel.indexCount != 90) return false;
    CameraBounds bounds{{0, 0, 0}, {1, 1, 1}, true};
    if (meshCullCandidate(clip, bounds, {0, 3}, 15, true).cull != 3U) return false;
    bounds.extent.x = -1;
    if (meshCullCandidate(clip, bounds, {0, 3}, 0).cull) return false;
    bounds.extent.x = std::numeric_limits<float>::infinity();
    if (meshCullCandidate(clip, bounds, {0, 3}, 0).cull) return false;
    bounds.extent.x = 1;
    bounds.center.z = std::numeric_limits<float>::quiet_NaN();
    return meshCullCandidate(clip, bounds, {0, 3}, 0).cull == 0;
}
} // namespace

int main() {
    if (!packet()) return 1;
    if (!conservativeDraws()) return 2;
    if (!indexStreams()) return 3;
    std::cout << "GPU mesh batch limits, local bounds, range and reactive instance packing passed\n";
}
