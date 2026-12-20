#pragma once

#include "../resources/mesh/GpuMeshResidency.hpp"
#include "novacore/render/Renderer.hpp"

#include <bitset>
#include <cstddef>
#include <span>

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

// Borrow the live store after mesh uploads and retirement. The uploader may
// change only the current asset's material state, never membership or another
// asset's eligibility. No candidate state survives this call.
template <typename Resources, typename KeyForHandle, typename Upload>
void prepareMeshMaterials(std::span<const RenderMesh3D> meshes, Resources& resources,
                          KeyForHandle keyForHandle, Upload&& upload) {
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

    // The global stream budget makes first occurrence order observable.
    // Always resolve candidates by full handle in submission order, both layers.
    for (const auto& mesh : meshes) {
        const auto handle = mesh.mesh;
        if (!handle.isValid() || (filter && !pending.mayContain(handle))) continue;
        const auto found = resources.find(keyForHandle(handle));
        if (found == resources.end() || !needsUpload(found->second)) continue;

        auto& asset = found->second;
        asset.attemptedMaterialUpload = true;
        const auto result = upload(asset);
        if (result == MeshMaterialUpload::Deferred) {
            asset.attemptedMaterialUpload = false;
            return;
        }
        // A failed upload may have suspended all new image work. Keep factor
        // rendering for this asset and leave later assets for the next prepare.
        if (result == MeshMaterialUpload::Failed) return;
        if (filter) {
            pending.completed(handle);
            if (pending.empty()) return;
        }
    }
}

} // namespace novacore::render::detail
