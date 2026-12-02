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
constexpr std::size_t recordLimit=20000;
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
    if (!record) return "Unknown asset ID";
    return assets::loadStaticWorldMesh(*record,root_,mesh,bounds);
}
std::optional<std::string> AssetBrowser::loadCharacterPreview(std::string_view id,assets::GltfMeshData& mesh) const {
    const auto* record=find(id);
    if (!record||record->kind!=assets::AssetKind::Mesh) return "Select a catalog mesh";
    if (record->cookedPath.empty()||record->cookedPath.is_absolute()||
        lower(record->cookedPath.extension().string())!=".glb") return "Character preview requires a cooked project GLB";
    for (const auto& part:record->cookedPath) if (part=="..") return "Invalid cooked asset path";
    std::string error;
    const auto path=regularUnderRoot(root_,root_/record->cookedPath,128U*1024U*1024U,error);
    if (!path) return error;
    assets::GltfMeshData candidate;
    const auto loaded=assets::loadGltfMeshData(*path,candidate);
    if (!loaded.ok()) return loaded.errors.front();
    if (!candidate.animationData||candidate.animationData->skins.size()!=1)
        return "Character preview currently requires exactly one imported skin";
    if (candidate.primitives.empty()||candidate.vertexCount()>500000||candidate.indexCount()>1500000)
        return "Character geometry empty or exceeds preview limit";
    mesh=std::move(candidate);
    return {};
}
} // namespace novacore::editor
