#pragma once
#include "document/BodyOperations.hpp"
#include "document/CostSelection.hpp"
#include "document/MeshReplacement.hpp"
#include "novacore/world/WorldJson.hpp"

namespace novacore::editor {
inline int bodyOperationsContracts() {
    using namespace world;
    EditorSession e;
    const std::vector<std::string> posts{"a","west","three","post-4","e","f"};
    e.doc={kWorldMeshCollisionSchemaVersion,"arcade",{
        {"roof","Roof",{1,0,2},WorldMeshInstance{"high"}},
        {"roof-pier-7","Post",{21,1,1},WorldBox{}},
        {"other","Other",{20,0,0},WorldMeshInstance{"other",{},{1,1,1},false}},
        {"other.collider.1","Fitted",{20,1,0},WorldBox{}},
        {"spawn","Spawn",{},WorldMarker{"spawn"}},
        {"floor","Path",{},WorldBox{{2,1,2},false}},
        {"long",std::string(256,'L'),{},WorldBox{}}
    }};
    const auto first=e.doc.objects.size();
    for (std::size_t i=0;i<posts.size();++i)
        e.doc.objects.push_back({posts[i],"Post",{2.F+static_cast<float>(i),1,4},
            WorldBox{{.25F,1,.5F},true},"stone",2});
    const auto bytes=[](const EditorSession& session) {
        std::string json;
        if (serializeWorldJson(session.doc,json)) json.clear();
        return json;
    };
    const auto original=bytes(e);
    e.select("roof");
    if (original.empty()||e.selectionOrder()!=SelectionOrder{"roof"}||
        body::assign(e,"",posts)||body::assign(e,"spawn",posts)||body::assign(e,"roof",{})||
        body::assign(e,"roof",{"a","a"})||body::assign(e,"roof",{"a","missing"})||
        body::assign(e,"roof",{"a","floor"})||body::assign(e,"roof",{"a","spawn"})||
        body::assign(e,"roof",{"a","other.collider.1"})||body::assign(e,"roof",{"a","long"})||
        body::detach(e,{"other.collider.1"})||bytes(e)!=original||!e.history.empty()||e.dirty) return 1001;
    if (!body::assign(e,"roof",posts)||e.cursor!=1||e.history.back().changes.size()!=6||
        e.selected!="roof"||e.selectionOrder().size()!=7||e.selectionRank("roof-pier-7")) return 1002;
    const auto linked=bytes(e);
    e.undo();
    if (e.dirty||bytes(e)!=original||e.selectionOrder()!=SelectionOrder{"roof"}) return 1003;
    e.redo();
    if (bytes(e)!=linked||e.selectionOrder().size()!=7||body::assign(e,"other",{"roof-pier-7","a"})||
        body::detach(e,{"a","roof-pier-7"})||bytes(e)!=linked||e.cursor!=1) return 1004;
    e.select("other",SelectionMode::Extend);
    e.select("roof",SelectionMode::Toggle);
    if (e.selectionOrder()!=SelectionOrder{"other.collider.1","other"}) return 1029;
    e.select("a");
    e.setValue(1,2);
    if (e.selectionOrder()!=SelectionOrder{"a"}||e.doc.objects[first].position.y!=2||
        e.doc.objects[first+1].position.y!=1||e.doc.objects.front().position.y!=0) return 1005;
    e.undo();
    const std::array<std::size_t,1> hit{0};
    if (!e.selectGeometry(hit,false)||e.selected!="roof"||e.selectionOrder().size()!=7) return 1006;
    e.setValue(0,5);
    e.setValue(4,90);
    if (e.cursor!=3||e.doc.objects[1].position.x!=21||e.doc.objects[1].position.z!=1) return 1007;
    for (std::size_t i=0;i<posts.size();++i) {
        const auto& post=e.doc.objects[first+i];
        if (post.id!=posts[i]||post.position.x!=7||post.position.z!=1.F-static_cast<float>(i)||
            std::get<WorldBox>(post.data).halfExtents.x!=.5F||post.textureAssetId!="stone"||
            post.textureTiling!=2||body::owner(post)!="roof") return 1008;
    }
    const auto turned=bytes(e);
    GizmoConstraint yaw;
    yaw.mode=GizmoMode::Rotate;
    yaw.axis=1;
    e.beginGizmoDrag(yaw,0,0);
    e.updateRotationDrag(85);
    if (e.doc.objects[first].position.x!=4||e.doc.objects[first].position.z!=0) return 1009;
    e.finishDrag(true);
    if (e.cursor!=3||bytes(e)!=turned) return 1010;
    if (!cost::selectGroup(e,"a")||e.selected!="roof"||!cost::selectInstances(e,"high")||
        e.selectionOrder().size()!=7) return 1011;
    MeshReplacement swap;
    if (!swap.prepare(e,"low","high")||!swap.commit(e)||e.selectionOrder().size()!=7||
        body::owner(e.doc.objects[first])!="roof") return 1012;
    e.undo();
    if (bytes(e)!=turned) return 1013;
    e.redo();
    EditorSession restored;
    if (deserializeWorldJson(bytes(e),restored.doc)||!restored.selectMeshInstances("low")||
        restored.selectionOrder().size()!=7) return 1014;
    restored.select("a");
    const auto count=restored.doc.objects.size();
    restored.duplicateObject();
    const auto copy=restored.selected;
    if (copy=="roof"||restored.doc.objects.size()!=count+7||restored.selectionOrder().size()!=7||
        restored.selectionRank("a")) return 1015;
    for (std::size_t i=count+1;i<count+7;++i)
        if (body::owner(restored.doc.objects[i])!=copy) return 1016;
    restored.setValue(0,30);
    if (restored.doc.objects[first].position.x!=7||restored.doc.objects[count+1].position.x!=32) return 1017;
    restored.deleteObject();
    if (bytes(restored)!=bytes(e)) return 1018;
    restored.undo();
    if (restored.selected!=copy||restored.selectionOrder().size()!=7) return 1019;
    if (!body::detach(e,{"a","f"})||e.selectionOrder().size()!=5||e.selectionRank("a")||
        e.selectionRank("f")||!body::detached(e.doc.objects[first])) return 1020;
    e.undo();
    if (e.selectionOrder().size()!=7||body::owner(e.doc.objects[first])!="roof") return 1021;
    e.redo();
    e.setValue(0,10);
    if (e.doc.objects[first].position.x!=7||e.doc.objects[first+1].position.x!=12) return 1022;

    EditorSession project;
    project.bodyLinks.world="arcade";
    for (const auto& id:posts) project.bodyLinks.owners.emplace(id,"roof");
    if (deserializeWorldJson(original,project.doc)||!cost::selectGroup(project,"west")||
        project.selected!="roof"||project.selectionOrder().size()!=7||bytes(project)!=original) return 1023;
    if (!body::detach(project,{"west"})||project.selectionRank("west")) return 1024;
    project.undo();
    if (!project.selectionRank("west")||bytes(project)!=original) return 1025;
    project.redo();
    const auto released=bytes(project);
    if (deserializeWorldJson(released,project.doc)) return 1026;
    project.select("roof");
    if (project.selectionOrder().size()!=6||project.selectionRank("west")) return 1027;
    project.doc.id="unrelated";
    project.select("roof");
    if (project.selectionOrder()!=SelectionOrder{"roof"}) return 1028;
    return 0;
}
} // namespace novacore::editor
