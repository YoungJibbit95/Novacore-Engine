#pragma once

#include "novacore/math/Types.hpp"

#include <cstddef>
#include <optional>
#include <string>
#include <string_view>
#include <variant>
#include <vector>

namespace novacore::world {

// Keep schema 1 as the default for existing primitive-only documents.
inline constexpr unsigned kWorldSchemaVersion = 1;
inline constexpr unsigned kWorldMeshSchemaVersion = 2;
inline constexpr unsigned kWorldSurfaceSchemaVersion = 3;
inline constexpr unsigned kWorldMeshCollisionSchemaVersion = 4;
inline constexpr float kWorldTextureTilingMin = 0.0625F;
inline constexpr float kWorldTextureTilingMax = 64.0F;
inline constexpr std::size_t kWorldObjectLimit = 100000;
inline constexpr float kWorldCoordinateLimit = 10000.0F;

// First slice: axis-aligned boxes, catalog references and generic markers.
// IDs belong to the authored document, never to an ECS entity or GPU handle.
struct WorldBox final {
    math::Vec3 halfExtents{0.5F, 0.5F, 0.5F};
    bool blocksMovement = true;
};
struct WorldAssetReference final { std::string assetId; };
struct WorldMarker final { std::string type; };
// Schema 2 adds static render-only instances. Rotation is in degrees,
// X=pitch, Y=yaw, Z=roll, using the renderer's existing model convention.
// Project catalogs can opt scenery into a simple bounding-box collider.
// Schema 4 adds a per-instance override for the catalog default.
struct WorldMeshInstance final {
    std::string assetId;
    math::Vec3 rotationDegrees{};
    math::Vec3 scale{1,1,1};
    std::optional<bool> blocksMovement{}; // unset inherits the asset's collision-box tag
};
using WorldObjectData = std::variant<WorldBox, WorldAssetReference, WorldMarker, WorldMeshInstance>;

struct WorldObject final {
    std::string id;
    std::string name;
    math::Vec3 position{};
    WorldObjectData data{WorldBox{}};
    // Schema 3 boxes and meshes can select a project texture for their base color.
    std::string textureAssetId{};
    float textureTiling = 1.0F;
};
struct WorldDocument final {
    unsigned schemaVersion = kWorldSchemaVersion;
    std::string id;
    std::vector<WorldObject> objects;
};

// Pure structural validation. Asset resolution and marker semantics belong to
// the project adapter; this does not certify a document as playable.
[[nodiscard]] std::optional<std::string> validateWorldDocument(const WorldDocument& document);
[[nodiscard]] const WorldObject* findWorldObject(const WorldDocument& document, std::string_view id);

struct WorldBoxHit final {
    std::string objectId;
    double distance = 0.0; // metres, independent of input direction length
};
// For structurally validated documents. Only boxes participate. Nearest hit
// wins; equal distances use lexicographic persistent ID order.
[[nodiscard]] std::optional<WorldBoxHit> pickWorldBox(const WorldDocument& document,
    math::Vec3 origin, math::Vec3 direction, double maxDistance);

} // namespace novacore::world
