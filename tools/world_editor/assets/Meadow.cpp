#include "assets/Meadow.hpp"
#include "assets/AssetBrowser.hpp"
#include "document/EditorSession.hpp"
#include <algorithm>
#include <array>
#include <charconv>
#include <cmath>
#include <numbers>
#include <sstream>
#include <unordered_set>

namespace novacore::editor {
namespace {
constexpr std::array<int,3> mats{4,9,16},tufts{4,5,6},herbs{2,3,4};
std::string title(const std::string& anchor,const MeadowSettings& s) {
    return "Meadow "+anchor+" "+std::to_string(s.width)+"x"+std::to_string(s.depth)+
           " D"+std::to_string(s.density)+" S"+std::to_string(s.seed);
}
// A cell has its own stream, so enlarging either axis leaves the original
// roots, species and heights intact on every platform.
struct Random {
    std::uint32_t state;
    std::uint32_t next() {
        state^=state<<13; state^=state>>17; state^=state<<5;
        return state;
    }
    float range(float lo,float hi) { return lo+(hi-lo)*static_cast<float>(next()>>8)/16777216.F; }
    const std::string& choose(const std::vector<std::string>& list) { return list[next()%list.size()]; }
};
void tile(MeadowPlan& result,const MeadowPalette& p,int x,int z) {
    const auto& s=result.settings;
    const auto d=s.density;
    Random rng{static_cast<unsigned>(s.seed+1)*0x9e3779b9u ^
               static_cast<unsigned>(x+1)*0x85ebca6bu ^ static_cast<unsigned>(z+1)*0xc2b2ae35u};
    const auto add=[&](const std::string& id,float dx,float dz,float yaw,float radius,float height) {
        world::WorldMeshInstance mesh{id,{0,yaw,0},{radius,height,radius}};
        result.parts.push_back({{}, {},{4.F*x+dx,0,4.F*z+dz},std::move(mesh)});
    };
    const float h=rng.range(.86F,1.08F);
    const auto turn=static_cast<float>(rng.next()%4)*90.F;
    add(p.base,0,0,(x||z)?turn:0,1,h);
    // Shuffle one site per square metre. Dense is a complete mat carpet.
    std::array<int,16> sites{};
    for (int i=0;i<16;++i) {
        sites[i]=i;
        std::swap(sites[i],sites[rng.next()%static_cast<unsigned>(i+1)]);
    }
    for (int i=0;i<mats[d];++i) {
        const auto site=sites[i];
        const float dx=static_cast<float>(site%4)-1.5F+rng.range(-.045F,.045F);
        const float dz=static_cast<float>(site/4)-1.5F+rng.range(-.045F,.045F);
        const float yaw=static_cast<float>(rng.next()%4)*90.F;
        add(p.mat,dx,dz,yaw,1,rng.range(.88F,1.16F)*h);
    }
    const auto& patch=rng.choose(p.patches);
    const float px=rng.range(-.46F,.46F),pz=rng.range(-.46F,.46F);
    const float angle=rng.range(0,360);
    add(patch,px,pz,angle,1,rng.range(.88F,d==0?1.45F:1.13F));
    for (int i=0;i<tufts[d]+herbs[d];++i) {
        const bool grass=i<tufts[d];
        const auto& id=grass?rng.choose(p.tufts):rng.choose(p.herbs);
        const float dx=rng.range(-1.62F,1.62F),dz=rng.range(-1.62F,1.62F);
        const float yaw=rng.range(0,360);
        const float size=rng.range(.82F,1.28F);
        // Keep roots at soil height. Sparse clumps have staggered high tips.
        const float accent=i==0?2.45F:i==1?1.85F:1.18F;
        const float rise=grass?(d==0?accent*rng.range(.9F,1.16F):rng.range(.93F,1.49F))
                              :size*rng.range(1.05F,1.38F);
        add(id,dx,dz,yaw,size,rise);
    }
}
} // namespace

bool MeadowPalette::ready() const {
    return !base.empty()&&!mat.empty()&&!patches.empty()&&!tufts.empty()&&!herbs.empty();
}
MeadowPalette meadowPalette(const AssetBrowser& browser) {
    MeadowPalette p;
    for (const auto& record:browser.records()) {
        if (record.kind!=assets::AssetKind::Mesh||record.cookedPath.empty()) continue;
        for (const std::string_view tag:record.tags) {
            if (tag=="meadow:base4") p.base=record.id;
            else if (tag=="meadow:mat1") p.mat=record.id;
            else if (tag=="meadow:patch") p.patches.push_back(record.id);
            else if (tag=="meadow:tuft") p.tufts.push_back(record.id);
            else if (tag=="meadow:herb") p.herbs.push_back(record.id);
            else if (tag.starts_with("meadow:limit:")) {
                const auto digits=tag.substr(13);
                std::size_t value{};
                const auto end=digits.data()+digits.size();
                const auto parsed=std::from_chars(digits.data(),end,value);
                if (parsed.ec==std::errc{}&&parsed.ptr==end&&value>0) p.limit=std::min(p.limit,value);
            }
        }
    }
    for (auto list:{&p.patches,&p.tufts,&p.herbs}) std::ranges::sort(*list);
    return p;
}
bool MeadowSettings::valid() const {
    return width>=1&&width<=8&&depth>=1&&depth<=8&&density>=0&&density<3&&seed>=0&&seed<=9999;
}
std::size_t MeadowSettings::count() const {
    return valid()?static_cast<std::size_t>(width*depth*(2+mats[density]+tufts[density]+herbs[density])):0;
}
MeadowPlan makeMeadow(const MeadowPalette& p,MeadowSettings s) {
    MeadowPlan result{s,p.limit,{},{}};
    if (!p.ready()||!s.valid()) return result;
    result.parts.reserve(s.count());
    for (int z=0;z<s.depth;++z) for (int x=0;x<s.width;++x) tile(result,p,x,z);
    for (const auto& part:result.parts) {
        const auto& id=std::get<world::WorldMeshInstance>(part.data).assetId;
        if (std::ranges::find(result.assets,id)==result.assets.end()) result.assets.push_back(id);
    }
    return result;
}
void positionMeadowPart(world::WorldObject& part,math::Vec3 origin,float yaw) {
    const float a=yaw*std::numbers::pi_v<float>/180.F,c=std::cos(a),s=std::sin(a);
    const auto v=part.position;
    part.position=origin+math::Vec3{c*v.x+s*v.z,0,c*v.z-s*v.x};
    auto& rotation=std::get<world::WorldMeshInstance>(part.data).rotationDegrees;
    rotation.y=std::remainder(rotation.y+yaw,360.F);
}

std::optional<MeadowSelection> meadowSelection(const world::WorldObject& object) {
    if (!object.name.starts_with("Meadow box-")||!std::holds_alternative<world::WorldMeshInstance>(object.data)) return {};
    std::istringstream input(object.name);
    std::string prefix;
    char x{},d{},seed{};
    MeadowSelection group;
    auto& s=group.settings;
    if (!(input>>prefix>>group.anchor>>s.width>>x>>s.depth>>d>>s.density>>seed>>s.seed) ||
        !s.valid()||title(group.anchor,s)!=object.name) return {};
    return group;
}

bool EditorSession::applyMeadow(const MeadowPlan& plan,math::Vec3 origin,float yaw,const MeadowPlan* previous) {
    if (drag||projectMapSource||plan.parts.empty()||plan.settings.count()!=plan.parts.size()) return false;
    std::vector<std::size_t> indices;
    if (previous) {
        const auto* active=object();
        const auto group=active?meadowSelection(*active):std::nullopt;
        if (!group) return false;
        for (std::size_t i=0;i<doc.objects.size();++i)
            if (doc.objects[i].name==active->name) indices.push_back(i);
        const auto& root=doc.objects[indices.front()];
        if (indices.size()!=previous->parts.size()||root.id!=group->anchor||
            !std::holds_alternative<world::WorldMeshInstance>(root.data)) {
            status="Meadow incomplete - place a new field"; return false;
        }
        origin=root.position;
        yaw=std::get<world::WorldMeshInstance>(root.data).rotationDegrees.y;
        for (std::size_t i=0;i<indices.size();++i) {
            auto expected=previous->parts[i];
            positionMeadowPart(expected,origin,yaw);
            const auto& old=doc.objects[indices[i]];
            const auto* mesh=std::get_if<world::WorldMeshInstance>(&old.data);
            const auto& wanted=std::get<world::WorldMeshInstance>(expected.data);
            if (!mesh||mesh->assetId!=wanted.assetId||!old.textureAssetId.empty()||mesh->blocksMovement.has_value()||
                (old.position-expected.position).lengthSquared()>1e-5F||
                (mesh->rotationDegrees-wanted.rotationDegrees).lengthSquared()>1e-5F||
                (mesh->scale-wanted.scale).lengthSquared()>1e-7F) {
                status="Meadow has individual edits - kept unchanged"; return false;
            }
        }
    }
    if (doc.objects.size()-indices.size()+plan.parts.size()>std::min(plan.limit,world::kWorldObjectLimit)) {
        status="Meadow exceeds map budget"; return false;
    }
    const auto saved=nextId;
    auto parts=plan.parts;
    std::unordered_set<std::string> ids;
    for (const auto& o:doc.objects) ids.insert(o.id);
    for (std::size_t i=0;i<parts.size();++i) {
        auto& part=parts[i];
        if (i<indices.size()) part.id=doc.objects[indices[i]].id;
        else do { part.id="box-"+std::to_string(nextId++); } while (!ids.insert(part.id).second);
        part.name=title(parts.front().id,plan.settings);
        positionMeadowPart(part,origin,yaw);
    }
    const auto version=std::max(doc.schemaVersion,world::kWorldMeshSchemaVersion);
    if (auto error=world::validateWorldDocument({version,doc.id,parts})) {
        nextId=saved;status=*error;return false;
    }
    SelectionOrder after;
    std::vector<ObjectDelta> changes;
    for (std::size_t i=0;i<parts.size();++i) {
        after.push_back(parts[i].id);
        if (i<indices.size()) changes.push_back({indices[i],doc.objects[indices[i]],std::move(parts[i])});
        else changes.push_back({doc.objects.size()+i-indices.size(),{},std::move(parts[i])});
    }
    for (auto i=indices.size();i>parts.size();--i)
        changes.push_back({indices[i-1],doc.objects[indices[i-1]],{}});
    commitOrdered(std::move(changes),std::move(after),"Meadow / "+std::to_string(parts.size())+" meshes",version);
    pendingMesh.reset();
    return true;
}
} // namespace novacore::editor
