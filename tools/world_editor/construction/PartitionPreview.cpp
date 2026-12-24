#include "construction/PartitionRun.hpp"
#include "document/EditorSession.hpp"
#include "novacore/render/Renderer.hpp"
#include "viewport/MeshPlacement.hpp"
#include <cmath>

namespace novacore::editor {
using math::Vec3;
std::optional<Vec3> runGridPoint(const PartitionRun& run,const render::RenderCamera3D& camera,
                                 unsigned width,unsigned height,float x,float y) {
    // meshPlacementOnGrid intersects Y=0, then adds a pivot offset. Translate
    // the camera first so the ray also hits X/Z at the actual workplane.
    auto local=camera;
    local.position.y-=run.baseY;
    return meshPlacementOnGrid(local,width,height,x,y,run.baseY,run.grid);
}

void drawRunPreview(const EditorSession& editor,render::RenderFrameInfo& frame) {
    if (!editor.wall.active || !editor.wall.run) return;
    const auto& run=*editor.wall.run;
    const auto existing=editor.doc.objects.size();
    const auto cursor=editor.wall.hover;
    const auto fixed=runGeometry(run,existing);
    const bool aiming=cursor && run.drawing() && !fixed.error;
    const auto preview=aiming?hoverGeometry(run,*cursor,existing):fixed;
    const auto& shown=preview.error?fixed:preview;
    using Color=std::array<float,4>;
    constexpr Color solid{0.25F,0.93F,0.62F,1},visual{0.38F,0.78F,1,1};
    constexpr Color focus{1,0.76F,0.24F,1},bad{1,0.29F,0.24F,1},grid{0.35F,0.47F,0.62F,1};
    auto mark=[&](Vec3 p,Color color) {
        p.y+=0.02F;
        frame.worldLines.push_back({p-Vec3{0.18F,0,0},p+Vec3{0.18F,0,0},color});
        frame.worldLines.push_back({p-Vec3{0,0,0.18F},p+Vec3{0,0,0.18F},color});
    };
    if (run.origin && !fixed.error) mark({run.origin->x,run.baseY,run.origin->z},focus);
    if (aiming) {
        if (preview.error) {
            if (std::isfinite(cursor->lengthSquared())) mark(*cursor,bad);
        } else {
            auto p=preview.end;
            p.y+=0.014F;
            const float size=run.grid*4;
            for (int i=-4;i<=4;++i) {
                const float d=static_cast<float>(i)*run.grid;
                frame.worldLines.push_back({p+Vec3{-size,0,d},p+Vec3{size,0,d},grid});
                frame.worldLines.push_back({p+Vec3{d,0,-size},p+Vec3{d,0,size},grid});
            }
            mark(preview.end,focus);
        }
    }
    for (std::size_t i=0;i<shown.count;++i) {
        const auto& box=shown.boxes[i];
        const bool highlight=box.span==run.count || static_cast<int>(box.span)==run.editing;
        const auto color=highlight?focus:(run.blocking?solid:visual);
        const auto h=box.half;
        std::array<Vec3,8> corners;
        for (unsigned j=0;j<8;++j)
            corners[j]=box.center+Vec3{j&1?h.x:-h.x,j&2?h.y:-h.y,j&4?h.z:-h.z};
        for (unsigned j=0;j<8;++j)
            for (unsigned bit=1;bit<=4;bit*=2)
                if (!(j&bit)) frame.worldLines.push_back({corners[j],corners[j|bit],color});
    }
}
} // namespace novacore::editor
