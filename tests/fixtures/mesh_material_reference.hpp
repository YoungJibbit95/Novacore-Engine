#pragma once

#include "../../engine/src/render/vulkan/materials/MeshMaterialPreparation.hpp"

#include <span>

namespace novacore::render::test {

// Original per-instance traversal. Kept independent of the candidate filter
// so the same comparison can run on a captured frame and the real mesh store.
template <typename Resources, typename KeyForHandle, typename Upload>
void prepareMeshMaterialsLinear(std::span<const RenderMesh3D> meshes, Resources& resources,
                                KeyForHandle keyForHandle, Upload&& upload) {
    for (const auto& mesh : meshes) {
        if (!mesh.mesh.isValid()) continue;
        const auto found = resources.find(keyForHandle(mesh.mesh));
        if (found == resources.end() || found->second.state != detail::GpuMeshState::Resident) continue;
        auto& asset = found->second;
        if (!asset.attemptedMaterialUpload && asset.textureSource) {
            asset.attemptedMaterialUpload = true;
            const auto result = upload(asset);
            if (result == detail::MeshMaterialUpload::Deferred) {
                asset.attemptedMaterialUpload = false;
                break;
            }
            if (result == detail::MeshMaterialUpload::Failed) break;
        }
    }
}

} // namespace novacore::render::test
