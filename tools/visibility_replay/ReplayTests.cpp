#include "Benchmark.hpp"

#include <iostream>

namespace {
using namespace novacore;
using namespace novacore::render;

void check(bool valid, const char* message) {
    if (!valid) throw std::runtime_error(message);
}

std::shared_ptr<assets::GltfMeshData> fixture() {
    auto source = std::make_shared<assets::GltfMeshData>();
    auto& p = source->primitives.emplace_back();
    p.positions = {{-1, 0, 0}, {1, 0, 0}, {0, 1, 0}};
    p.indices = {0, 1, 2, 0, 1, 2, 0, 1, 2};
    auto levels = std::make_shared<assets::GltfPrimitiveData::IndexLods>();
    (*levels)[0] = {0, 1, 2, 0, 1, 2};
    (*levels)[1] = {0, 1, 2};
    p.indexLods = levels;
    p.materialIndex = 0;
    source->materials.resize(1);
    auto& image = source->images.emplace_back();
    image.encodedBytes = std::make_shared<const std::vector<std::uint8_t>>(99);
    return source;
}

void verify() {
    replay::Scene scene;
    replay::Scene::Scratch scratch;
    RenderCamera3D camera{.enabled = true, .position = {}, .farPlane = 100};
    const auto sample = [&](const std::vector<RenderMesh3D>& meshes) {
        return scene.sample(meshes, camera, {1920, 1080}, scratch);
    };
    check(sample({}) == replay::Result{}, "empty scene");
    const auto source = fixture();
    RenderMesh3D near{};
    near.mesh = scene.add(source);
    near.geometryLodFromBounds = true;
    near.position = {0, 0, 4};
    auto medium = near;
    medium.position.z = 20;
    auto far = near;
    far.position.z = 80;
    check(sample({near}).triangles == 3, "full LOD");
    check(sample({medium}).triangles == 2, "medium LOD");
    check(sample({far}).triangles == 1, "far LOD");
    auto invalid = far;
    invalid.scale.y = 0;
    auto back = near;
    back.position.z *= -1;
    auto outside = far;
    outside.position.z = 150;
    auto mirror = near;
    mirror.scale = {-2, 0.5F, 1};
    mirror.yawDegrees = 45;
    auto other = near;
    other.mesh = scene.add(std::make_shared<assets::GltfMeshData>(*source));
    auto result = sample({near, medium, far, invalid, back, outside, mirror, other});
    check(result.input == 8 && result.invalid == 1 && result.visible == 5 && result.materials == 2 &&
          result.assets == 2 && result.fullTriangles == 15 && result.triangles == 12, "mixed admission");
    const auto bytes = scene.footprint();
    check(bytes.materials == 2 && bytes.assets == 2 && bytes.encodedImageBytes == 99 &&
          bytes.indexBytes == 2 * 20 + 12 + 8, "shared packed indices, padding and encoded image");
    check(sample({back}).materials == 0 && sample({near}).materials == 1, "scratch reset");
    auto partial = fixture();
    auto remote = partial->primitives.front();
    for (auto& vertex : remote.positions) vertex.x += 50;
    partial->primitives.push_back(remote);
    auto boundary = near;
    boundary.mesh = scene.add(partial);
    result = sample({boundary});
    check(result.visible == 1 && result.primitives == 1 && result.indirectCandidates == 2,
          "local primitive culling follows coarse acceptance");
    std::vector<RenderMesh3D> many(detail::kMeshCommandCapacity + 1U, near);
    result = sample(many);
    check(result.visible == many.size() && result.indirectCandidates == detail::kMeshCommandCapacity &&
          result.excessPrimitives == 1 && result.directDraws == 1, "capacity preserves direct fallback");
    const auto full = replay::placements(8120, replay::stressCounts.back());
    for (const auto count : replay::stressCounts) {
        const auto plan = replay::placements(8120, count);
        std::vector<unsigned> frequency(8120);
        check(plan.size() == count, "requested placement count");
        for (std::size_t i = 0; i < count; ++i) {
            const auto& item = plan[i];
            check(i >= 8120 || (item.source == i && item.offset.lengthSquared() == 0), "original placements");
            check(item.source == full[i].source && (item.offset - full[i].offset).lengthSquared() == 0,
                  "stable prefixes across tiers");
            ++frequency.at(item.source);
        }
        check(std::ranges::max(frequency) - std::ranges::min(frequency) <= 1, "balanced repetition");
    }
    const auto measured = replay::measure(scene, many, camera, {1920, 1080}, scratch, 5);
    check(measured.counts == result && measured.percentile(50) <= measured.percentile(99),
          "deterministic measurement");
    auto broken = fixture();
    broken->primitives.front().indices[0] = 90;
    const auto before = scene.footprint();
    try {
        (void)scene.add(broken);
        throw std::runtime_error("invalid indices accepted");
    } catch (const std::invalid_argument&) {}
    check(scene.footprint().assets == before.assets && scene.footprint().materials == before.materials &&
          scene.footprint().indexBytes == before.indexBytes, "failed import leaves catalog intact");
    auto wide = replay::placements(1, 2, 600);
    auto distant = near;
    distant.position = distant.position + wide[1].offset;
    check(sample({near, distant}).visible == 1, "distant control preserves original visibility");
}
} // namespace

int main() try {
    verify();
    std::cout << "Static visibility replay checks passed\n";
} catch (const std::exception& e) {
    std::cerr << e.what() << '\n';
    return 1;
}
