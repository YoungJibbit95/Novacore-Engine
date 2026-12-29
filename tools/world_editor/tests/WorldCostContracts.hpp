#pragma once
#include "viewport/WorldCostEstimate.hpp"

namespace novacore::editor {
inline int worldCostContracts() {
    using namespace world;
    using cost::detail::Geometry;
    assets::GltfMeshData data;
    auto& p=data.primitives.emplace_back();
    p.indices.resize(300);
    auto streams=std::make_shared<assets::GltfPrimitiveData::IndexLods>();
    (*streams)[0].resize(150);
    (*streams)[1].resize(75);
    p.indexLods=streams;
    data.primitives.emplace_back().indices.resize(9);
    if (cost::triangles(data)!=103||cost::detail::counts(data)!=cost::detail::Counts{103,53,28}) return 901;
    (*streams)[1].clear();
    if (cost::detail::counts(data).back()!=53) return 902;
    cost::Selection sample{true,cost::detail::Projection::Hit{{},2,20,30},cost::detail::counts(data)};
    if (sample.geometryLevel()!=1) return 915;
    sample.triangles={103,103,103};
    if (sample.geometryLevel()!=0) return 916;
    sample.triangles={103,103,40};
    if (sample.geometryLevel()!=2) return 917;
    sample.visible.reset();
    if (sample.geometryLevel()) return 918;

    cost::View view{{},800,600,{200,150,400,300}};
    view.camera.position={};
    view.camera.verticalFovDegrees=90;
    view.camera.nearPlane=.1F;
    view.camera.farPlane=50;
    unsigned loads=0;
    const auto lookup=[&](const std::string& id)->std::optional<Geometry> {
        ++loads;
        if (id=="heavy") return Geometry{{{},{1,1,1}},{100,50,25}};
        if (id=="light") return Geometry{{{},{.5F,.5F,.5F}},{3,3,3}};
        if (id=="offset") return Geometry{{{0,0,-5},{.25F,.25F,1}},{18,18,18}};
        return {};
    };
    WorldDocument doc{kWorldMeshCollisionSchemaVersion,"cost",{
        {"b","Medium",{0,0,10},WorldMeshInstance{"heavy"}},
        {"a","Near",{0,0,4},WorldMeshInstance{"heavy"}},
        {"c","Far",{0,0,20},WorldMeshInstance{"heavy"}},
        {"d","Behind",{0,0,-2},WorldMeshInstance{"heavy"}},
        {"e","Under dock",{10,0,10},WorldMeshInstance{"heavy"}},
        {"f","Past far plane",{0,0,52},WorldMeshInstance{"heavy"}},
        {"g","Missing",{},WorldMeshInstance{"missing"}},
        {"h","Missing again",{},WorldMeshInstance{"missing"}},
        {"spawn","Spawn",{0,0,4},WorldMarker{"spawn"}},
        {"part","Body",{0,0,4},WorldBox{}}
    }};
    const auto estimate=[&](std::span<const ObjectDelta> changes={}) {return cost::detail::collect(doc,view,changes,lookup);};
    auto report=estimate();
    if (loads!=2||report.items.size()!=3||report.triangles!=175||report.missing!=2||
        report.items[0].id!="a"||report.items[1].row!=0||report.items[2].id!="c") return 903;
    const auto close=[](float x,float y){return std::abs(x-y)<.01F;};
    const auto rect=report.items[0].pixels;
    if (!close(rect.x,300)||!close(rect.y,200)||!close(rect.w,200)||!close(rect.h,200)) return 904;
    const cost::detail::Projection projected{view};
    for (std::size_t i=0;i<3;++i) {
        const auto& object=doc.objects[i];
        const auto hit=projected.visible(object,std::get<WorldMeshInstance>(object.data),{{},{1,1,1}});
        if (!hit||hit->lod!=std::array<std::size_t,3>{1,0,2}[i]||
            !close(hit->nearestDepth,object.position.z-1)||
            !close(hit->span,i==1?0.F:600.F/hit->nearestDepth)) return 914;
    }

    // B uses the new asset's own bounds. The row at the left edge disappears
    // because its smaller replacement is wholly covered by the dock.
    doc.objects[0].position.x=7.6F;
    report=estimate();
    if (report.items.size()!=3||report.items.front().id!="b"||!close(report.items.front().pixels.x,200)||
        !close(report.items.front().pixels.w,20)||report.triangles!=225) return 905;
    std::vector<ObjectDelta> changes;
    for (const std::size_t row:{1,0}) {
        auto after=doc.objects[row];
        std::get<WorldMeshInstance>(after.data).assetId="light";
        changes.push_back({row,doc.objects[row],after});
    }
    const auto trial=estimate(changes);
    if (trial.items.size()!=2||trial.triangles!=28||trial.items[1].asset!="light"||
        trial.items[1].id!="a"||estimate().triangles!=report.triangles) return 906;

    doc.objects.resize(1);
    auto& item=doc.objects.front();
    item.position={};
    view.camera.farPlane=.5F;
    report=estimate();
    if (report.items.size()!=1||!close(report.items.front().pixels.w,400)||
        !close(report.items.front().pixels.h,300)) return 907;
    item.position={0,0,-.95F};
    if (!estimate().items.empty()) return 908;
    view.camera.farPlane=50;
    item.position={10,0,8};
    item.data=WorldMeshInstance{"offset",{0,90,0},{1,1,2}};
    if (estimate().triangles!=18) return 909;
    std::get<WorldMeshInstance>(item.data).rotationDegrees={};
    if (!estimate().items.empty()) return 910;
    item.data=WorldMeshInstance{"heavy"};
    item.position={10,0,0};
    view.camera.yawDegrees=90;
    if (estimate().triangles!=50) return 911;
    view.region={};
    if (!estimate().items.empty()) return 912;
    return 0;
}
} // namespace novacore::editor
