#include "novacore/assets/GltfDocument.hpp"

#include <filesystem>
#include <iomanip>
#include <iostream>

// Exercise the same public mesh importer as a game consumer, without a window.
int main(int argc, char** argv) {
    if (argc != 2) {
        std::cerr << "Usage: novacore_asset_inspect <cooked glTF or GLB>\n";
        return 2;
    }
    novacore::assets::GltfMeshData mesh;
    const auto result = novacore::assets::loadGltfMeshData(std::filesystem::path(argv[1]), mesh);
    if (!result.ok()) {
        for (const auto& error : result.errors) {
            std::cerr << error << '\n';
        }
        return 1;
    }
    std::cout << "nodes " << mesh.nodes.size() << "\nprimitives " << mesh.primitiveCount()
              << "\nvertices " << mesh.vertexCount() << "\nindices " << mesh.indexCount()
              << "\nmaterials " << mesh.materials.size() << "\ntextures " << mesh.textures.size()
              << "\nimages " << mesh.images.size() << '\n';
    for (std::size_t i = 0; i < mesh.primitives.size(); ++i) {
        const auto& lods = mesh.primitives[i].indexLods;
        if (lods) {
            std::cout << "primitive " << i << " medium_indices " << (*lods)[0].size()
                      << " far_indices " << (*lods)[1].size() << '\n';
        }
    }
    for (const auto& material : mesh.materials) {
        std::cout << "material " << std::quoted(material.name)
                  << " base " << material.baseColorTextureIndex
                  << " normal " << material.normalTextureIndex
                  << " rough_metal " << material.metallicRoughnessTextureIndex
                  << " occlusion " << material.occlusionTextureIndex << '\n';
    }
    if (mesh.animationData) {
        for (const auto& skin : mesh.animationData->skins) {
            std::cout << "skin " << skin.skinIndex << " joints " << skin.joints.size() << '\n';
        }
        for (const auto& clip : mesh.animationData->animations) {
            std::cout << "clip " << std::quoted(clip.name) << " seconds " << clip.durationSeconds
                      << " channels " << clip.channels.size() << '\n';
        }
    }
    return 0;
}
