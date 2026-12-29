#pragma once
#include "assets/WorldMeshResources.hpp"
#include "viewport/WorldCostEstimate.hpp"
#include "novacore/core/ConfigDocument.hpp"
#include <algorithm>
#include <filesystem>
#include <fstream>

namespace novacore::editor::cost {

// Optional project preferences only rank catalog IDs. They never supply a
// filename to the importer and cannot bypass its normal validation.
inline std::string preferredVariant(const AssetBrowser& browser,const std::string& source) {
    if (browser.projectRoot().empty()) return {};
    const auto path=browser.projectRoot()/"configs"/"studio"/"mesh-variants.json";
    std::error_code ec;
    const auto length=std::filesystem::file_size(path,ec);
    if (ec||!length||length>65536) return {};
    std::string bytes(length,'\0');
    std::ifstream input(path,std::ios::binary);
    if (!input.read(bytes.data(),static_cast<std::streamsize>(length))) return {};
    core::ConfigDocument config;
    return core::parseJsonConfig(bytes,config).ok()?config.stringOr(source,{}):std::string{};
}

inline std::vector<Option> variants(const AssetBrowser& browser,const WorldMeshResources& resources,
                                    const std::string& source) {
    std::vector<Option> result;
    const auto* original=browser.find(source);
    if (!original||original->kind!=assets::AssetKind::Mesh) return result;
    const auto preferred=preferredVariant(browser,source);
    const auto category=AssetBrowser::categoryPath(*original);
    const auto type=std::ranges::find_if(original->tags,[](const auto& t){
        return t.starts_with(AssetBrowser::objectPrefix);
    });
    const auto* mesh=resources.sourceMesh(browser,source);
    const auto budget=mesh?triangles(*mesh):0;
    for (const auto& record:browser.records()) {
        if (record.id==source||record.kind!=assets::AssetKind::Mesh||record.cookedPath.empty()) continue;
        const bool sameType=type!=original->tags.end()&&std::ranges::find(record.tags,*type)!=record.tags.end();
        const bool categorized=!category.empty()&&category!="Uncategorized";
        const bool sameCategory=categorized&&AssetBrowser::categoryPath(record)==category;
        const bool priority=record.id==preferred;
        if (!priority&&!sameType&&!sameCategory&&(categorized||type!=original->tags.end())) continue;
        const auto* data=resources.sourceMesh(browser,record.id);
        const auto count=data?triangles(*data):0;
        // Don't load a whole library to fill the picker. Unknown counts are
        // resolved when the user explicitly previews a candidate.
        const bool suggested=priority||(sameType&&sameCategory&&count&&count<budget&&
            record.sourcePath==original->sourcePath&&!record.sourcePath.empty());
        result.push_back({record.id,count,suggested});
    }
    std::ranges::sort(result,[&](const Option& a,const Option& b) {
        if ((a.asset==preferred)!=(b.asset==preferred)) return a.asset==preferred;
        if (a.recommended!=b.recommended) return a.recommended;
        if (bool(a.triangles)!=bool(b.triangles)) return bool(a.triangles);
        if (a.triangles!=b.triangles) return a.triangles<b.triangles;
        return a.asset<b.asset;
    });
    return result;
}

// Keep collision authored as boxes intact. A model using an implicit collider
// inherits its shape from the asset itself, even with an explicit true flag.
// A differently shaped replacement needs a separate collision-authoring edit.
inline std::string checkVariant(const AssetBrowser& browser,const WorldMeshResources& resources,
                                const std::string& source) {
    const auto* edit=resources.replacement();
    const auto* original=browser.find(source);
    if (!edit||!original) return "Source model unavailable. Reopen the comparison.";
    world::WorldDocument affected;
    affected.objects.reserve(edit->changes().size());
    bool solid=false;
    for (const auto& change:edit->changes()) {
        const auto& mesh=std::get<world::WorldMeshInstance>(change.before->data);
        solid|=mesh.blocksMovement.value_or(assets::hasWorldCollisionBox(*original));
        affected.objects.push_back(*change.after);
    }
    if (solid) {
        const auto* a=resources.sourceBounds(browser,source);
        const auto* b=resources.sourceBounds(browser,edit->target());
        if (!a||!b||math::length(a->center-b->center)>.0001F||
            math::length(a->halfExtents-b->halfExtents)>.0001F)
            return "Movement bounds differ. Author explicit collision boxes before swapping this model.";
    }
    return WorldMeshResources::kitAssetsError(browser,affected);
}
} // namespace novacore::editor::cost
