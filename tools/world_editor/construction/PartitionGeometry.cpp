#include "construction/PartitionRun.hpp"
#include "novacore/world/WorldDocument.hpp"
#include <algorithm>
#include <cmath>

namespace novacore::editor {
namespace {
using math::Vec3;
constexpr float limit=world::kWorldCoordinateLimit;
bool within(float value,float lo,float hi) { return value>=lo && value<=hi; }
bool fits(float c,float half) {
    return half>=0.001F && std::abs(static_cast<double>(c))+half<=limit;
}
struct Footprint {
    float x0,x1,z0,z1;
    bool intersects(Footprint other) const {
        return std::min(x1,other.x1)>std::max(x0,other.x0) &&
               std::min(z1,other.z1)>std::max(z0,other.z0);
    }
};

// Coordinates along a directed span are in metres from the previous corner.
// Only this emitter maps local intervals to world-space boxes.
struct Builder {
    RunGeometry& out;
    std::size_t existing;
    const PartitionRun& run;
    std::array<Footprint,PartitionRun::maxSpans> footprints{};

    const char* segment(std::size_t index) {
        const auto& span=run.spans[index];
        const float length=std::abs(span.distance);
        if (!within(length,0.05F,2*limit)) return "Choose a span of at least 0.05 m inside the world.";
        const float sign=span.distance<0?-1.0F:1.0F;
        const Vec3 axis=span.alongX?Vec3{sign,0,0}:Vec3{0,0,sign};
        const auto start=out.end;
        out.end=start+axis*length;
        out.length+=length;
        const float radius=0.5F*(run.stairs?run.stairWidth:run.thickness);
        auto box=[&](const char* name,float from,float to,float bottom,float top)->const char* {
            if (out.count>=out.maxBoxes) return "Over 128 boxes. Increase panel length or start another run.";
            if (existing>=world::kWorldObjectLimit-out.count) return "The document has no room for all boxes.";
            const float half=(to-from)*0.5F;
            const Vec3 center=start+axis*((from+to)*0.5F)+Vec3{0,(bottom+top)*0.5F,0};
            const Vec3 h{span.alongX?half:radius,(top-bottom)*0.5F,span.alongX?radius:half};
            if (!fits(center.x,h.x)||!fits(center.y,h.y)||!fits(center.z,h.z))
                return "Part outside the world or too small.";
            out.boxes[out.count++]={name,center,h,index};
            return nullptr;
        };
        if (run.stairs) {
            if (span.opening.kind!=OpeningKind::Solid) return "Stairs cannot have an opening.";
            const float tread=length/static_cast<float>(run.steps);
            if (tread<0.25F) return "Allow at least 0.25 m of run per tread.";
            for (int step=0;step<run.steps;++step) {
                const auto n=static_cast<float>(step);
                if (auto error=box("Stair tread",n*tread,(n+1)*tread,0,(n+1)*run.rise)) return error;
            }
            return nullptr;
        }
        // Butt joint: incoming wall owns the corner square. Trim the outgoing
        // wall to its face. Reserve both sides of that square for solid jambs.
        const bool turnIn=index && run.spans[index-1].alongX!=span.alongX;
        const bool turnOut=index+1<run.count && run.spans[index+1].alongX!=span.alongX;
        if (index && !turnIn && (run.spans[index-1].distance<0)!=(span.distance<0))
            return "Cannot double back. Remove the last span first.";
        const float from=turnIn?radius:0.0F;
        const float to=turnOut?length+radius:length;
        const float clearEnd=turnOut?length-radius:length;
        if (clearEnd-from<0.05F) return "Corners are too close for this wall thickness.";
        const Vec3 a=start+axis*from,b=start+axis*to;
        const float dx=span.alongX?0.0F:radius,dz=span.alongX?radius:0.0F;
        footprints[index]={std::min(a.x,b.x)-dx,std::max(a.x,b.x)+dx,
                           std::min(a.z,b.z)-dz,std::max(a.z,b.z)+dz};
        for (std::size_t j=0;j+1<index;++j)
            if (footprints[j].intersects(footprints[index])) return "Wall crosses an earlier span.";
        auto panels=[&](const char* name,float left,float right,float low,float high)->const char* {
            // Equal division keeps the final piece as wide as the first.
            const float pieces=std::ceil((right-left)/run.maxPanel);
            if (!within(pieces,1,static_cast<float>(out.maxBoxes-out.count)))
                return "Over 128 boxes. Increase panel length or start another run.";
            const float step=(right-left)/pieces;
            const int n=static_cast<int>(pieces);
            for (int i=0;i<n;++i) {
                const float end=i+1==n?right:left+step*static_cast<float>(i+1);
                if (auto error=box(name,left+step*static_cast<float>(i),end,low,high)) return error;
            }
            return nullptr;
        };
        const auto& cut=span.opening;
        if (cut.kind==OpeningKind::Solid) return panels("Partition panel",from,to,0,run.height);
        const bool door=cut.kind==OpeningKind::Door;
        if (!door && cut.kind!=OpeningKind::Window) return "Unsupported opening.";
        const float sill=door?0.0F:cut.sill;
        if (!within(cut.width,door?0.9F:0.1F,length) || !within(cut.height,door?1.9F:0.1F,run.height))
            return "Check opening dimensions. Doors need at least 0.90 x 1.90 m.";
        if ((!door && !within(sill,0.05F,run.height)) || sill+cut.height>run.height-0.05F)
            return "Leave at least 0.05 m for the lintel and window sill.";
        const float left=(length-cut.width)*0.5F+cut.offset,right=left+cut.width;
        if (!(left>=from+0.05F && right<=clearEnd-0.05F))
            return "Move or narrow the opening. Leave 0.05 m clear of ends and corners.";
        if (auto error=panels("Partition jamb",from,left,0,run.height)) return error;
        if (!door)
            if (auto error=panels("Window sill",left,right,0,sill)) return error;
        if (auto error=panels("Opening lintel",left,right,sill+cut.height,run.height)) return error;
        return panels("Partition jamb",right,to,0,run.height);
    }
};
}

RunGeometry runGeometry(const PartitionRun& run,std::size_t existing) {
    RunGeometry out;
    if (!within(run.grid,0.01F,10) || !within(run.baseY,-limit,limit))
        out.error="Check workplane and grid.";
    else if (run.count>run.maxSpans || (run.stairs && run.count>1))
        out.error="Finish this run before adding more.";
    else if (run.stairs && (run.steps<1 || run.steps>64 || !within(run.rise,0.05F,0.3F) ||
             !within(run.stairWidth,0.5F,32))) out.error="Check stair width, rise and step count.";
    else if (!run.stairs && (!within(run.height,0.1F,32) || !within(run.thickness,0.05F,2) ||
             !within(run.maxPanel,0.25F,64))) out.error="Check wall height, thickness and panel length.";
    else if (!run.origin) {
        if (run.count) out.error="Missing start point.";
    } else if (!within(run.origin->x,-limit,limit) || !within(run.origin->z,-limit,limit) ||
               !std::isfinite(run.origin->y)) out.error="Start point outside the world.";
    else {
        out.end={run.origin->x,run.baseY,run.origin->z};
        Builder builder{out,existing,run};
        for (std::size_t i=0;i<run.count;++i) {
            if (auto error=builder.segment(i)) {
                out.error=error;
                out.count=0; // No partial geometry, even for an invalid final span.
                break;
            }
        }
    }
    return out;
}
} // namespace novacore::editor
