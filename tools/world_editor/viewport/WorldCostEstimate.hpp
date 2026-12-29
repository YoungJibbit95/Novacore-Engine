#pragma once
#include "viewport/WorldCost.hpp"
#include "assets/WorldMeshResources.hpp"
#include "novacore/assets/GltfDocument.hpp"
#include <algorithm>
#include <array>
#include <cmath>
#include <optional>
#include <span>
#include <string_view>
#include <unordered_map>

namespace novacore::editor::cost {
namespace detail {
using math::Vec3;
using Counts=std::array<std::uint64_t,3>;

// Imported streams have already passed glTF validation. A primitive without
// a requested detail level keeps the closest available finer index stream.
inline Counts counts(const assets::GltfMeshData& mesh) {
    Counts result{};
    for (const auto& p:mesh.primitives) {
        auto n=p.indices.size();
        result[0]+=n/3;
        for (std::size_t level=1;level<result.size();++level) {
            if (p.indexLods) {
                const auto reduced=(*p.indexLods)[level-1].size();
                if (reduced&&reduced<n&&reduced%3==0) n=reduced;
            }
            result[level]+=n/3;
        }
    }
    return result;
}

struct Geometry {
    assets::StaticMeshBounds bounds;
    Counts triangles;
};

struct Projection {
    const View& view;
    render::CameraFrame basis=render::cameraFrame(view.camera);
    render::CameraProjection clip=render::cameraProjection(view.camera,view.width,view.height);
    float left=std::max(0.F,view.region.x),top=std::max(0.F,view.region.y);
    float right=std::min(static_cast<float>(view.width),view.region.x+view.region.w);
    float bottom=std::min(static_cast<float>(view.height),view.region.y+view.region.h);

    // Homogeneous x/y and depth, using the full framebuffer projection.
    // The World dock is a crop, not a second projection.
    Vec3 project(Vec3 p) const {
        const auto dot=[&](Vec3 axis) {return p.x*axis.x+p.y*axis.y+p.z*axis.z;};
        return {dot(basis.right)/clip.horizontalRayScale,-dot(basis.up)/clip.verticalRayScale,dot(basis.forward)};
    }

    static constexpr float nearDetail=5.F,fullPixels=105.F,mediumPixels=52.F;
    struct Hit {
        Rect pixels;
        std::size_t lod;
        float nearestDepth,span; // span uses the full framebuffer beyond nearDetail
    };
    std::optional<Hit> visible(const world::WorldObject& object,const world::WorldMeshInstance& mesh,
                               const assets::StaticMeshBounds& bounds) const {
        const auto axes=gizmoBasis(object,true);
        const auto s=mesh.scale,c=bounds.center,h=bounds.halfExtents;
        const auto center=project(object.position-view.camera.position+
            axes[0]*(c.x*s.x)+axes[1]*(c.y*s.y)+axes[2]*(c.z*s.z));
        const std::array<Vec3,3> d{project(axes[0]*(h.x*s.x)),project(axes[1]*(h.y*s.y)),project(axes[2]*(h.z*s.z))};
        const auto depth=std::abs(d[0].z)+std::abs(d[1].z)+std::abs(d[2].z);
        const auto nearest=center.z-depth;
        if (center.z+depth<clip.nearPlane||nearest>clip.farPlane) return {};

        float x0=right,x1=left,y0=bottom,y1=top;
        const auto include=[&](Vec3 point) {
            const float x=(1.F+point.x/point.z)*(.5F*view.width);
            const float y=(1.F+point.y/point.z)*(.5F*view.height);
            x0=std::min(x0,x); x1=std::max(x1,x);
            y0=std::min(y0,y); y1=std::max(y1,y);
        };
        std::array<Vec3,8> corners;
        for (unsigned i=0;i<8;++i) {
            const auto corner=center+d[0]*(i&1?1.F:-1.F)+d[1]*(i&2?1.F:-1.F)+d[2]*(i&4?1.F:-1.F);
            corners[i]=corner;
            if (corner.z>=clip.nearPlane&&corner.z<=clip.farPlane) include(corner);
        }
        // A near-plane crossing (even the camera inside a building) can
        // leave all eight vertices outside. Add the clipped edge endpoints.
        if (nearest<clip.nearPlane||center.z+depth>clip.farPlane) {
            for (unsigned i=0;i<8;++i) for (unsigned bit:{1U,2U,4U}) if (!(i&bit)) {
                const auto a=corners[i],b=corners[i|bit];
                for (const float z:{clip.nearPlane,clip.farPlane}) {
                    if (!(std::min(a.z,b.z)<z&&std::max(a.z,b.z)>z)) continue;
                    auto p=a+(b-a)*((z-a.z)/(b.z-a.z));
                    p.z=z;
                    include(p);
                }
            }
        }
        x0=std::max(x0,left); x1=std::min(x1,right);
        y0=std::max(y0,top); y1=std::min(y1,bottom);
        if (!(x1>x0&&y1>y0)) return {};

        // Studio uses a conservative span of the uncropped transformed bound.
        // Renderer projection, LOD history and occlusion can give a different
        // result. Generated ribbons and secondary passes are not included.
        std::size_t lod=0;
        float span=0;
        if (nearest>nearDetail) {
            float x=0,y=0;
            for (const auto axis:d) {
                x+=std::abs(axis.x*center.z-axis.z*center.x);
                y+=std::abs(axis.y*center.z-axis.z*center.y);
            }
            span=std::max(x*view.width,y*view.height)/(center.z*nearest);
            if (span>0&&span<fullPixels) lod=span<mediumPixels?2:1;
        }
        return Hit{{x0,y0,x1-x0,y1-y0},lod,nearest,span};
    }
};

template<class Lookup>
inline Report collect(const world::WorldDocument& world,const View& view,
                      std::span<const ObjectDelta> changes,Lookup lookup) {
    Report report;
    const Projection camera{view};
    if (!(camera.right>camera.left&&camera.bottom>camera.top)) return report;
    // The two reports share the same camera. Do not query the renderer for
    // "currently displayed" geometry while the A/B toggle is active.
    std::vector<const world::WorldObject*> proposed;
    if (!changes.empty()) {
        proposed.resize(world.objects.size());
        for (const auto& edit:changes) {
            if (edit.index<proposed.size()&&edit.after&&edit.after->id==world.objects[edit.index].id)
                proposed[edit.index]=&*edit.after;
        }
    }
    std::unordered_map<std::string_view,std::optional<Geometry>> assets;
    for (std::size_t i=0;i<world.objects.size();++i) {
        const auto& object=!proposed.empty()&&proposed[i]?*proposed[i]:world.objects[i];
        const auto* mesh=std::get_if<world::WorldMeshInstance>(&object.data);
        if (!mesh) continue;
        const auto [it,inserted]=assets.try_emplace(mesh->assetId);
        if (inserted) it->second=lookup(mesh->assetId);
        const auto& geometry=it->second;
        // An unavailable asset has no reliable extent. Count missing
        // instances across the document rather than guessing visibility.
        if (!geometry||!geometry->triangles.front()) { ++report.missing; continue; }
        const auto hit=camera.visible(object,*mesh,geometry->bounds);
        if (!hit) continue;
        const auto count=geometry->triangles[hit->lod];
        report.triangles+=count;
        report.items.push_back({i,object.id,mesh->assetId,count,hit->pixels});
    }
    std::ranges::sort(report.items,[](const Item& a,const Item& b) {
        return a.triangles!=b.triangles?a.triangles>b.triangles:a.row<b.row;
    });
    return report;
}
} // namespace detail

[[nodiscard]] inline std::uint64_t triangles(const assets::GltfMeshData& mesh) {
    return detail::counts(mesh).front();
}

// Keep selection and the ranked cost report on the same display-space
// projection. A missing source is different from a bound outside the dock.
struct Selection {
    bool known=false; // visibility only; imported counts do not depend on a view
    std::optional<detail::Projection::Hit> visible;
    detail::Counts triangles{};

    // counts() accepts only strictly smaller index streams. Equal totals
    // therefore mean every primitive reused the preceding level.
    [[nodiscard]] std::optional<std::size_t> geometryLevel() const {
        if (!visible||!triangles.front()||visible->lod>=triangles.size()) return {};
        auto level=visible->lod;
        while (level&&triangles[level]==triangles[level-1]) --level;
        return level;
    }
};

[[nodiscard]] inline Selection inspect(const world::WorldObject& object,const AssetBrowser& browser,
                                       const WorldMeshResources& resources,const View& view) {
    Selection result;
    const auto* mesh=std::get_if<world::WorldMeshInstance>(&object.data);
    if (mesh) {
        const auto* data=resources.sourceMesh(browser,mesh->assetId);
        if (!data) return {};
        result.triangles=detail::counts(*data);
        if (!result.triangles.front()) return {};
    }
    if (!view.width||!view.height) return result;
    const detail::Projection projection{view};
    if (!(projection.right>projection.left&&projection.bottom>projection.top)) return result;
    if (const auto* box=std::get_if<world::WorldBox>(&object.data)) {
        assets::StaticMeshBounds bounds{};
        bounds.halfExtents=box->halfExtents;
        return {true,projection.visible(object,world::WorldMeshInstance{},bounds),{}};
    }
    if (!mesh) return {};
    const auto* bounds=resources.sourceBounds(browser,mesh->assetId);
    if (!bounds) return result;
    return {true,projection.visible(object,*mesh,*bounds),result.triangles};
}

[[nodiscard]] inline Report estimate(const world::WorldDocument& doc,const AssetBrowser& browser,
                                     const WorldMeshResources& resources,const View& view,
                                     const MeshReplacement* replacement=nullptr) {
    std::span<const ObjectDelta> changes;
    if (replacement) changes=replacement->changes();
    return detail::collect(doc,view,changes,[&](const std::string& id)->std::optional<detail::Geometry> {
        const auto* mesh=resources.sourceMesh(browser,id);
        const auto* bounds=resources.sourceBounds(browser,id);
        if (!mesh||!bounds) return {};
        return detail::Geometry{*bounds,detail::counts(*mesh)};
    });
}
} // namespace novacore::editor::cost
