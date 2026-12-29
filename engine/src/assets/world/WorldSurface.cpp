#include "novacore/assets/WorldSurface.hpp"

#include "../import/image/ImageDecoder.hpp"
#include "../catalog/ProjectAssetPath.hpp"
#include "novacore/world/WorldDocument.hpp"

#include <algorithm>
#include <array>
#include <bit>
#include <cmath>
#include <fstream>
#include <limits>

namespace novacore::assets {
namespace {

constexpr std::size_t maxSurfaceBytes = 16U * 1024U * 1024U;

bool validTiling(float value) {
    return std::isfinite(value) && value >= world::kWorldTextureTilingMin && value <= world::kWorldTextureTilingMax;
}

bool validImage(const GltfImageData& image) {
    return (image.mimeType == "image/png" || image.mimeType == "image/jpeg") &&
        image.encodedBytes && !image.encodedBytes->empty() && image.encodedBytes->size() <= maxSurfaceBytes;
}

int repeatTexture(GltfMeshData& mesh, const GltfImageData& texture) {
    const auto image = std::ranges::find(mesh.images, texture.encodedBytes, &GltfImageData::encodedBytes);
    const auto imageIndex = static_cast<int>(image - mesh.images.begin());
    if (image == mesh.images.end()) mesh.images.push_back(texture);
    const auto repeated = std::ranges::find_if(mesh.textures, [imageIndex](const GltfTextureData& entry) {
        return entry.imageIndex == imageIndex && entry.samplerIndex == -1;
    });
    const auto textureIndex = static_cast<int>(repeated - mesh.textures.begin());
    if (repeated == mesh.textures.end()) mesh.textures.push_back({imageIndex, -1});
    return textureIndex;
}

math::Vec2 projectUv(math::Vec3 p, math::Vec3 normal) {
    const auto x = std::abs(normal.x), y = std::abs(normal.y), z = std::abs(normal.z);
    if (x > y && x >= z) return {normal.x > 0 ? -p.z : p.z, -p.y};
    if (z > y) return {normal.z > 0 ? p.x : -p.x, -p.y};
    return {p.x, normal.y < 0 ? -p.z : p.z};
}

// With no authored normals, use the plane with the two largest extents.
math::Vec3 projectionNormal(const std::vector<math::Vec3>& positions) {
    auto lo = positions.front(), hi = lo;
    for (const auto p : positions) {
        lo = {std::min(lo.x,p.x), std::min(lo.y,p.y), std::min(lo.z,p.z)};
        hi = {std::max(hi.x,p.x), std::max(hi.y,p.y), std::max(hi.z,p.z)};
    }
    const auto extent = hi - lo;
    if (extent.x < extent.y && extent.x <= extent.z) return {1,0,0};
    if (extent.z < extent.y) return {0,0,1};
    return {0,1,0};
}

// A bounded stratified estimate in linear light. Reuse the already decoded
// base image. Normal and ORM layers must never contribute to the bounce.
math::Vec3 surfaceReflectance(const detail::DecodedImage& image) {
    static const auto linear = [] {
        std::array<float, 256> table{};
        for (unsigned i = 0; i < table.size(); ++i) {
            const float v = static_cast<float>(i) / 255.F;
            table[i] = v <= .04045F ? v / 12.92F : std::pow((v + .055F) / 1.055F, 2.4F);
        }
        return table;
    }();
    const unsigned nx = std::min(32U, image.width), ny = std::min(32U, image.height);
    math::Vec3 sum{};
    float weight = 0.F;
    for (unsigned j = 0; j < ny; ++j) {
        const unsigned y = ((2 * j + 1) * image.height) / (2 * ny);
        for (unsigned i = 0; i < nx; ++i) {
            const unsigned x = ((2 * i + 1) * image.width) / (2 * nx);
            const auto* p = image.pixels.data() + 4ULL * (x + y * image.width);
            const float a = static_cast<float>(p[3]) / 255.F;
            sum = sum + math::Vec3{linear[p[0]],linear[p[1]],linear[p[2]]} * a;
            weight += a;
        }
    }
    return weight > 0.F ? sum * (1.F / weight) : math::Vec3{};
}

std::optional<std::string> readSurface(
    const AssetRecord& record, const std::filesystem::path& projectRoot, GltfImageData& out, math::Vec3* reflectance) {
    if (record.kind != AssetKind::Texture) return "Select a catalog texture";
    const auto& file = record.cookedPath;
    auto extension = file.extension().string();
    for (char& ch : extension) if (ch >= 'A' && ch <= 'Z') ch = static_cast<char>(ch - 'A' + 'a');
    const bool jpeg = extension == ".jpg" || extension == ".jpeg";
    if (file.empty() || file.has_root_path() || (!jpeg && extension != ".png") ||
        std::find(file.begin(), file.end(), "..") != file.end()) return "Texture requires a project PNG or JPEG";

    std::error_code ec;
    const auto root = std::filesystem::canonical(projectRoot, ec);
    if (ec || !std::filesystem::is_directory(root, ec) || ec) return "Invalid project asset root";
    std::string error;
    const auto path = detail::regularUnderRoot(root, root / file, maxSurfaceBytes, error);
    if (!path) return error;
    std::ifstream input(*path, std::ios::binary | std::ios::ate);
    const auto size = input.tellg();
    if (size <= 0 || size > static_cast<std::streamoff>(maxSurfaceBytes)) return "Surface image is unreadable or exceeds 16 MiB";
    auto bytes = std::make_shared<std::vector<std::uint8_t>>(static_cast<std::size_t>(size));
    input.seekg(0);
    if (!input.read(reinterpret_cast<char*>(bytes->data()), static_cast<std::streamsize>(bytes->size())))
        return "Cannot read surface image";
    const char* mime = jpeg ? "image/jpeg" : "image/png";
    const auto decoded = detail::decodeGltfImage(*bytes, mime);
    if (!decoded.ok()) return decoded.error;
    if (reflectance) *reflectance = surfaceReflectance(decoded);
    out = {record.id, mime, file.generic_string(), -1, std::move(bytes)};
    return {};
}

} // namespace

std::optional<std::string> loadWorldSurfaceTexture(
    const AssetRecord& record, const std::filesystem::path& projectRoot, GltfImageData& out) {
    return readSurface(record, projectRoot, out, nullptr);
}

std::size_t WorldSurfaceMaterial::encodedSize() const {
    const auto size = [](const GltfImageData& image) {
        return image.encodedBytes ? image.encodedBytes->size() : std::size_t{};
    };
    return size(baseColor) + (layers ? size(layers->normal) + size(layers->orm) : 0);
}

std::optional<std::string> loadWorldSurfaceMaterial(
    const AssetRecord& record, const std::filesystem::path& projectRoot, WorldSurfaceMaterial& out) {
    WorldSurfaceMaterial surface;
    if (auto error = readSurface(record, projectRoot, surface.baseColor, &surface.diffuseReflectance)) return error;
    if (std::ranges::find(record.tags, "surface-pbr") != record.tags.end()) {
        auto& layers = surface.layers.emplace();
        const auto loadLayer = [&](const char* suffix, GltfImageData& image) -> std::optional<std::string> {
            AssetRecord layer;
            layer.id = record.id + suffix;
            layer.kind = AssetKind::Texture;
            layer.cookedPath = record.cookedPath;
            layer.cookedPath.replace_extension(suffix);
            if (auto error = loadWorldSurfaceTexture(layer, projectRoot, image)) return layer.id + ": " + *error;
            return {};
        };
        if (auto error = loadLayer(".normal.png", layers.normal)) return error;
        if (auto error = loadLayer(".orm.png", layers.orm)) return error;
    }
    out = std::move(surface);
    return {};
}

std::optional<std::string> makeTexturedWorldBox(
    const WorldSurfaceMaterial& surface, float tiling, GltfMeshData& out) {
    auto box = makeWorldUnitBox();
    if (auto error = applyWorldSurfaceTexture(box, surface.baseColor, tiling)) return error;
    if (surface.layers) {
        const auto& layers = *surface.layers;
        if (!validImage(layers.normal) || !validImage(layers.orm)) return "Invalid world surface layers";
        // All channels repeat in lockstep. Bake the repeat once into this private
        // unit box, never into imported UVs or the shared image cache.
        auto& material = box.materials.front();
        for (auto& uv : box.primitives.front().texcoords) {
            uv.x *= tiling;
            uv.y *= tiling;
        }
        material.baseColorTiling = 1.0F;
        material.normalTextureIndex = repeatTexture(box, layers.normal);
        material.metallicRoughnessTextureIndex = repeatTexture(box, layers.orm);
        material.occlusionTextureIndex = material.metallicRoughnessTextureIndex;
        material.metallicFactor = 1.0F;
        box.sceneInfo.imageCount = box.images.size();
    }
    out = std::move(box);
    return {};
}

std::optional<std::string> applyWorldSurfaceTexture(GltfMeshData& mesh, const GltfImageData& texture, float tiling) {
    if (!validTiling(tiling)) return "Invalid surface texture tiling";
    if (!validImage(texture)) return "Missing or invalid surface image";
    if (mesh.primitives.empty()) return "Cannot texture an empty mesh";
    constexpr auto maxIndex = static_cast<std::size_t>(std::numeric_limits<int>::max());
    if (mesh.images.size() >= maxIndex || mesh.textures.size() >= maxIndex || mesh.materials.size() >= maxIndex)
        return "Mesh material resource limit exceeded";
    bool needsMaterial = false;
    for (const auto& primitive : mesh.primitives) {
        if (primitive.materialIndex < -1 ||
            (primitive.materialIndex >= 0 && static_cast<std::size_t>(primitive.materialIndex) >= mesh.materials.size()))
            return "Invalid surface material reference";
        needsMaterial |= primitive.materialIndex == -1;
        if (primitive.materialIndex >= 0) {
            const auto& material = mesh.materials[static_cast<std::size_t>(primitive.materialIndex)];
            if (material.alphaMode != "OPAQUE")
                return "Surface override requires an opaque material: " + material.name;
            // The Vulkan material path treats an unsupported MR/normal/emissive slot
            // as a factor-only fallback for the whole material. Keep authored maps intact.
            const std::array indices{material.metallicRoughnessTextureIndex, material.normalTextureIndex,
                                     material.emissiveTextureIndex};
            const std::array uvSets{material.metallicRoughnessTexCoord, material.normalTexCoord,
                                    material.emissiveTexCoord};
            for (std::size_t slot = 0; slot < indices.size(); ++slot) {
                if (indices[slot] < 0) continue;
                if (material.textureTransforms[slot + 1].enabled || uvSets[slot] > 1 ||
                    (uvSets[slot] == 1 ? primitive.texcoords1.empty() : primitive.texcoords.empty()))
                    return "Surface override cannot preserve the material's texture coordinates: " + material.name;
            }
            if (material.normalTextureIndex >= 0 && primitive.normals.empty())
                return "Surface override cannot preserve the normal map without vertex normals: " + material.name;
        }
        const auto count = primitive.positions.size();
        if (!count || (!primitive.texcoords.empty() && primitive.texcoords.size() != count) ||
            (!primitive.texcoords1.empty() && primitive.texcoords1.size() != count) ||
            (!primitive.normals.empty() && primitive.normals.size() != count)) return "Invalid surface vertex attributes";
        const auto usableUv = [](math::Vec2 uv) {
            return std::isfinite(uv.x) && std::isfinite(uv.y) &&
                   std::abs(uv.x) <= 65536 && std::abs(uv.y) <= 65536;
        };
        if (!std::ranges::all_of(primitive.texcoords, usableUv) || !std::ranges::all_of(primitive.texcoords1, usableUv))
            return "Surface UV exceeds supported coordinates";
        if (primitive.texcoords.empty()) {
            for (const auto p : primitive.positions)
                if (!std::isfinite(p.x) || !std::isfinite(p.y) || !std::isfinite(p.z) ||
                    std::max({std::abs(p.x), std::abs(p.y), std::abs(p.z)}) > world::kWorldCoordinateLimit)
                    return "Invalid vertex position for surface UV projection";
        }
    }

    const auto textureIndex = repeatTexture(mesh, texture);
    const int defaultMaterial = static_cast<int>(mesh.materials.size());
    if (needsMaterial) {
        auto& material = mesh.materials.emplace_back();
        material.materialIndex = static_cast<std::size_t>(defaultMaterial);
        material.metallicFactor = 0.0F;
    }
    for (auto& material : mesh.materials) {
        material.baseColorTextureIndex = textureIndex;
        material.baseColorFactor = {1,1,1,1};
        material.textureTransforms[0] = {};
        material.baseColorTiling = tiling;
        if (material.baseColorTexCoord > 1) material.baseColorTexCoord = 0;
    }
    for (auto& primitive : mesh.primitives) {
        if (primitive.materialIndex == -1) primitive.materialIndex = defaultMaterial;
        auto& material = mesh.materials[static_cast<std::size_t>(primitive.materialIndex)];
        if (primitive.texcoords1.empty()) material.baseColorTexCoord = 0;
        if (primitive.texcoords.empty()) {
            const auto fallback = projectionNormal(primitive.positions);
            primitive.texcoords.reserve(primitive.positions.size());
            for (std::size_t i = 0; i < primitive.positions.size(); ++i)
                primitive.texcoords.push_back(projectUv(primitive.positions[i], primitive.normals.empty() ? fallback : primitive.normals[i]));
        }
    }
    mesh.sceneInfo.imageCount = mesh.images.size();
    mesh.sceneInfo.materialCount = mesh.materials.size();
    return {};
}

GltfMeshData makeWorldUnitBox() {
    GltfMeshData mesh;
    auto& primitive = mesh.primitives.emplace_back();
    auto face = [&](math::Vec3 p, math::Vec3 right, math::Vec3 up, math::Vec3 normal) {
        const auto first = static_cast<std::uint32_t>(primitive.positions.size());
        primitive.positions.insert(primitive.positions.end(), {p, p + right, p + right + up, p + up});
        primitive.normals.insert(primitive.normals.end(), 4, normal);
        primitive.texcoords.insert(primitive.texcoords.end(), {{0,1},{1,1},{1,0},{0,0}});
        primitive.indices.insert(primitive.indices.end(), {first,first+1,first+2,first,first+2,first+3});
    };
    face({.5F,-.5F,.5F}, {0,0,-1}, {0,1,0}, {1,0,0});
    face({-.5F,-.5F,-.5F}, {0,0,1}, {0,1,0}, {-1,0,0});
    face({-.5F,.5F,.5F}, {1,0,0}, {0,0,-1}, {0,1,0});
    face({-.5F,-.5F,-.5F}, {1,0,0}, {0,0,1}, {0,-1,0});
    face({-.5F,-.5F,.5F}, {1,0,0}, {0,1,0}, {0,0,1});
    face({.5F,-.5F,-.5F}, {-1,0,0}, {0,1,0}, {0,0,-1});
    mesh.sceneInfo.meshCount = 1;
    return mesh;
}

std::string worldSurfaceResourceKey(std::string_view geometryId, std::string_view textureAssetId, float tiling) {
    if (textureAssetId.empty()) return std::string(geometryId);
    return "world-surface:" + std::to_string(geometryId.size()) + ":" + std::string(geometryId) +
        ":" + std::to_string(textureAssetId.size()) + ":" + std::string(textureAssetId) +
        ":" + std::to_string(std::bit_cast<std::uint32_t>(tiling));
}
} // namespace novacore::assets

