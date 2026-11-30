#include "viewport/MeshPicking.hpp"
#include "novacore/assets/GltfDocument.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <numbers>

namespace novacore::editor {
namespace {
struct DVec {
    double x{},y{},z{};
};
DVec asDouble(math::Vec3 p) { return {p.x,p.y,p.z}; }
DVec operator-(DVec a,DVec b) { return {a.x-b.x,a.y-b.y,a.z-b.z}; }
DVec operator*(DVec a,double s) { return {a.x*s,a.y*s,a.z*s}; }
double dot(DVec a,DVec b) { return a.x*b.x+a.y*b.y+a.z*b.z; }
DVec cross(DVec a,DVec b) {
    return {a.y*b.z-a.z*b.y,a.z*b.x-a.x*b.z,a.x*b.y-a.y*b.x};
}
bool finite(DVec p) { return std::isfinite(p.x)&&std::isfinite(p.y)&&std::isfinite(p.z); }
std::array<double,3> components(DVec p) { return {p.x,p.y,p.z}; }

// Renderer model transform is T * Ry * Rx * Rz * S. Undo in reverse
// application order, retaining the world-normalized ray parameter.
class LocalTransform final {
public:
    explicit LocalTransform(const world::WorldMeshInstance& mesh)
        : scale_(asDouble(mesh.scale)) {
        constexpr double rad=std::numbers::pi_v<double>/180.0;
        const auto r=asDouble(mesh.rotationDegrees)*rad;
        sx_=std::sin(r.x); cx_=std::cos(r.x);
        sy_=std::sin(r.y); cy_=std::cos(r.y);
        sz_=std::sin(r.z); cz_=std::cos(r.z);
    }
    DVec inverse(DVec p) const {
        p={cy_*p.x-sy_*p.z,p.y,sy_*p.x+cy_*p.z};
        p={p.x,cx_*p.y+sx_*p.z,-sx_*p.y+cx_*p.z};
        p={cz_*p.x+sz_*p.y,-sz_*p.x+cz_*p.y,p.z};
        return {p.x/scale_.x,p.y/scale_.y,p.z/scale_.z};
    }
    DVec normal(DVec p) const {
        // Inverse transpose: R_y * R_x * R_z * inverse(S).
        p={p.x/scale_.x,p.y/scale_.y,p.z/scale_.z};
        p={cz_*p.x-sz_*p.y,sz_*p.x+cz_*p.y,p.z};
        p={p.x,cx_*p.y-sx_*p.z,sx_*p.y+cx_*p.z};
        p={cy_*p.x+sy_*p.z,p.y,-sy_*p.x+cy_*p.z};
        return p;
    }
private:
    DVec scale_;
    double sx_,cx_,sy_,cy_,sz_,cz_;
};

bool intersectsBounds(DVec origin,DVec direction,const assets::StaticMeshBounds& bounds,double maxDistance) {
    const auto o=components(origin),d=components(direction);
    const auto c=components(asDouble(bounds.center)),h=components(asDouble(bounds.halfExtents));
    double enter=0.0,leave=maxDistance;
    for (std::size_t i=0;i<3;++i) {
        // Conservative broad phase, including exactly planar imported meshes.
        const auto pad=1.e-6*std::max(1.0,std::abs(c[i])+h[i]);
        const auto low=c[i]-h[i]-pad,high=c[i]+h[i]+pad;
        if (d[i]==0.0) {
            if (o[i]<low||o[i]>high) return false;
            continue;
        }
        auto a=(low-o[i])/d[i],b=(high-o[i])/d[i];
        if (a>b) std::swap(a,b);
        enter=std::max(enter,a); leave=std::min(leave,b);
        if (enter>leave) return false;
    }
    return true;
}

std::optional<double> triangleDistance(DVec origin,DVec direction,DVec a,DVec b,DVec c,double limit) {
    const auto edge1=b-a,edge2=c-a,p=cross(direction,edge2);
    const double det=dot(edge1,p);
    // Relative degeneracy test works for very small or scaled triangles.
    if (std::abs(det)<=1.e-12*std::sqrt(dot(edge1,edge1)*dot(p,p))) return {};
    const auto delta=origin-a;
    const double u=dot(delta,p)/det;
    constexpr double edgeTolerance=1.e-9;
    if (u<-edgeTolerance||u>1.0+edgeTolerance) return {};
    const auto q=cross(delta,edge1);
    const double v=dot(direction,q)/det;
    if (v<-edgeTolerance||u+v>1.0+edgeTolerance) return {};
    const double t=dot(edge2,q)/det;
    if (!std::isfinite(t)||t<0.0||t>limit) return {};
    return t;
}
} // namespace

std::optional<MeshRayHit> meshRayHit(const world::WorldObject& object,
    const assets::GltfMeshData& geometry,const assets::StaticMeshBounds& bounds,
    math::Vec3 origin,math::Vec3 direction,double maxDistance) {
    const auto* mesh=std::get_if<world::WorldMeshInstance>(&object.data);
    const auto d=asDouble(direction),o=asDouble(origin),position=asDouble(object.position);
    if (!mesh||!finite(d)||!finite(o)||!finite(position)||!std::isfinite(maxDistance)||maxDistance<0)
        return {};
    const auto scale=asDouble(mesh->scale);
    if (!finite(scale)||scale.x<=0||scale.y<=0||scale.z<=0||!finite(asDouble(mesh->rotationDegrees)))
        return {};
    const double length=std::hypot(d.x,d.y,d.z);
    if (length==0.0) return {};
    const LocalTransform transform(*mesh);
    const auto localOrigin=transform.inverse(o-position);
    const auto localDirection=transform.inverse(d*(1.0/length));
    if (!finite(localOrigin)||!finite(localDirection)||
        !intersectsBounds(localOrigin,localDirection,bounds,maxDistance)) return {};
    std::optional<double> best;
    DVec bestNormal{};
    for (const auto& primitive:geometry.primitives) {
        const auto& indices=primitive.indices;
        const auto& positions=primitive.positions;
        for (std::size_t i=0;i+2<indices.size();i+=3) {
            const auto a=indices[i],b=indices[i+1],c=indices[i+2];
            if (a>=positions.size()||b>=positions.size()||c>=positions.size()) continue;
            const auto pa=asDouble(positions[a]),pb=asDouble(positions[b]),pc=asDouble(positions[c]);
            const auto t=triangleDistance(localOrigin,localDirection,pa,pb,pc,best?*best:maxDistance);
            // Stable first triangle on equal distances (shared edges).
            if (t&&(!best||*t<*best)) {
                best=t;
                bestNormal=cross(pb-pa,pc-pa);
            }
        }
    }
    if (!best) return {};
    auto n=transform.normal(bestNormal);
    const double normalLength=std::hypot(n.x,n.y,n.z);
    if (!finite(n)||!std::isfinite(normalLength)||normalLength==0) return {};
    n=n*(1.0/normalLength);
    if (dot(n,d)>0) n=n*(-1.0);
    return MeshRayHit{*best,{static_cast<float>(n.x),static_cast<float>(n.y),static_cast<float>(n.z)}};
}
std::optional<double> meshRayDistance(const world::WorldObject& object,
    const assets::GltfMeshData& geometry,const assets::StaticMeshBounds& bounds,
    math::Vec3 origin,math::Vec3 direction,double maxDistance) {
    if (const auto hit=meshRayHit(object,geometry,bounds,origin,direction,maxDistance))
        return hit->distance;
    return {};
}
} // namespace novacore::editor
