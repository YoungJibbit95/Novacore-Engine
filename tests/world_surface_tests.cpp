#include "novacore/assets/WorldSurface.hpp"
#include "../engine/src/render/materials/MaterialTextureMath.hpp"

#include <cmath>
#include <cstdlib>
#include <filesystem>
#include <iostream>
#include <limits>

namespace fs = std::filesystem;
using namespace novacore::assets;
namespace {
void require(bool ok, const char* message) {
    if (!ok) { std::cerr << message << '\n'; std::exit(1); }
}
}

int main() {
    const auto root = fs::absolute(fs::path(__FILE__).parent_path() / "fixtures/materials");
    AssetRecord png;
    png.id = "test_checker";
    png.kind = AssetKind::Texture;
    png.cookedPath = "checker.png";
    GltfImageData image;
    require(!loadWorldSurfaceTexture(png, root, image), "load catalog PNG");
    const auto originalBytes = image.encodedBytes;
    require(originalBytes && !originalBytes->empty() && image.mimeType == "image/png", "retain encoded PNG");
    for (const fs::path& path : {fs::path("../materials/checker.png"), root / "checker.png",
                                 fs::path("solid.gif"), fs::path("missing.png")}) {
        auto wrong = png; wrong.cookedPath = path;
        require(loadWorldSurfaceTexture(wrong, root, image).has_value() &&
                image.encodedBytes == originalBytes, "reject invalid path without changing image");
    }
    auto jpeg = png; jpeg.cookedPath = "solid.jpg";
    GltfImageData photo;
    require(!loadWorldSurfaceTexture(jpeg, root, photo) && photo.mimeType == "image/jpeg", "load catalog JPEG");
    auto jpegBox = makeWorldUnitBox();
    require(!applyWorldSurfaceTexture(jpegBox, photo, 2), "apply JPEG to box");
    auto wrongKind = png; wrongKind.kind = AssetKind::Mesh;
    require(loadWorldSurfaceTexture(wrongKind, root, image).has_value(), "reject a mesh record");

    WorldSurfaceMaterial surface;
    require(!loadWorldSurfaceMaterial(jpeg, root, surface) && !surface.layers &&
            surface.encodedSize() == photo.encodedBytes->size(), "ordinary catalog images stay color-only");
    const auto previous = surface.baseColor.encodedBytes;
    auto missing = png;
    missing.tags = {"surface", "surface-pbr"};
    require(loadWorldSurfaceMaterial(missing, root, surface).has_value() &&
            surface.baseColor.encodedBytes == previous && !surface.layers,
            "a declared missing companion must not publish half a material");
    surface.layers = WorldSurfaceLayers{image, {}};
    GltfMeshData layeredBox;
    require(makeTexturedWorldBox(surface, 3, layeredBox).has_value() && layeredBox.primitives.empty(),
            "reject partial PBR layers");
    require(!loadWorldSurfaceTexture(png, root, surface.layers->orm), "independently owned ORM fixture");
    require(!makeTexturedWorldBox(surface, 2.5F, layeredBox), "create a tiled layered surface");
    const auto& layerMat = layeredBox.materials.at(0);
    const auto plan = novacore::render::detail::materialOcclusionPlan(layeredBox, layerMat);
    require(layeredBox.images.size() == 3 && layeredBox.textures.size() == 3 &&
            layeredBox.sceneInfo.imageCount == 3 && layerMat.metallicFactor == 1 &&
            layerMat.baseColorTextureIndex == 0 && layerMat.normalTextureIndex == 1 &&
            layerMat.metallicRoughnessTextureIndex == 2 && layerMat.occlusionTextureIndex == 2 &&
            plan && plan->mode == novacore::render::detail::MaterialOcclusionMode::SharedSample,
            "share one linear sample between ambient visibility and metallic/roughness");
    require(surface.encodedSize() == photo.encodedBytes->size() + 2 * originalBytes->size() &&
            layerMat.baseColorTiling == 1 && layerMat.normalTexCoord == 0 && layerMat.occlusionTexCoord == 0 &&
            layerMat.metallicRoughnessTexCoord == 0, "count the packed image once and tile all layers exactly once");
    const auto& tiled = layeredBox.primitives.at(0).texcoords;
    for (std::size_t i = 0; i < 24; i += 4) {
        require(tiled.at(i).x == 0 && tiled.at(i).y == 2.5F &&
                tiled.at(i+2).x == 2.5F && tiled.at(i+2).y == 0, "repeat on every face with top-left V");
    }
    require(makeTexturedWorldBox(surface, 0, layeredBox).has_value() &&
            layeredBox.images.at(1).encodedBytes == originalBytes, "invalid repeat preserves previous output");

    auto box = makeWorldUnitBox();
    auto& p = box.primitives.at(0);
    require(p.positions.size() == 24 && p.indices.size() == 36 && p.normals.size() == 24 &&
            p.texcoords.size() == 24, "six independent faces with normals and UVs");
    for (std::size_t i = 0; i < p.indices.size(); i += 3) {
        const auto first = p.indices[i];
        const auto a = p.positions.at(p.indices[i+1]) - p.positions.at(first);
        const auto b = p.positions.at(p.indices[i+2]) - p.positions.at(first);
        const novacore::math::Vec3 cross{a.y*b.z-a.z*b.y, a.z*b.x-a.x*b.z, a.x*b.y-a.y*b.x};
        const auto n = p.normals.at(first);
        require(cross.x*n.x + cross.y*n.y + cross.z*n.z > .99F, "outward box triangle winding");
    }
    require(!applyWorldSurfaceTexture(box, image, 3.0F), "texture unit box");
    const auto& boxMat = box.materials.at(p.materialIndex);
    const auto& tex = box.textures.at(boxMat.baseColorTextureIndex);
    require(box.images.at(tex.imageIndex).encodedBytes == originalBytes && tex.samplerIndex == -1,
            "shared encoded bytes and default REPEAT sampler");
    const auto gpu = novacore::render::detail::materialTextureUniforms(boxMat);
    require(gpu && gpu->occlusion[3] == 3 && boxMat.metallicFactor == 0 &&
            p.texcoords[2].x == 1.0F && p.texcoords[2].y == 0.0F, "tile only base color at sample time");

    require(!applyWorldSurfaceTexture(box,image,3) && box.images.size() == 1 && box.textures.size() == 1,
            "reapplying a shared texture reuses its image and REPEAT sampler reference");

    auto mesh = box;
    auto& material = mesh.materials[0];
    auto& geometry = mesh.primitives[0];
    geometry.texcoords1 = geometry.texcoords;
    material.baseColorTexCoord = 1;
    material.normalTextureIndex = 0;
    material.normalTexCoord = 1;
    material.baseColorFactor = {.1F,.2F,.3F,1};
    material.textureTransforms[0].enabled = true;
    mesh.materials.emplace_back().alphaMode = "BLEND"; // unused material cannot suppress a rendered primitive
    require(!applyWorldSurfaceTexture(mesh,image,0.5F), "override authored textured material");
    const auto& changed = mesh.materials.front();
    require(changed.baseColorTexCoord == 1 && changed.normalTexCoord == 1 && changed.normalTextureIndex == 0 &&
            !changed.textureTransforms[0].enabled && changed.baseColorFactor[0] == 1 &&
            geometry.texcoords1[2].x == 1.0F && geometry.normals[0].x == 1.0F, "preserve non-base PBR and geometry");

    const auto imageCount = mesh.images.size();
    mesh.materials[0].textureTransforms[2].enabled = true;
    require(applyWorldSurfaceTexture(mesh,image,2).has_value() && mesh.images.size() == imageCount &&
            mesh.materials[0].baseColorTiling == .5F, "reject unsupported normal-map transform transactionally");
    mesh.materials[0].textureTransforms[2].enabled = false;
    mesh.materials[0].alphaMode = "MASK";
    require(applyWorldSurfaceTexture(mesh,image,2).has_value() && mesh.images.size() == imageCount,
            "reject referenced masked material before changing mesh");

    auto projected = makeWorldUnitBox();
    projected.primitives[0].texcoords.clear();
    require(!applyWorldSurfaceTexture(projected,image,1) && projected.primitives[0].texcoords.size()==24 &&
            projected.primitives[0].texcoords[0].x != projected.primitives[0].texcoords[1].x,
            "project missing UVs on a vertical face");
    require(applyWorldSurfaceTexture(projected,image,std::numeric_limits<float>::infinity()).has_value() &&
            applyWorldSurfaceTexture(projected,image,0).has_value(), "reject invalid texture tiling");
    require(worldSurfaceResourceKey("mesh","",1) == "mesh" &&
            worldSurfaceResourceKey("mesh","tex",1) != worldSurfaceResourceKey("mesh","tex",1.00001F) &&
            worldSurfaceResourceKey("","tex",1) != worldSurfaceResourceKey("box","tex",1) &&
            worldSurfaceResourceKey("mesh","tex",1) != worldSurfaceResourceKey("mesh","alt",1),
            "keep default geometry identity and distinguish authored variants");
    return 0;
}

