#include "assets/AssetBrowser.hpp"
#include <fstream>
#include "assets/MapAssetUsage.hpp"
#include "novacore/assets/GltfDocument.hpp"
#include "novacore/assets/GltfMetadata.hpp"
#include "novacore/assets/WorldSurface.hpp"
#include "novacore/io/FileSystem.hpp"
#include <algorithm>
#include <cmath>
#include <limits>
#include <system_error>
#include <unordered_map>
#include <unordered_set>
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
bool atOrBelow(std::string_view path,std::string_view parent) {
    return parent.empty()||path==parent||
        (path.starts_with(parent)&&path.size()>parent.size()&&path[parent.size()]=='/');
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

std::optional<std::string> applyCharacterVisibility(const std::filesystem::path& root,
    const assets::AssetRecord& record,assets::GltfMeshData& mesh) {
    const auto sidecar=root/assets::metadataPathForCookedAsset(record);
    std::error_code ec;
    const auto status=std::filesystem::symlink_status(sidecar,ec);
    if (ec==std::errc::no_such_file_or_directory||
        (!ec&&status.type()==std::filesystem::file_type::not_found)) return {};
    if (ec) return "Cannot inspect character preview metadata: "+ec.message();
    std::string error;
    const auto path=regularUnderRoot(root,sidecar,manifestLimit,error);
    if (!path) return error;
    const auto file=io::readTextFile(*path);
    if (!file) return "Cannot read character preview metadata";
    core::ConfigDocument metadata;
    const auto result=core::parseJsonConfig(file->text,metadata);
    if (!result.ok()) return "Invalid character preview metadata: "+result.errors.front().message;
    const auto fieldCount=static_cast<std::size_t>(std::ranges::count_if(metadata.values(),[](const auto& entry) {
        return entry.first.starts_with("preview_hidden_nodes.");
    }));
    if (metadata.contains("preview_hidden_nodes")) return "preview_hidden_nodes must be a list of mesh-node names";
    if (!fieldCount) return {};
    if (metadata.stringOr("id","")!=record.id||std::filesystem::path(metadata.stringOr("export",""))!=record.cookedPath)
        return "Character preview metadata does not match the catalog asset";

    std::unordered_map<std::string,bool> guides;
    for (std::size_t index=0;index<fieldCount;++index) {
        const auto name=metadata.stringValue("preview_hidden_nodes."+std::to_string(index));
        if (!name||name->empty()||!guides.emplace(*name,false).second)
            return "Expected distinct mesh-node names in preview_hidden_nodes";
    }
    // Match node instances, not mesh indices. Visible rigid or skinned
    // nodes may share a mesh with a helper.
    std::unordered_set<std::size_t> hidden;
    for (const auto& node:mesh.nodes) {
        const auto guide=guides.find(node.name);
        if (guide==guides.end()||node.meshIndex<0) continue;
        if (guide->second) return "Ambiguous character preview guide name: "+node.name;
        guide->second=true;
        hidden.insert(node.nodeIndex);
    }
    for (const auto& [name,found]:guides)
        if (!found) return "Missing character preview guide mesh: "+name;
    std::erase_if(mesh.primitives,[&hidden](const auto& primitive) {
        return primitive.nodeIndex>=0&&hidden.contains(static_cast<std::size_t>(primitive.nodeIndex));
    });
    if (mesh.primitives.empty()) return "Character preview guides hide all geometry";
    return {};
}
}
std::string_view AssetBrowser::categoryPath(const assets::AssetRecord& record) {
    // The first valid category wins. Ambiguous metadata never duplicates a row.
    for (std::string_view tag:record.tags) {
        if (!tag.starts_with(categoryPrefix)) continue;
        const auto path=tag.substr(categoryPrefix.size());
        if (path.empty()||path.front()=='/'||path.back()=='/'||path.find('/')!=path.rfind('/')) continue;
        if (path.find_first_of("\t\r\n")!=path.npos||path.find("##")!=path.npos||
            path.front()==' '||path.back()==' '||path.find(" /")!=path.npos||path.find("/ ")!=path.npos) continue;
        return path;
    }
    return "Uncategorized";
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
    // Preserve the bytes we actually parsed for Play Map. Reading this path
    // again after import can bind the preview to a different file revision.
    const auto size=std::filesystem::file_size(*path,ec);
    if (ec||size>manifestLimit) return "Cannot read asset catalog";
    std::ifstream input(*path,std::ios::binary);
    std::string bytes(static_cast<std::size_t>(size),0);
    if (!input.read(bytes.data(),static_cast<std::streamsize>(bytes.size()))||
        input.peek()!=std::char_traits<char>::eof()||input.bad()) return "Cannot read asset catalog";
    core::ConfigDocument config;
    const auto parsed=core::parseJsonConfig(bytes,config);
    if (!parsed.ok()) return parsed.errors.front().message+" at offset "+std::to_string(parsed.errors.front().offset);
    const auto loaded=assets::parseAssetManifest(config,candidate);
    if (!loaded.ok()) return loaded.errors.front();
    if (candidate.recordCount()>recordLimit) return "Editor asset catalog exceeds 20000 records";
    std::vector<std::string> searchable,tags,folders,categories;
    AssetCategoryCounts objects;
    searchable.reserve(candidate.recordCount());
    categories.reserve(candidate.recordCount());
    for (const auto& record:candidate.records()) {
        auto label=lower(record.id)+" "+std::string(assets::assetKindName(record.kind));
        const auto cooked=record.cookedPath.generic_string();
        label+=" "+lower(cooked);
        folders.push_back(record.cookedPath.parent_path().generic_string());
        categories.emplace_back(categoryPath(record));
        label+=" "+lower(categories.back());
        for (const auto& tag:record.tags) {
            if (tag.starts_with(categoryPrefix)) continue;
            label+=" "+lower(tag);
            if (tag.starts_with(objectPrefix)&&tag.size()>objectPrefix.size()&&
                tag.find("##")==tag.npos&&tag.find_first_of("\t\r\n")==tag.npos) ++objects[tag];
            else tags.push_back(tag);
        }
        searchable.push_back(std::move(label));
    }
    std::sort(tags.begin(),tags.end());
    tags.erase(std::unique(tags.begin(),tags.end()),tags.end());
    auto sidecar=*path;
    sidecar.replace_extension(".thumbnails");
    const auto thumbPath=regularUnderRoot(root,sidecar,5U*1024U*1024U,error);
    thumbnails_=thumbPath?CatalogThumbnails::load(*thumbPath):CatalogThumbnails{};
    manifest_=std::move(candidate); root_=std::move(root); manifestBytes_=std::move(bytes);
    folders_=std::move(folders);
    objectCounts_=std::move(objects);
    categories_=std::move(categories);
    searchable_=std::move(searchable); tags_=std::move(tags);
    ++revision_;
    return {};
}
std::vector<std::size_t> AssetBrowser::filter(std::string_view query,
    std::optional<assets::AssetKind> kind,std::string_view tag,std::string_view folder,
    std::string_view category,AssetCategoryCounts* counts,const MapAssetUsage* used,std::string_view objectTag) const {
    const auto needle=lower(query);
    std::vector<std::string_view> terms;
    const std::string_view text=needle;
    auto cursor=text.find_first_not_of(" \t\r\n");
    while (cursor!=text.npos) {
        const auto end=text.find_first_of(" \t\r\n",cursor);
        terms.push_back(text.substr(cursor,end==text.npos?text.npos:end-cursor));
        cursor=end==text.npos?text.npos:text.find_first_not_of(" \t\r\n",end);
    }
    std::vector<std::size_t> result;
    const auto& list=manifest_.records();
    if (counts) {
        counts->clear();
        counts->emplace("",0);
    }
    for (std::size_t i=0;i<list.size();++i) {
        const auto& record=list[i];
        const auto& path=categories_[i];
        const bool matches=(objectTag.empty()||std::ranges::find(record.tags,objectTag)!=record.tags.end())&&
            (!used||used->find(record.id))&&atOrBelow(folders_[i],folder)&&(!kind||record.kind==*kind)&&
            (tag.empty()||std::ranges::find(record.tags,tag)!=record.tags.end())&&
            std::ranges::all_of(terms,[&](std::string_view term) { return searchable_[i].find(term)!=std::string::npos; });
        if (counts) {
            // Keep zero-count options visible while narrowing a search.
            (*counts)[path]+=matches;
            if (const auto slash=path.find('/');slash!=path.npos) (*counts)[path.substr(0,slash)]+=matches;
            counts->begin()->second+=matches;
        }
        if (matches&&atOrBelow(path,category)) result.push_back(i);
    }
    return result;
}
std::vector<std::string> AssetBrowser::childFolders(std::string_view folder,std::optional<assets::AssetKind> kind) const {
    std::unordered_set<std::string> children;
    const auto prefix=folder.empty()?std::string{}:std::string(folder)+"/";
    for (std::size_t i=0;i<folders_.size();++i) {
        const std::string_view directory=folders_[i];
        if ((kind&&manifest_.records()[i].kind!=*kind)||directory.size()<=prefix.size()||!directory.starts_with(prefix)) continue;
        children.emplace(directory.substr(0,directory.find('/',prefix.size())));
    }
    std::vector<std::string> result(children.begin(),children.end());
    std::ranges::sort(result);
    return result;
}
std::optional<std::string> AssetBrowser::loadStaticPreview(std::string_view id,
    assets::GltfMeshData& mesh,PreviewBounds& bounds) const {
    const auto* record=find(id);
    if (!record) return "Unknown asset ID";
    return assets::loadStaticWorldMesh(*record,root_,mesh,bounds);
}
std::optional<std::string> AssetBrowser::loadSurfaceMaterial(std::string_view id,assets::WorldSurfaceMaterial& surface) const {
    const auto* record=find(id);
    if (!record) return "Unknown texture asset ID";
    return assets::loadWorldSurfaceMaterial(*record,root_,surface);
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
    if (auto visibilityError=applyCharacterVisibility(root_,*record,candidate)) return visibilityError;
    mesh=std::move(candidate);
    return {};
}
} // namespace novacore::editor
