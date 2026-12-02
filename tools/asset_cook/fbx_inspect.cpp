#include <ufbx.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <limits>
#include <memory>

int main(int argc, char** argv) {
    if (argc != 2) {
        std::cerr << "Usage: novacore_fbx_inspect <source.fbx>\n";
        return 2;
    }
    ufbx_load_opts options{};
    options.file_format = UFBX_FILE_FORMAT_FBX;
    options.load_external_files = false;
    options.node_depth_limit = 512;
    options.temp_allocator.memory_limit = 512U * 1024U * 1024U;
    options.result_allocator.memory_limit = 512U * 1024U * 1024U;
    options.target_axes = ufbx_axes_right_handed_y_up;
    options.target_unit_meters = 1;
    ufbx_error error{};
    std::unique_ptr<ufbx_scene, decltype(&ufbx_free_scene)> scene{
        ufbx_load_file(argv[1], &options, &error), ufbx_free_scene};
    if (!scene) {
        char message[1024]{};
        ufbx_format_error(message, sizeof(message), &error);
        std::cerr << message << '\n';
        return 1;
    }
    std::array<double, 3> minimum, maximum;
    minimum.fill(std::numeric_limits<double>::infinity());
    maximum.fill(-std::numeric_limits<double>::infinity());
    std::size_t triangles = 0, skinnedTriangles = 0, points = 0;
    for (const auto* node : scene->nodes) {
        if (!node->mesh) continue;
        triangles += node->mesh->num_triangles;
        if (node->mesh->skin_deformers.count) skinnedTriangles += node->mesh->num_triangles;
        for (auto vertex : node->mesh->vertices) {
            const auto position = ufbx_transform_position(&node->geometry_to_world, vertex);
            for (std::size_t i = 0; i < 3; ++i) {
                if (!std::isfinite(position.v[i])) {
                    std::cerr << "Non-finite mesh coordinates\n";
                    return 1;
                }
                minimum[i] = std::min<double>(minimum[i], position.v[i]);
                maximum[i] = std::max<double>(maximum[i], position.v[i]);
            }
            ++points;
        }
    }
    const auto externalTextures = std::count_if(scene->texture_files.begin(), scene->texture_files.end(),
        [](const ufbx_texture_file& file) { return !file.content.size; });
    const auto proceduralTextures = std::count_if(scene->textures.begin(), scene->textures.end(),
        [](const ufbx_texture* texture) { return texture->type != UFBX_TEXTURE_FILE; });
    std::cout << std::setprecision(12)
              << "{\"nodes\":" << scene->nodes.count << ",\"meshes\":" << scene->meshes.count
              << ",\"triangles_instanced\":" << triangles << ",\"materials\":" << scene->materials.count
              << ",\"skinned_triangles_instanced\":" << skinnedTriangles
              << ",\"bones\":" << scene->bones.count << ",\"skin_clusters\":" << scene->skin_clusters.count
              << ",\"animation_stacks\":" << scene->anim_stacks.count << ",\"curves\":" << scene->anim_curves.count
              << ",\"external_textures\":" << externalTextures << ",\"procedural_textures\":" << proceduralTextures
              << ",\"texture_files\":" << scene->texture_files.count
              << ",\"morphs\":" << scene->blend_deformers.count << ",\"caches\":" << scene->cache_files.count
              << ",\"constraints\":" << scene->constraints.count
              << ",\"cameras\":" << scene->cameras.count << ",\"lights\":" << scene->lights.count
              << ",\"bind_geometry_bounds_m\":";
    if (points) {
        std::cout << "[[" << minimum[0] << ',' << minimum[1] << ',' << minimum[2] << "],["
                  << maximum[0] << ',' << maximum[1] << ',' << maximum[2] << "]]";
    } else {
        std::cout << "null";
    }
    std::cout << "}\n";
}
