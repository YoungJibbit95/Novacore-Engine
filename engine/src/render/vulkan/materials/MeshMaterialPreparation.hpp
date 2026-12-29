#pragma once

#include "../resources/mesh/GpuMeshResidency.hpp"
#include "novacore/render/Renderer.hpp"

#include <algorithm>
#include <array>
#include <bit>
#include <bitset>
#include <cstddef>
#include <cstdint>
#include <span>
#include <vector>

namespace novacore::render::detail {

enum class MeshMaterialUpload { Complete, Deferred, Failed };

// Only absence is conclusive. Several indices (or generations of one index)
// can occupy the same slot. Keep shared slots open for the full traversal.
class PendingMeshMaterials final {
public:
    void add(MeshResourceHandle handle) noexcept {
        const auto slot = handle.index % kSlots;
        if (possible_[slot]) shared_[slot] = true;
        possible_[slot] = true;
        ++remaining_;
    }

    [[nodiscard]] bool mayContain(MeshResourceHandle handle) const noexcept {
        return possible_[handle.index % kSlots];
    }

    void completed(MeshResourceHandle handle) noexcept {
        const auto slot = handle.index % kSlots;
        if (!shared_[slot]) possible_[slot] = false;
        --remaining_;
    }

    [[nodiscard]] bool empty() const noexcept { return remaining_ == 0; }

private:
    static constexpr std::size_t kSlots = 256;
    std::bitset<kSlots> possible_{};
    std::bitset<kSlots> shared_{};
    std::size_t remaining_ = 0;
};

// One image set can resolve hundreds of instances. Count visible demand only
// while streaming, with a cap to bound the work for dense repeated foliage.
// Each doubling buys one frame of priority. Waiting also advances off-camera
// work past newly admitted meshes, even if the camera turns on every frame.
template <typename Asset>
struct MaterialCandidate final {
    Asset* asset;
    std::size_t order;
    unsigned instances;
    unsigned visible;
    bool viewModel;

    template <typename Visible>
    void submit(const RenderMesh3D& mesh, std::size_t index, unsigned stride, Visible& inView) {
        if (viewModel) return;
        if (mesh.layer == RenderMeshLayer::ViewModel) {
            viewModel = true;
            order = index;
            return;
        }
        const auto instance = instances++;
        if (visible >= 128) return;
        // Always test the first four placements. Rotate the sample within
        // each later power-of-two group as the handle waits for a slot.
        const auto weight = instance < 4 ? 1U : stride;
        if (((instance + asset->materialWait) & (weight - 1)) || !inView(mesh, *asset)) return;
        if (!visible) order = index;
        visible += weight;
    }

    [[nodiscard]] std::uint64_t priority() const noexcept {
        const unsigned demand = std::min(visible, instances);
        const auto age = std::uint64_t{asset->materialWait};
        if (viewModel) return age + 24;
        if (!demand) return age;
        // Prefer continuing a visible cursor over opening a second
        // descriptor set when a small sample fluctuation changes its rank.
        return age + 8 + std::bit_width(demand) + (asset->materialStream ? 1 : 0);
    }
};

// Borrow the live store after mesh uploads and retirement. The uploader may
// change only the current asset's material state, never membership or another
// asset's eligibility. No borrowed pointers survive this call.
template <typename Resources, typename KeyForHandle, typename Upload, typename Visible>
void prepareMeshMaterials(std::span<const RenderMesh3D> meshes, Resources& resources,
                          KeyForHandle keyForHandle, Upload&& upload, bool prioritize, Visible&& visible) {
    if (meshes.empty() || resources.empty()) return;

    const auto needsUpload = [](const auto& asset) {
        return asset.state == GpuMeshState::Resident && !asset.attemptedMaterialUpload && asset.textureSource;
    };

    // Bound the prepass to at most one registry entry per four submissions.
    // Small lists with a large registry keep the direct lookup path.
    const bool filter = resources.size() <= meshes.size() / 4;
    PendingMeshMaterials pending;
    if (filter) {
        for (const auto& [_, asset] : resources) {
            if (needsUpload(asset)) pending.add(asset.handle);
        }
        if (pending.empty()) return;
    }

    const auto lookup = [&](MeshResourceHandle handle) -> typename Resources::mapped_type* {
        if (!handle.isValid() || (filter && !pending.mayContain(handle))) return nullptr;
        const auto found = resources.find(keyForHandle(handle));
        if (found == resources.end() || !needsUpload(found->second)) return nullptr;
        return &found->second;
    };
    const auto prepare = [&](auto& asset, bool viewModel) {
        asset.attemptedMaterialUpload = true;
        const auto result = upload(asset, viewModel);
        if (result == MeshMaterialUpload::Deferred) asset.attemptedMaterialUpload = false;
        return result == MeshMaterialUpload::Complete;
    };
    if (!prioritize) {
        for (const auto& mesh : meshes) {
            auto* asset = lookup(mesh.mesh);
            if (!asset) continue;
            if (!prepare(*asset, mesh.layer == RenderMeshLayer::ViewModel)) return;
            if (filter) {
                pending.completed(mesh.mesh);
                if (pending.empty()) return;
            }
        }
        return;
    }

    // Keep ordinary world registries allocation-free. Larger stores spill
    // only if more than 256 *distinct pending* handles are actually drawn.
    using Candidate = MaterialCandidate<typename Resources::mapped_type>;
    std::array<Candidate, 256> local;
    std::vector<Candidate> overflow;
    auto* candidates = local.data();
    std::array<std::size_t, 256> recent{};
    // Sample repeated placements on large frames. This is only a priority
    // hint. All submitted handles enter the queue every frame.
    const unsigned stride = std::bit_floor(static_cast<unsigned>(
        std::clamp<std::size_t>(meshes.size() / 1024, 1, 128)));
    std::size_t count = 0;
    for (std::size_t i = 0; i < meshes.size(); ++i) {
        const auto& mesh = meshes[i];
        const auto handle = mesh.mesh;
        if (filter && !pending.mayContain(handle)) continue;
        auto& slot = recent[handle.index % recent.size()];
        if (slot >= count || candidates[slot].asset->handle != handle) {
            auto* asset = lookup(handle);
            if (!asset) continue;
            slot = asset->materialCandidate;
            // A hint left by a previous frame can now refer to another mesh.
            if (slot >= count || candidates[slot].asset != asset) {
                if (count == local.size()) {
                    overflow.resize(std::min(resources.size(), meshes.size()));
                    std::copy(local.begin(), local.end(), overflow.begin());
                    candidates = overflow.data();
                }
                slot = count++;
                candidates[slot] = {asset, i, 0, 0, false};
                asset->materialCandidate = slot;
                if (asset->materialWait < UINT32_MAX) ++asset->materialWait;
            }
        }
        candidates[slot].submit(mesh, i, stride, visible);
    }
    std::sort(candidates, candidates + count, [](const Candidate& a, const Candidate& b) {
        const auto left = a.priority(), right = b.priority();
        return left == right ? a.order < b.order : left > right;
    });
    for (const auto& candidate : std::span{candidates, count}) {
        if (!prepare(*candidate.asset, candidate.viewModel)) return;
    }
}

} // namespace novacore::render::detail
