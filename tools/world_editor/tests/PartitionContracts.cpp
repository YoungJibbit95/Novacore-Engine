#include "construction/PartitionRun.hpp"
#include "document/EditorSession.hpp"
#include "novacore/physics/CharacterController.hpp"
#include "novacore/render/Renderer.hpp"
#include "novacore/world/WorldJson.hpp"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <limits>

namespace novacore::editor {
namespace {
using namespace world;
using math::Vec3;
bool close(float a,float b) { return std::abs(a-b)<0.0001F; }
bool same(Vec3 a,Vec3 b) { return close(a.x,b.x)&&close(a.y,b.y)&&close(a.z,b.z); }

bool disjoint(const RunGeometry& geometry) {
    for (std::size_t i=0;i<geometry.count;++i) {
        const auto& a=geometry.boxes[i];
        for (std::size_t j=0;j<i;++j) {
            const auto& b=geometry.boxes[j];
            const auto d=a.center-b.center,h=a.half+b.half;
            if (std::abs(d.x)<h.x-0.0001F && std::abs(d.y)<h.y-0.0001F &&
                std::abs(d.z)<h.z-0.0001F) return false;
        }
    }
    return true;
}
bool geometry() {
    // All eight right-angle turns. Opening offsets follow the drawing
    // direction, and the corner has exactly one owner even at negative Y.
    for (bool x:{false,true}) for (float first:{-1.0F,1.0F}) for (float second:{-1.0F,1.0F}) {
        PartitionRun run;
        run.origin=Vec3{};
        run.baseY=-2;
        run.count=2;
        run.thickness=0.25F;
        run.maxPanel=1.5F;
        run.spans[0]={x,first*6,{OpeningKind::Door,1,2.25F,0.5F}};
        run.spans[1]={!x,second*4,{OpeningKind::Window,1.5F,1,-0.25F,0.75F}};
        const auto g=runGeometry(run);
        if (!g.ready() || !disjoint(g) || !close(g.length,10) ||
            !same(g.end,x?Vec3{first*6,-2,second*4}:Vec3{second*4,-2,first*6})) return false;
        float volume=0;
        bool lintel=false,sill=false;
        for (std::size_t i=0;i<g.count;++i) {
            const auto& b=g.boxes[i];
            const auto h=b.half;
            const auto alongX=run.spans[b.span].alongX;
            if ((alongX?h.x:h.z)>0.7501F || !close(alongX?h.z:h.x,0.125F)) return false;
            volume+=8*h.x*h.y*h.z;
            if (!b.span && b.name=="Opening lintel")
                lintel=close(x?b.center.x:b.center.z,first*3.5F) && close(b.center.y-h.y,0.25F);
            if (b.span && b.name=="Window sill")
                sill=close(x?b.center.z:b.center.x,second*1.75F) && close(b.center.y+h.y,-1.25F);
        }
        if (!lintel || !sill || !close(volume,(30-2.25F-1.5F)*0.25F)) return false;
        run.spans[0].distance=first*7;
        const auto resized=runGeometry(run);
        if (!resized.ready() || !close(x?resized.end.x:resized.end.z,first*7)) return false;
    }
    return true;
}

bool invalidInputs() {
    PartitionRun r;
    r.origin=Vec3{};
    r.count=1;
    r.spans[0]={true,4,{OpeningKind::Door}};
    const auto rejects=[](const PartitionRun& run) {
        const auto g=runGeometry(run);
        return g.error && !g.count;
    };
    constexpr float nan=std::numeric_limits<float>::quiet_NaN();
    constexpr float inf=std::numeric_limits<float>::infinity();
    const auto valid=r;
    r.grid=nan; if (!rejects(r)) return false;
    r=valid; r.grid=0; if (!rejects(r)) return false;
    r=valid; r.origin.reset(); if (!rejects(r)) return false;
    r=valid; r.origin->z=10000; if (!rejects(r)) return false;
    r=valid; r.origin->x=nan; if (!rejects(r)) return false;
    r=valid; r.baseY=9999; if (!rejects(r)) return false;
    r=valid; r.height=inf; if (!rejects(r)) return false;
    r=valid; r.thickness=0; if (!rejects(r)) return false;
    r=valid; r.maxPanel=-1; if (!rejects(r)) return false;
    r=valid; r.spans[0].distance=inf; if (!rejects(r)) return false;
    r=valid; r.spans[0].opening.width=0.89F; if (!rejects(r)) return false;
    r=valid; r.spans[0].opening.height=1.89F; if (!rejects(r)) return false;
    r=valid; r.spans[0].opening.offset=nan; if (!rejects(r)) return false;
    r=valid; r.spans[0].opening={OpeningKind::Window,1,2,0,1}; if (!rejects(r)) return false;
    r=valid; r.spans[0].opening={OpeningKind::Window,1,1,0,0}; if (!rejects(r)) return false;
    r=valid; r.spans[0].opening.offset=1.3F;
    if (!runGeometry(r).ready()) return false;
    r.count=2; r.spans[1]={false,2,{}};
    if (!rejects(r)) return false; // Adding a corner would cut into a jamb.
    r=valid; r.count=2; r.spans[1]={true,-2,{}};
    if (!rejects(r)) return false;
    r.spans[1]={false,2,{}}; r.spans[2]={true,-2,{}}; r.spans[3]={false,-4,{}}; r.count=4;
    if (!rejects(r)) return false;
    r.count=r.maxSpans+1; if (!rejects(r)) return false;
    r=valid; r.maxPanel=0.25F; r.spans[0]={false,-32,{}};
    const auto full=runGeometry(r,kWorldObjectLimit-128);
    if (!full.ready() || full.count!=128 || runGeometry(r,kWorldObjectLimit-127).ready()) return false;
    r.spans[0].distance=-32.25F;
    return rejects(r);
}

bool workplane() {
    EditorSession e;
    if (!beginRun(e,false)) return false;
    auto& run=*e.wall.run;
    run.baseY=2;
    render::RenderCamera3D camera;
    camera.position={0,6,0}; camera.pitchDegrees=-45;
    const auto p=runGridPoint(run,camera,800,600,400,300);
    if (!p || !same(*p,{0,2,4}) || runGridPoint(run,camera,800,600,-1,300)) return false;
    camera.pitchDegrees=45;
    if (runGridPoint(run,camera,800,600,400,300)) return false;
    if (!wallClick(e,{0.09F,2,4.14F}) || !same(*run.origin,{0,2,4.25F})) return false;
    run.axis=RunAxis::Z;
    e.wall.hover=Vec3{8,2,0.25F};
    const auto preview=hoverGeometry(run,*e.wall.hover,0);
    render::RenderFrameInfo frame;
    drawWallPreview(e,frame);
    if (!preview.ready() || !same(preview.end,{0,2,0.25F}) || run.count ||
        frame.worldLines.size()<preview.count*12 || e.dirty || !e.history.empty()) return false;
    const auto first=frame.worldLines.size()-preview.count*12;
    if (!same(frame.worldLines[first].start,preview.boxes[0].center-preview.boxes[0].half)) return false;
    if (!wallClick(e,*e.wall.hover) || run.count!=1 || !same(runGeometry(run).end,preview.end)) return false;
    run.axis=RunAxis::Dominant;
    if (!wallClick(e,{4,2,1.75F}) || !same(runGeometry(run).end,{4,2,0.25F})) return false;
    if (wallClick(e,{2,2,0.25F}) || run.count!=2 ||
        wallClick(e,{std::numeric_limits<float>::quiet_NaN(),0,1})) return false;
    backRun(e); backRun(e);
    if (!run.origin || run.count || placeRun(e)) return false;
    backRun(e);
    if (run.origin || e.dirty) return false;
    e.wall.leave();
    e.projectMapSource="fixture";
    return !beginRun(e,false) && !e.wall.active && !e.wall.run && e.nextId==1;
}

bool stairs() {
    EditorSession e;
    if (!beginRun(e,true) || !wallClick(e,{0,0,0})) return false;
    auto& run=*e.wall.run;
    run.steps=8; run.rise=0.2F; run.stairWidth=2; run.blocking=false;
    if (extendRun(e,false,-1.75F) || run.count || !extendRun(e,false,-4) || extendRun(e,true,4)) return false;
    const auto g=runGeometry(run);
    if (g.count!=8 || !disjoint(g)) return false;
    for (std::size_t i=0;i<g.count;++i) {
        const auto f=static_cast<float>(i);
        if (!same(g.boxes[i].center,{0,(f+1)*0.1F,-0.25F-0.5F*f}) ||
            !same(g.boxes[i].half,{1,(f+1)*0.1F,0.25F})) return false;
    }
    run.steps=0;
    if (placeRun(e)) return false;
    run.steps=65;
    if (placeRun(e)) return false;
    run.steps=8;
    if (!placeRun(e) || e.selectionOrder().size()!=8 || e.cursor!=1) return false;
    for (const auto& id:e.selectionOrder()) {
        const auto* part=findWorldObject(e.doc,id);
        if (!part || std::get<WorldBox>(part->data).blocksMovement) return false;
    }
    e.undo();
    return !e.dirty && e.selectionOrder().empty();
}

bool clearance() {
    // Sweep the actual character query through a generated opening. Verify
    // both sides of the collision contract without requiring a game project.
    EditorSession e;
    e.doc.objects.clear();
    if (!beginRun(e,false) || !wallClick(e,{-3,0,0})) return false;
    e.wall.run->next.kind=OpeningKind::Door;
    if (!extendRun(e,true,6) || !placeRun(e)) return false;
    physics::PhysicsWorld scene;
    scene.setImplicitBoundaryCollision(false);
    for (const auto& b:e.doc.objects) {
        const auto& shape=std::get<WorldBox>(b.data);
        scene.addStaticCollider({b.id,physics::SurfaceKind::Wall,b.position,shape.halfExtents,shape.blocksMovement});
    }
    physics::CharacterSweepQuery query;
    query.startPosition={0,0,-2};
    query.desiredDisplacement={0,0,4};
    query.enableStepUp=false; query.enableGroundSnap=false;
    const auto pass=scene.sweepCharacter(query);
    if (pass.hit || !close(pass.appliedDisplacement.z,4)) return false;
    query.startPosition.x=1.5F;
    const auto blocked=scene.sweepCharacter(query);
    if (!blocked.hit || blocked.appliedDisplacement.z>=2) return false;
    query.startPosition.x=0; query.height=2.6F;
    return scene.sweepCharacter(query).hit;
}

bool history(const std::filesystem::path& directory) {
    EditorSession e;
    e.select("wall-a"); e.select("crate",SelectionMode::Extend);
    const auto before=e.selectionOrder();
    const auto oldCount=e.doc.objects.size();
    e.doc.objects[0].id="box-1";
    if (!beginRun(e,false) || !wallClick(e,{2,0,2})) return false;
    e.wall.run->next.kind=OpeningKind::Door;
    if (!wallClick(e,{6,0,2}) || !extendRun(e,false,4)) return false;
    const auto g=runGeometry(*e.wall.run);
    e.wall.runTexture="test-material"; e.wall.runTiling=2;
    e.wall.run->spans[1].distance=0;
    if (placeRun(e) || e.dirty || e.nextId!=1 || e.selectionOrder()!=before || !e.history.empty()) return false;
    e.wall.run->spans[1].distance=4;
    e.wall.runTiling=-1;
    if (placeRun(e) || e.nextId!=1 || e.doc.objects.size()!=oldCount || !e.wall.run) return false;
    e.wall.runTiling=2;
    // The cursor proposes a third span. Only confirmed points are committed.
    e.wall.hover=Vec3{10,0,6};
    if (!placeRun(e) || !e.dirty || e.cursor!=1 || e.history.size()!=1 || e.wall.active ||
        e.doc.schemaVersion!=kWorldSurfaceSchemaVersion || e.doc.objects.size()!=oldCount+g.count) return false;
    const auto after=e.selectionOrder();
    if (after.size()!=g.count || after.empty() || e.selected!=after.back() || after.front()!="box-2") return false;
    for (std::size_t i=0;i<g.count;++i) {
        const auto& b=e.doc.objects[oldCount+i];
        const auto& shape=std::get<WorldBox>(b.data);
        if (b.id!=after[i] || !same(b.position,g.boxes[i].center) || !same(shape.halfExtents,g.boxes[i].half) ||
            !shape.blocksMovement || b.textureAssetId!="test-material" || b.textureTiling!=2) return false;
    }
    e.output=directory/"partition.world.json";
    std::string expected,actual;
    if (serializeWorldJson(e.doc,expected) || !e.save() || e.dirty) return false;
    e.undo();
    if (!e.dirty || e.doc.schemaVersion!=1 || e.selectionOrder()!=before || e.doc.objects.size()!=oldCount) return false;
    e.redo();
    if (e.dirty || e.selectionOrder()!=after || serializeWorldJson(e.doc,actual) || actual!=expected) return false;
    if (!beginRun(e,true) || !wallClick(e,{1,0,2}) || !e.load(e.output)) return false;
    return !e.wall.run && !e.wall.active && !e.dirty && e.history.empty() && e.selectionOrder().empty() &&
           !serializeWorldJson(e.doc,actual) && actual==expected;
}
}

int partitionContracts(const std::filesystem::path& directory) {
    auto failure=[](const char* name,int code) {
        std::cerr<<"Partition contract failed: "<<name<<'\n';
        return code;
    };
    if (!geometry()) return failure("corner, opening or volume",121);
    if (!invalidInputs()) return failure("invalid geometry or budget",122);
    if (!workplane()) return failure("workplane, preview or cancellation",123);
    if (!stairs()) return failure("treads or collision switch",124);
    if (!clearance()) return failure("doorway character sweep",125);
    if (!history(directory)) return failure("history, IDs or World JSON",126);
    return 0;
}
} // namespace novacore::editor
