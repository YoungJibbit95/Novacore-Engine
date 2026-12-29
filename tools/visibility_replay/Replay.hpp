#pragma once

// CPU-only replay of the static world branch in MeshPass.cpp. These private
// renderer headers need Vulkan *types*, but no loader, device or SDL session.
#include "novacore/assets/GltfDocument.hpp"
#include "../../engine/src/render/lighting/MeshLighting.hpp"
#include "../../engine/src/render/vulkan/passes/mesh/MeshDrawMath.hpp"
#include "../../engine/src/render/vulkan/passes/mesh/MeshCullBatch.hpp"
#include "../../engine/src/render/vulkan/resources/mesh/MeshIndexPacking.hpp"
#include "../../engine/src/render/vulkan/resources/mesh/RibbonLods.hpp"

#include <algorithm>
#include <cstdint>
#include <memory>
#include <span>
#include <stdexcept>
#include <type_traits>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace novacore::render::replay {

struct Footprint {
    std::uint64_t vertexBytes{}, indexBytes{}, encodedImageBytes{};
    std::size_t materials{}, assets{}, ribbons{}, spatialRanges{};
};

struct Result {
    std::size_t input{}, invalid{}, inFrustum{}, visible{}, primitives{}, materials{}, assets{};
    std::size_t indirectCandidates{}, excessPrimitives{}, directDraws{};
    std::uint64_t fullTriangles{}, lodTriangles{}, triangles{}, ribbonTriangles{};
    bool operator==(const Result&) const = default;
};

// Optional observation point after CPU LOD, primitive and range selection.
// Borrowed data is valid for this callback only.
struct Selection {
    std::size_t instance, material;
    const detail::Mat4& clip;
    const assets::GltfPrimitiveData& source;
    const assets::GltfMaterialData* surface;
    const detail::GpuMeshPrimitive& primitive;
    detail::MeshIndexDraw indices;
    const detail::VisibleMeshIndexRanges& ranges;
};

// One row per registered resource, including resources with the same base
// geometry but different texture overrides. A glTF material index is local.
class Scene final {
    struct Asset {
        detail::GpuMeshAsset mesh;
        std::vector<std::size_t> materialIds;
    };
    std::vector<Asset> assets_;
    Footprint bytes_;
    std::unordered_set<const void*> images_;
    std::unordered_map<const assets::GltfPrimitiveData::IndexLods*,
                       std::shared_ptr<const detail::SharedGpuIndexLods>> lods_;

    static std::uint64_t packedBytes(std::span<const std::uint32_t> indices) {
        const auto packed = detail::compactMeshIndices(indices);
        return packed.empty() ? indices.size_bytes() : packed.size() * sizeof(std::uint16_t);
    }

    static void validate(std::span<const std::uint32_t> indices, std::size_t vertices) {
        if (indices.empty() || indices.size() % 3 || indices.size() > UINT32_MAX ||
            std::ranges::any_of(indices, [=](auto i) { return i >= vertices; }))
            throw std::invalid_argument("Invalid triangle list");
    }

    void preflight(const assets::GltfMeshData& source) const {
        std::unordered_map<const void*, std::pair<std::size_t, std::size_t>> layouts;
        for (const auto& p : source.primitives) {
            if (p.skinIndex >= 0) throw std::invalid_argument("Static mesh required");
            if (p.materialIndex < -1 || (p.materialIndex >= 0 &&
                static_cast<std::size_t>(p.materialIndex) >= source.materials.size()))
                throw std::invalid_argument("Invalid glTF material index");
            validate(p.indices, p.positions.size());
            for (const auto& position : p.positions)
                if (!detail::finiteVec3(position)) throw std::invalid_argument("Invalid position");
            if (!p.indexLods) continue;
            const auto shape = std::pair{p.indices.size(), p.positions.size()};
            const auto* key = p.indexLods.get();
            if (layouts.try_emplace(key, shape).first->second != shape)
                throw std::invalid_argument("Incompatible shared index stream");
            if (const auto it = lods_.find(key); it != lods_.end()) {
                if (shape != std::pair{it->second->baseIndexCount, it->second->vertexCount})
                    throw std::invalid_argument("Incompatible shared index stream");
                continue;
            }
            auto previous = p.indices.size();
            for (const auto& indices : *p.indexLods) {
                if (indices.empty()) break;
                validate(indices, p.positions.size());
                if (indices.size() >= previous) throw std::invalid_argument("Non-decreasing LOD");
                previous = indices.size();
            }
        }
    }

    std::shared_ptr<const detail::SharedGpuIndexLods> indexLods(const assets::GltfPrimitiveData& p) {
        if (!p.indexLods) return {};
        auto& existing = lods_[p.indexLods.get()];
        if (existing) return existing;
        auto info = std::make_shared<detail::SharedGpuIndexLods>();
        info->baseIndexCount = p.indices.size();
        info->vertexCount = p.positions.size();
        for (std::size_t n = 0; n < p.indexLods->size(); ++n) {
            const auto& indices = (*p.indexLods)[n];
            if (indices.empty()) break;
            info->counts[n] = static_cast<std::uint32_t>(indices.size());
            bytes_.indexBytes += packedBytes(indices);
        }
        return existing = info;
    }

    void append(Asset& asset, const assets::GltfPrimitiveData& p, const assets::GltfMaterialData* material) {
        detail::MeshBounds bounds;
        // The ribbon builder uses source positions, UVs and indices to
        // calculate topology. No shading inputs or vertex upload are needed.
        std::vector<detail::VulkanMeshVertex> vertices(p.positions.size());
        for (const auto& position : p.positions) bounds.include(position);
        auto ribbons = detail::buildRibbonLods(p, material, bounds, vertices);
        auto& mesh = asset.mesh;
        auto& primitive = mesh.primitives.emplace_back();
        primitive.bounds.fill(bounds);
        primitive.materialIndex = p.materialIndex;
        primitive.vertexCount = vertices.size();
        primitive.indexCount = static_cast<std::uint32_t>(p.indices.size());
        primitive.ribbonLods = std::move(ribbons.ranges);
        primitive.grassMotion = primitive.ribbonLods || std::ranges::any_of(p.texcoords1, [](auto uv) {
#if defined(NOVACORE_RENDER_HAS_GRASS_MOTION)
            return uv.x == detail::ribbon::heightTag && uv.y >= 0 && uv.y <= 1;
#else
            // The original ribbon uploader checks only the first UV component.
            return uv.x == -8192.0F;
#endif
        });
        if (!primitive.grassMotion && (!material || material->alphaMode == "OPAQUE"))
            primitive.spatialIndexRanges = detail::buildSpatialIndexRanges(p.positions, p.indices, bounds);
        primitive.sharedIndexLods = indexLods(p);
        mesh.hasIndexLods |= primitive.sharedIndexLods && primitive.sharedIndexLods->counts[0];
        mesh.hasGrassMotion |= primitive.grassMotion;
        mesh.hasRibbonLods |= bool(primitive.ribbonLods);
        mesh.hasSpatialIndexRanges |= !primitive.spatialIndexRanges.empty();
        bytes_.vertexBytes += vertices.size() * sizeof(detail::VulkanMeshVertex);
        bytes_.indexBytes += packedBytes(ribbons.indices.empty() ? p.indices : ribbons.indices);
        bytes_.ribbons += bool(primitive.ribbonLods);
        bytes_.spatialRanges += primitive.spatialIndexRanges.size();
    }

public:
    [[nodiscard]] MeshResourceHandle add(std::shared_ptr<const assets::GltfMeshData> source) {
        if (!source || source->primitives.empty()) throw std::invalid_argument("Missing mesh");
        preflight(*source);
        auto& asset = assets_.emplace_back();
        auto& mesh = asset.mesh;
        mesh.handle = {static_cast<std::uint32_t>(bytes_.assets++), 1};
        mesh.textureSource = source; // Keep shared image and LOD identities live.
        std::unordered_map<int, std::size_t> materialIds;
        for (const auto& p : source->primitives) {
            const auto id = p.materialIndex;
            const auto [it, inserted] = materialIds.try_emplace(id, bytes_.materials);
            bytes_.materials += inserted;
            asset.materialIds.push_back(it->second);
            append(asset, p, id < 0 ? nullptr : &source->materials[id]);
        }
        mesh.refreshCameraBounds(0);
        for (const auto& image : source->images)
            if (image.encodedBytes && images_.insert(image.encodedBytes.get()).second)
                bytes_.encodedImageBytes += image.encodedBytes->size();
        return mesh.handle;
    }

    [[nodiscard]] Footprint footprint() const { return bytes_; }

    // Per-worker scratch. Reuse through warm-up and all timed iterations.
    struct Scratch {
        std::vector<std::uint8_t> materials;
        std::vector<std::uint64_t> trianglesByAsset;
    };

    template<class Observer = std::nullptr_t>
    [[nodiscard]] Result sample(std::span<const RenderMesh3D> draws, const RenderCamera3D& camera,
                                VkExtent2D extent, Scratch& scratch, Observer&& observe = nullptr) const {
        using namespace detail;
        if (!camera.enabled || !extent.width || !extent.height || !finiteVec3(camera.position) ||
            !(camera.verticalFovDegrees > 1 && camera.verticalFovDegrees < 179 &&
              camera.nearPlane > 0 && camera.farPlane > camera.nearPlane && std::isfinite(camera.farPlane)))
            throw std::invalid_argument("Invalid camera");
        const auto vp = cameraViewProjection(camera, extent.width, extent.height);
        const auto frustum = cameraFrustum(vp);
        if (!frustum.valid) throw std::invalid_argument("Invalid camera transform");
        scratch.materials.assign(bytes_.materials, 0);
        scratch.trianglesByAsset.assign(bytes_.assets, 0);
        Result result{.input = draws.size()};
        float focal = 0;
        for (const auto& draw : draws) {
            const auto inverse = meshInverseScale(draw);
            if (!inverse || !finiteVec3(draw.position) || draw.layer != RenderMeshLayer::World ||
                draw.mesh.generation != 1 || draw.mesh.index >= assets_.size()) {
                ++result.invalid;
                continue;
            }
            const auto& asset = assets_[draw.mesh.index];
            const auto& mesh = asset.mesh;
            const auto model = mesh_draw::modelMatrixForMesh(draw);
            auto bounds = mesh.cameraBounds[0];
            if (mesh.hasGrassMotion) bounds = mesh_draw::motionBounds(bounds, *inverse);
            const auto relation = frustum.classify(worldCameraBounds(bounds, model));
            if (relation == FrustumRelation::Outside) continue;
            ++result.inFrustum;
            const auto clip = multiply(vp, model);
            const bool partial = relation == FrustumRelation::Intersecting &&
                (mesh.primitives.size() > 1 || mesh.hasSpatialIndexRanges);
            const auto local = partial ? cameraFrustum(clip) : CameraFrustum{};
            // Independent fixed viewpoints use the projected target after a camera cut.
            const auto lod = mesh_draw::sceneLodForMesh(draw, camera, mesh, model, 0, extent, &clip, focal, extent);
            const auto before = result.primitives;
            for (std::size_t i = 0; i < mesh.primitives.size(); ++i) {
                const auto& p = mesh.primitives[i];
                const auto indices = p.sceneIndices(lod.tier, lod.ribbonPixels);
                const bool ranged = partial && indices.count == p.indexCount &&
                    !p.spatialIndexRanges.empty() && draw.color[3] >= 1;
                // Demand before compute. A primitive either fits in full or
                // falls back to CPU direct draws. Assume an empty world slot.
                const auto demand = ranged ? p.spatialIndexRanges.size() : 1U;
                const bool fits = meshBatchFits(result.indirectCandidates, demand);
                if (fits) result.indirectCandidates += demand;
                else ++result.excessPrimitives;

                auto box = cameraBounds(p.bounds[0]);
                if (p.grassMotion) box = mesh_draw::motionBounds(box, *inverse);
                const auto part = partial ? local.classify(box) : FrustumRelation::Inside;
                if (part == FrustumRelation::Outside) continue;
                const auto ranges = ranged && part == FrustumRelation::Intersecting
                    ? selectVisibleIndexRanges(p.spatialIndexRanges, local)
                    : VisibleMeshIndexRanges::full(indices.count);
                if (!ranges.drawCount) continue;
                if constexpr (!std::is_same_v<Observer, std::nullptr_t>)
                    observe(Selection{static_cast<std::size_t>(&draw - draws.data()), asset.materialIds[i],
                                      clip, mesh.textureSource->primitives[i],
                                      p.materialIndex < 0 ? nullptr : &mesh.textureSource->materials[p.materialIndex],
                                      p, indices, ranges});
                if (!fits) result.directDraws += ranges.drawCount;
                const auto triangles = ranges.submittedIndices / 3;
                ++result.primitives;
                result.fullTriangles += p.indexCount / 3;
                result.lodTriangles += indices.count / 3;
                result.triangles += triangles;
                if (p.ribbonLods) result.ribbonTriangles += triangles;
                scratch.trianglesByAsset[draw.mesh.index] += triangles;
                scratch.materials[asset.materialIds[i]] = 1;
            }
            result.visible += result.primitives != before;
        }
        result.materials = std::ranges::count(scratch.materials, 1);
        result.assets = bytes_.assets - std::ranges::count(scratch.trianglesByAsset, 0);
        return result;
    }
};

} // namespace novacore::render::replay
