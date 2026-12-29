#pragma once
#include "document/ArrangeSelection.hpp"
#include "document/KitLibrary.hpp"
#include <charconv>
#include <format>

namespace novacore::editor::assembly {
using math::Vec3;
inline constexpr std::string_view prefix="Assembly-";

inline bool label(std::string_view text) {
    return text.size()<=40&&kit::detail::validName(text)&&!text.contains("--")&&
        text.front()!='-'&&text.back()!='-';
}
inline std::string familyOf(std::string_view id) {
    if (!id.starts_with(prefix)) return {};
    id.remove_prefix(prefix.size());
    const auto split=id.find("--");
    if (split==id.npos||!label(id.substr(0,split))||!label(id.substr(split+2))) return {};
    return std::string(id.substr(0,split));
}

inline bool partKey(std::string_view key) {
    if (!key.starts_with('p')) return false;
    key.remove_prefix(1);
    const auto end=key.find_first_not_of("0123456789");
    if (key.empty()||end==0) return false;
    return end==key.npos||std::ranges::find(group::suffixes,key.substr(end))!=group::suffixes.end();
}

inline std::string validate(const WorldDocument& source) {
    if (auto error=kit::detail::validate(source);!error.empty()) return error;
    std::vector<bool> linked(source.objects.size());
    group::buildings(source,[&](auto,auto body,auto){linked[body]=true;});
    for (std::size_t i=0;i<source.objects.size();++i) {
        const auto& o=source.objects[i];
        const auto& id=o.id;
        const bool legacyPart=linked[i]&&!body::marked(o);
        if (!partKey(id)||legacyPart!=(id.find_first_of(".-")!=id.npos))
            return "Invalid component or broken collision link: "+id;
    }
    if (linked.back()) return "Anchor the assembly to a model or independent box.";
    return {};
}

// Stable component keys are local to the family. Re-anchoring a variant
// changes the origin and order, never the keys of its parts or colliders.
inline std::string capture(const EditorSession& e,WorldDocument& result) {
    WorldDocument source;
    if (auto error=kit::capture("Selection",e,source);!error.empty()) return error;
    std::vector<std::string> keys;
    for (std::size_t i=0;i<source.objects.size();++i) keys.push_back("p"+std::to_string(i));
    // Explicit bodies keep their own stable key. Record the model row
    // before renaming either side, including bodies ordered before the model.
    std::vector<std::size_t> owners(keys.size(),keys.size());
    group::buildings(source,[&](auto model,auto child,auto ending) {
        if (ending.empty()) owners[child]=model;
        else keys[child]=keys[model]+std::string(ending);
        if (child+1==keys.size()) keys[child].clear();
    });
    if (keys.back().empty()) return "Make a model or independent box active to anchor the assembly.";
    for (std::size_t i=0;i<keys.size();++i) {
        auto& o=source.objects[i];
        o.id=keys[i];
        if (const auto tag=o.name.rfind(" | asm ");tag!=o.name.npos) {
            const auto end=body::marked(o)?o.name.rfind(body::marker):o.name.size();
            o.name.erase(tag,end-tag);
        }
        if (o.name.starts_with("Meadow ")) o.name="Copy of "+o.name;
        if (owners[i]!=keys.size()&&!body::setOwner(o,keys[owners[i]]))
            return "Cannot store the model link for "+o.id+". Shorten the body name.";
    }
    if (auto error=validate(source);!error.empty()) return error;
    result=std::move(source);
    return {};
}

inline void anchor(WorldDocument& source,std::size_t index) {
    const auto pivot=source.objects[index].position;
    for (auto& o:source.objects) o.position=o.position-pivot;
    std::rotate(source.objects.begin()+index,source.objects.begin()+index+1,source.objects.end());
}

struct Settings {
    Vec3 start{},end{12,0,0};
    float spacing=6.F,scale=1.F,yaw{};
    bool ground=true,base=true;
    std::string target;
    float length() const { return std::hypot(end.x-start.x,end.z-start.z); }
};

// A normal World ID identifies the instance. Its anchor's readable suffix
// preserves the variant, scale, rotation, ground offset and part count without
// a map sidecar or runtime schema change.
inline std::string instanceOf(std::string_view id) {
    if (!id.starts_with("asm.")) return {};
    const auto family=id.find('.',4);
    if (family==id.npos||!label(id.substr(4,family-4))) return {};
    const auto end=id.find('.',family+1);
    if (end==id.npos||end==family+1||id.find_first_not_of("0123456789",family+1)!=end) return {};
    return std::string(id.substr(0,end+1));
}

template<class T>
bool read(std::string_view& text,T& value) {
    if (!text.starts_with(' ')) return false;
    text.remove_prefix(1);
    const auto [end,error]=std::from_chars(text.data(),text.data()+text.size(),value);
    if (error!=std::errc{}) return false;
    text.remove_prefix(end-text.data());
    return true;
}

inline std::string selected(const EditorSession& e,std::string_view family,Settings& settings,
                            std::vector<std::size_t>& rows) {
    const auto target=instanceOf(e.selected);
    if (family.empty()||!target.starts_with("asm."+std::string(family)+"."))
        return "Select one placed member of this family.";
    std::size_t expected=0;
    rows.clear();
    for (std::size_t i=0;i<e.doc.objects.size();++i) {
        const auto& o=e.doc.objects[i];
        if (!o.id.starts_with(target)) continue;
        if (!groupGeometry(o)||!partKey(std::string_view(o.id).substr(target.size())))
            return "Unrelated or protected member: "+o.id;
        rows.push_back(i);
        const auto tag=o.name.rfind(" | asm ");
        if (tag==o.name.npos) continue;
        std::string_view tail(o.name);
        if (body::marked(o)) tail=tail.substr(0,tail.rfind(body::marker));
        tail.remove_prefix(tag+7);
        const auto split=tail.find(' ');
        float height{};
        if (expected||split==tail.npos||!label(tail.substr(0,split))) return "Ambiguous assembly anchor.";
        tail.remove_prefix(split);
        if (!read(tail,settings.scale)||!read(tail,settings.yaw)) return "Invalid assembly anchor.";
        settings.base=!tail.starts_with(" anchor ");
        if (!settings.base) tail.remove_prefix(7);
        else if (!read(tail,height)) return "Invalid assembly ground offset.";
        if (!read(tail,expected)||!expected||!tail.empty()) return "Invalid assembly size.";
        settings.start=settings.end=o.position-Vec3{0,height,0};
    }
    if (!expected||expected!=rows.size()) return "Incomplete assembly. Restore its original members first.";
    // A user can bind a new body after placing a variant. Replacing just
    // one side of such a link would silently orphan or move a neighbour.
    bool external=false;
    group::buildings(e,[&](auto model,auto part,auto) {
        if (e.doc.objects[model].id.starts_with(target)!=e.doc.objects[part].id.starts_with(target))
            external=true;
    });
    if (external) return "Collision link crosses the assembly boundary. Detach it before updating.";
    settings.target=target;
    settings.ground=false;
    return {};
}

template<class Bounds,class Support>
Arrangement plan(const EditorSession& e,std::shared_ptr<const WorldDocument> source,const Settings& s,
                 Bounds bounds,Support support) {
    Arrangement a;
    a.assembly=true;
    a.owner=&e;
    a.generation=e.documentGeneration;
    a.revision=e.revision;
    a.selection=e.selectionVersion();
    a.firstId=a.nextId=e.nextId;
    a.sourceCount=e.doc.objects.size();
    a.mode=ArrangeMode::Copy;
    a.kit=source;
    a.start=s.start;
    a.end=s.end;
    a.instance=s.target;
    const auto fail=[&](std::string error) {
        a.error=std::move(error);
        return std::move(a);
    };
    if (!a.current(e)||!source) return fail("Open a World map and finish the current edit.");
    const auto family=familyOf(source->id);
    if (family.empty()) return fail("Choose an assembly variant.");
    if (auto error=validate(*source);!error.empty()) return fail(error);
    const auto variant=source->id.substr(prefix.size()+family.size()+2);
    const auto length=s.length();
    const auto finite=[](Vec3 v){return std::isfinite(v.x)&&std::isfinite(v.y)&&std::isfinite(v.z);};
    if (!finite(s.start)||!finite(s.end)||!std::isfinite(length)||!std::isfinite(s.spacing)||
        !(s.spacing>=.01F)||!(s.scale>0)||!std::isfinite(s.scale)||!(std::abs(s.yaw)<=360.F))
        return fail("Enter finite endpoints, positive scale, spacing >= 0.01 m and yaw within +/-360.");
    if (!a.instance.empty()) {
        Settings found;
        if (auto error=selected(e,family,found,a.replaced);!error.empty()) return fail(error);
        if (a.instance!=found.target||length!=0) return fail("Update only the selected instance.");
    }
    const auto room=e.room()+a.replaced.size();
    const auto parts=source->objects.size();
    const double intervals=std::floor(static_cast<double>(length)/s.spacing+1.e-6);
    if (intervals>static_cast<double>(world::kWorldObjectLimit)) return fail("Segment exceeds the World object budget.");
    const auto count=static_cast<std::size_t>(intervals)+1;
    a.requested=parts*count;
    if (a.requested>room) return fail(objectBudgetError(a.requested,room));

    auto unit=source->objects;
    for (std::size_t i=0;i<unit.size();++i) {
        auto& o=unit[i];
        const auto* local=bounds(source->objects[i]);
        if (!local&&(std::holds_alternative<world::WorldMeshInstance>(o.data)||!o.textureAssetId.empty()))
            return fail("Missing mesh or surface for "+o.id);
        o.position=o.position*s.scale;
        if (auto* box=std::get_if<world::WorldBox>(&o.data)) {
            if (std::remainder(s.yaw,90.F)!=0) return fail("Box collision requires quarter turns.");
            box->halfExtents=box->halfExtents*s.scale;
        } else {
            auto& mesh=std::get<world::WorldMeshInstance>(o.data);
            mesh.scale=mesh.scale*s.scale;
        }
        group::turn(o,{},s.yaw);
        a.sourceBounds.include(o,local);
    }
    const auto size=a.sourceBounds.high-a.sourceBounds.low;
    const auto direction=length>0?(s.end-s.start)*(1.F/length):Vec3{};
    const auto width=std::abs(direction.x)*size.x+std::abs(direction.z)*size.z;
    if (count>1&&width>s.spacing+1.e-4F)
        return fail(std::format("Overlapping units. Increase spacing to at least {:.2f} m.",width));
    std::unordered_set<std::string> used;
    for (const auto& o:e.doc.objects) if (o.id.starts_with("asm.")) used.insert(instanceOf(o.id));

    WorldDocument batch{std::max(e.doc.schemaVersion,source->schemaVersion),e.doc.id,{}};
    batch.objects.reserve(a.requested);
    a.sources.reserve(a.requested);
    const auto height=s.base?-a.sourceBounds.low.y:0.F;
    const auto tag=std::format(" | asm {} {} {} {} {}",variant,s.scale,s.yaw,
                               s.base?std::format("{}",height):"anchor",parts);
    for (std::size_t step=0;step<count;++step) {
        auto point=s.start+direction*(static_cast<float>(step)*s.spacing);
        if (s.ground) {
            const auto y=support(point);
            if (!y) return fail("No flat support under unit "+std::to_string(step+1)+". Adjust height.");
            point.y=*y;
        }
        point.y+=height;
        auto id=a.instance;
        if (id.empty()) {
            do { id="asm."+family+"."+std::to_string(a.nextId++)+"."; } while (used.contains(id));
        }
        for (std::size_t i=0;i<parts;++i) {
            auto o=unit[i];
            o.id=id+o.id;
            if (const auto owner=body::owner(unit[i]);!owner.empty()&&!body::setOwner(o,id+std::string(owner)))
                return fail("Cannot store the model link for "+o.id+". Shorten the body name.");
            o.position=o.position+point;
            // A detached independent box can be the anchor. Its explicit
            // override must remain the final suffix through a round trip.
            if (i+1==parts) o.name.insert(body::detached(o)?o.name.rfind(body::marker):o.name.size(),tag);
            a.previewBounds.include(o,bounds(source->objects[i]));
            a.sources.push_back(i);
            batch.objects.push_back(std::move(o));
        }
    }
    if (auto error=world::validateWorldDocument(batch)) return fail(*error);
    std::set<arrange::Pose> poses;
    for (const auto& o:batch.objects)
        if (!poses.insert(arrange::pose(o)).second) return fail("Two parts would coincide.");
    for (const auto& o:e.doc.objects) {
        if (!groupGeometry(o)||(!a.instance.empty()&&o.id.starts_with(a.instance))) continue;
        if (poses.contains(arrange::pose(o))) return fail("Duplicate geometry at "+o.id);
    }
    a.objects=std::move(batch.objects);
    return a;
}
} // namespace novacore::editor::assembly
