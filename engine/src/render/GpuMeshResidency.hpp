#pragma once

#include "novacore/render/Renderer.hpp"

#include <cassert>
#include <cstddef>

namespace novacore::render::detail {

enum class GpuMeshState { PendingUpload, Resident, Failed };

struct GpuMeshShape final {
    std::size_t primitives{};
    std::size_t vertices{};
    std::size_t indices{};
    bool dynamicVertices{};
};

// Tracks live, registered GPU meshes. A retired mesh stops contributing
// immediately, even while the deferred queue still owns its allocations.
class GpuMeshResidency final {
public:
    void queued(bool retry) noexcept {
        if (retry) {
            assert(stats_.failedResources > 0);
            --stats_.failedResources;
        }
        ++stats_.pendingUploadResources;
    }

    void uploadFailed() noexcept {
        assert(stats_.pendingUploadResources > 0);
        --stats_.pendingUploadResources;
        ++stats_.failedResources;
    }

    void uploaded(GpuMeshShape shape) noexcept {
        assert(stats_.pendingUploadResources > 0);
        --stats_.pendingUploadResources;
        ++stats_.residentResources;
        stats_.dynamicVertexResources += static_cast<std::size_t>(shape.dynamicVertices);
        stats_.totalPrimitives += shape.primitives;
        stats_.totalVertices += shape.vertices;
        stats_.totalIndices += shape.indices;
    }

    void removed(GpuMeshState state, GpuMeshShape shape) noexcept {
        switch (state) {
        case GpuMeshState::PendingUpload:
            assert(stats_.pendingUploadResources > 0);
            --stats_.pendingUploadResources;
            break;
        case GpuMeshState::Resident:
            assert(stats_.residentResources > 0 && (!shape.dynamicVertices || stats_.dynamicVertexResources > 0) &&
                   stats_.totalPrimitives >= shape.primitives && stats_.totalVertices >= shape.vertices &&
                   stats_.totalIndices >= shape.indices);
            --stats_.residentResources;
            stats_.dynamicVertexResources -= static_cast<std::size_t>(shape.dynamicVertices);
            stats_.totalPrimitives -= shape.primitives;
            stats_.totalVertices -= shape.vertices;
            stats_.totalIndices -= shape.indices;
            break;
        case GpuMeshState::Failed:
            assert(stats_.failedResources > 0);
            --stats_.failedResources;
            break;
        }
    }

    [[nodiscard]] MeshResourceStats stats() const noexcept { return stats_; }

private:
    MeshResourceStats stats_{};
};

} // namespace novacore::render::detail
