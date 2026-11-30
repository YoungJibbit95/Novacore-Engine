#include "viewport/MeshPlacement.hpp"
#include "document/EditorSession.hpp"
#include <cmath>

namespace novacore::editor {
std::optional<math::Vec3> meshPlacementOnGrid(
    const render::RenderCamera3D& camera,unsigned width,unsigned height,
    float x,float y,float originHeight) {
    if (!width||!height||!std::isfinite(x)||!std::isfinite(y)||!std::isfinite(originHeight)) return {};
    const auto basis=render::skyRayBasis(camera,width,height);
    const auto ray=basis.forward+basis.right*(2*x/static_cast<float>(width)-1)+
        basis.down*(2*y/static_cast<float>(height)-1);
    if (std::abs(ray.y)<0.00001F) return {};
    const float t=-camera.position.y/ray.y;
    const auto projection=render::cameraProjection(camera,width,height);
    if (!std::isfinite(t)||t<projection.nearPlane||t>projection.farPlane) return {};
    auto point=camera.position+ray*t;
    point.x=std::round(point.x/snap)*snap;
    point.z=std::round(point.z/snap)*snap;
    point.y=originHeight;
    if (!std::isfinite(point.x)||!std::isfinite(point.z)||
        std::abs(point.x)>world::kWorldCoordinateLimit||std::abs(point.y)>world::kWorldCoordinateLimit||
        std::abs(point.z)>world::kWorldCoordinateLimit) return {};
    return point;
}
} // namespace novacore::editor
