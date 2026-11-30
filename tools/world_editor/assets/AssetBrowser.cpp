#include "assets/AssetBrowser.hpp"
#include "novacore/assets/GltfDocument.hpp"
#include <algorithm>
#include <cmath>
#include <limits>
#include <system_error>
#include <utility>

namespace novacore::editor {
namespace {
constexpr std::uintmax_t manifestLimit=4U*1024U*1024U;
constexpr std::uintmax_t previewLimit=64U*1024U*1024U;
constexpr std::size_t recordLimit=20000;
constexpr std::size_t vertexLimit=500000;
constexpr std::size_t indexLimit=1500000;
std::string lower(std::string_view s) {
    std::string result(s);
    for (auto& c:result) if (c>='A'&&c<='Z') c=static_cast<char>(c-'A'+'a');
    return result;
}
bool inside(const std::filesystem::path& root,const std::filesystem::path& child) {
    auto a=root.begin(),b=child.begin();
    for (;a!=root.end();++a,++b) if (b==child.end()||*a!=*b) return false;
    return b!=child.end();
}
std::optional<std::filesystem::path> regularUnderRoot(const std::filesystem::path& root,
    const std::filesystem::path& path,std::uintmax_t limit,std::string& error) {
    std::error_code ec;
    const auto resolved=std::filesystem::canonical(path,ec);
    if (ec||!inside(root,resolved)||!std::filesystem::is_regular_file(resolved,ec)||ec) {
        error="Missing or outside project root: "+path.filename().string(); return {};
    }
    const auto size=std::filesystem::file_size(resolved,ec);
    if (ec||size==0||size>limit) { error="File empty, unreadable or exceeds preview limit"; return {}; }
    return resolved;
}
bool finite(math::Vec3 p) {
    return std::isfinite(p.x)&&std::isfinite(p.y)&&std::isfinite(p.z)&&
        std::abs(p.x)<=10000&&std::abs(p.y)<=10000&&std::abs(p.z)<=10000;
}
}
std::optional<std::string> AssetBrowser::load(const std::filesystem::path& manifest,
                                              const std::filesystem::path& projectRoot) {
    std::error_code ec;
    auto root=std::filesystem::canonical(projectRoot,ec);
    if (ec||!std::filesystem::is_directory(root,ec)||ec) return "Invalid project asset root";
    std::string error;
    const auto path=regularUnderRoot(root,manifest.is_absolute()?manifest:root/manifest,manifestLimit,error);
    if (!path) return error;
    assets::AssetManifest candidate;
    const auto loaded=assets::loadAssetManifestFromJson(*path,candidate);
    if (!loaded.ok()) return loaded.errors.front();
    if (candidate.recordCount()>recordLimit) return "Editor asset catalog exceeds 20000 records";
    std::vector<std::string> searchable,tags;
    searchable.reserve(candidate.recordCount());
    for (const auto& record:candidate.records()) {
        auto label=lower(record.id)+" "+std::string(assets::assetKindName(record.kind));
        for (const auto& tag:record.tags) {
            label+=" "+lower(tag);
            tags.push_back(tag);
        }
        searchable.push_back(std::move(label));
    }
    std::sort(tags.begin(),tags.end());
    tags.erase(std::unique(tags.begin(),tags.end()),tags.end());
    manifest_=std::move(candidate); root_=std::move(root);
    searchable_=std::move(searchable); tags_=std::move(tags);
    return {};
}
std::vector<std::size_t> AssetBrowser::filter(std::string_view query,
    std::optional<assets::AssetKind> kind,std::string_view tag) const {
    const auto needle=lower(query);
    std::vector<std::size_t> result;
    const auto& list=manifest_.records();
    for (std::size_t i=0;i<list.size();++i) {
        const auto& record=list[i];
        if (kind&&record.kind!=*kind) continue;
        if (!tag.empty()&&std::find(record.tags.begin(),record.tags.end(),tag)==record.tags.end()) continue;
        if (searchable_[i].find(needle)!=std::string::npos) result.push_back(i);
    }
    return result;
}
std::optional<std::string> AssetBrowser::loadStaticPreview(std::string_view id,
    assets::GltfMeshData& mesh,PreviewBounds& bounds) const {
    const auto* record=find(id);
    if (!record||record->kind!=assets::AssetKind::Mesh) return "Select a catalog mesh";
    if (record->cookedPath.empty()||record->cookedPath.is_absolute()||
        lower(record->cookedPath.extension().string())!=".glb") return "Preview requires a cooked project GLB";
    for (const auto& part:record->cookedPath) if (part=="..") return "Invalid cooked asset path";
    std::string error;
    const auto path=regularUnderRoot(root_,root_/record->cookedPath,previewLimit,error);
    if (!path) return error;
    // Existing importer owns glTF semantics. This tool is for trusted
    // project manifests/assets, not an untrusted-file sandbox.
    assets::GltfMeshData candidate;
    const auto loaded=assets::loadGltfMeshData(*path,candidate);
    if (!loaded.ok()) return loaded.errors.front();
    if (candidate.sceneInfo.skinCount||candidate.sceneInfo.animationCount)
        return "Skinned/animated meshes require the upcoming animation workspace";
    if (candidate.primitives.empty()||candidate.vertexCount()>vertexLimit||
        candidate.indexCount()>indexLimit) return "Mesh empty or exceeds static preview geometry limit";
    math::Vec3 low{10000,10000,10000},high{-10000,-10000,-10000};
    bool any=false;
    for (const auto& primitive:candidate.primitives) {
        if (primitive.skinIndex>=0||!primitive.joints.empty()) return "Skinned mesh preview is unsupported";
        for (const auto p:primitive.positions) {
            if (!finite(p)) return "Mesh contains invalid/out-of-range positions";
            low={std::min(low.x,p.x),std::min(low.y,p.y),std::min(low.z,p.z)};
            high={std::max(high.x,p.x),std::max(high.y,p.y),std::max(high.z,p.z)};
            any=true;
        }
    }
    if (!any||math::length(high-low)<0.0001F) return "Mesh has no usable preview bounds";
    bounds={(low+high)*0.5F,(high-low)*0.5F};
    mesh=std::move(candidate);
    return {};
}
} // namespace novacore::editor
