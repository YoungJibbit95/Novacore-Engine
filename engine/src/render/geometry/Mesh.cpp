#include "novacore/render/Mesh.hpp"

#include <algorithm>
#include <cctype>
#include <string>
#include <utility>

namespace novacore::render {

namespace {

[[nodiscard]] std::string lowercaseExtension(const std::filesystem::path& path) {
    auto extension = path.extension().string();
    std::ranges::transform(extension, extension.begin(), [](unsigned char value) {
        return static_cast<char>(std::tolower(value));
    });
    return extension;
}

[[nodiscard]] bool isRenderableKind(assets::AssetKind kind) {
    return kind == assets::AssetKind::Mesh || kind == assets::AssetKind::Scene;
}

} // namespace

bool isRenderableAssetRecord(const assets::AssetRecord& record) {
    return validateRenderableAssetRecord(record).empty();
}

std::vector<std::string> validateRenderableAssetRecord(const assets::AssetRecord& record) {
    std::vector<std::string> errors;
    if (record.id.empty()) {
        errors.push_back("Renderable asset record is missing id");
    }
    if (!isRenderableKind(record.kind)) {
        errors.push_back("Asset '" + record.id + "' is not a mesh or scene asset");
    }
    if (record.cookedPath.empty()) {
        errors.push_back("Asset '" + record.id + "' is missing cooked glTF path");
    } else {
        const auto extension = lowercaseExtension(record.cookedPath);
        if (extension != ".glb" && extension != ".gltf") {
            errors.push_back("Asset '" + record.id + "' cooked path must end in .glb or .gltf");
        }
    }
    return errors;
}

void MeshCatalog::clear() {
    meshes_.clear();
    handlesByAssetId_.clear();
    if (++generation_ == 0) {
        generation_ = 1;
    }
}

MeshHandle MeshCatalog::registerAsset(const assets::AssetRecord& record) {
    return registerAssetInternal(record, std::nullopt, std::nullopt, std::nullopt);
}

MeshHandle MeshCatalog::registerGltfAsset(
    const assets::AssetRecord& record,
    assets::GltfAssetMetadata metadata) {
    return registerAssetInternal(record, std::move(metadata), std::nullopt, std::nullopt);
}

MeshHandle MeshCatalog::registerImportedGltfAsset(
    const assets::AssetRecord& record,
    assets::GltfAssetMetadata metadata,
    assets::GltfSceneInfo sceneInfo) {
    return registerAssetInternal(record, std::move(metadata), std::move(sceneInfo), std::nullopt);
}

MeshHandle MeshCatalog::registerImportedGltfAsset(
    const assets::AssetRecord& record,
    assets::GltfAssetMetadata metadata,
    assets::GltfMeshData meshData) {
    assets::GltfSceneInfo sceneInfo = meshData.sceneInfo;
    return registerAssetInternal(
        record,
        std::move(metadata),
        std::move(sceneInfo),
        std::move(meshData));
}

const MeshAssetSource* MeshCatalog::find(MeshHandle handle) const {
    if (!handle.isValid() || handle.index >= meshes_.size() || handle.generation != generation_) {
        return nullptr;
    }
    return meshes_[handle.index].get();
}

const MeshAssetSource* MeshCatalog::findByAssetId(std::string_view assetId) const {
    const auto it = handlesByAssetId_.find(std::string(assetId));
    if (it == handlesByAssetId_.end()) {
        return nullptr;
    }
    return find(it->second);
}

bool MeshCatalog::contains(std::string_view assetId) const {
    return findByAssetId(assetId) != nullptr;
}

std::shared_ptr<const assets::GltfMeshData> MeshCatalog::sharedMeshData(std::string_view assetId) const {
    const auto* source = findByAssetId(assetId);
    if (!source || !source->meshData) {
        return {};
    }
    return {meshes_[source->handle.index], &*source->meshData};
}

std::size_t MeshCatalog::meshCount() const {
    return meshes_.size();
}

MeshHandle MeshCatalog::registerAssetInternal(
    const assets::AssetRecord& record,
    std::optional<assets::GltfAssetMetadata> metadata,
    std::optional<assets::GltfSceneInfo> sceneInfo,
    std::optional<assets::GltfMeshData> meshData) {
    if (!isRenderableAssetRecord(record)) {
        return {};
    }

    const auto existing = handlesByAssetId_.find(record.id);
    if (existing != handlesByAssetId_.end()) {
        return existing->second;
    }

    const auto index = static_cast<std::uint32_t>(meshes_.size());
    MeshHandle handle{index, generation_};

    auto source = std::make_shared<const MeshAssetSource>(MeshAssetSource{
        handle,
        record.id,
        record.kind,
        record.sourcePath,
        record.cookedPath,
        record.estimatedBytes,
        record.tags,
        std::move(metadata),
        std::move(sceneInfo),
        std::move(meshData),
    });
    const auto entry = handlesByAssetId_.emplace(record.id, handle).first;
    try {
        meshes_.push_back(std::move(source));
    } catch (...) {
        handlesByAssetId_.erase(entry);
        throw;
    }
    return handle;
}

} // namespace novacore::render
