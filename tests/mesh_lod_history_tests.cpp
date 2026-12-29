#include "../engine/src/render/vulkan/passes/mesh/MeshLodHistory.hpp"
#include "../engine/src/render/vulkan/passes/mesh/MeshDrawMath.hpp"
#include "../engine/src/render/vulkan/resources/mesh/RibbonLods.hpp"
#include "../engine/src/render/vulkan/passes/mesh/MeshCullBatch.hpp"

#include <cmath>
#include <iostream>
#include <limits>

namespace {
using namespace novacore::render;
using namespace novacore::render::detail;
using enum GeometryLod;

int failures = 0;
void check(bool ok, const char* message) {
    if (!ok) {
        std::cerr << message << '\n';
        ++failures;
    }
}

constexpr CameraBounds sign{{}, {1, 0.3F, 0}, true};

// 1,000 display pixels wide with a unit focal length. Move a flat sign
// along the optical axis, with the same clip translation as TAA.
ScreenLodChoice project(float pixels, float jitter = 0) {
    auto clip = identity();
    clip.at(3, 2) = 1;
    clip.at(3, 3) = 1000 / pixels;
    for (int i = 0; i < 4; ++i) {
        clip.at(0, i) += jitter * clip.at(3, i);
        clip.at(1, i) -= jitter * clip.at(3, i);
    }
    return screenLodChoice(sign, clip, 1000, 1000);
}

void testTravel() {
    RenderFrameInfo frame;
    frame.camera3D.enabled = true;
    RenderMesh3D mesh;
    mesh.mesh = {1, 1};
    MeshLodHistory history;
    std::uint64_t serial = 0;
    int flips = 0, stable = 0;
    auto previous = Full;
    auto step = [&](float pixels, GeometryLod expected) {
        history.beginWorld(frame, ++serial, 1000, 1000);
        const auto choice = project(pixels, serial % 2 ? 0.0007F : -0.0007F);
        const auto tier = history.select(mesh, choice);
        flips += previous != choice.target;
        previous = choice.target;
        stable += static_cast<int>(history.changed);
        check(tier == expected && tier <= choice.target, "wrong tier or delayed promotion");
        check(history.held == (tier != choice.target), "held instance counter");
    };
    for (int i = 0; i < 40; ++i) step(i % 2 ? 104.8F : 105.2F, Full);
    step(99.1F, Full);
    step(98.9F, Medium);
    for (int i = 0; i < 40; ++i) step(i % 2 ? 51.8F : 52.2F, Medium);
    step(49.1F, Medium);
    step(48.9F, Far);
    step(51.9F, Far);
    step(52.1F, Medium);
    step(104.9F, Medium);
    step(105.1F, Full);
    check(stable == 4 && flips == 80, "threshold oscillation was not eliminated");
    step(15, Far);
    step(140, Full);
    std::cout << "Threshold changes " << flips - 2 << " -> " << stable - 2 << '\n';
}

void testIdentityAndCuts() {
    RenderFrameInfo frame;
    frame.camera3D.enabled = true;
    MeshLodHistory history;
    RenderMesh3D first;
    first.mesh = {19, 2};
    auto second = first;
    second.position.x = 2;
    history.beginWorld(frame, 0, 1000, 1000);
    check(history.select(first, project(110)) == Full && history.select(second, project(80)) == Medium,
          "shared handle must keep distinct placements");
    history.beginWorld(frame, 1, 1000, 1000);
    check(history.select(second, project(103)) == Medium && history.select(first, project(103)) == Full &&
          history.matches == 2 && history.held == 1, "submission reorder changed identity");
    auto different = first;
    different.scale.x = -1;
    check(history.select(different, project(103)) == Medium, "mirrored scale borrowed a tier");
    different = first;
    different.mesh.generation++;
    check(history.select(different, project(103)) == Medium, "recycled handle borrowed a tier");
    different = first;
    different.rollDegrees = 1;
    check(history.select(different, project(103)) == Medium, "rotation borrowed a tier");
    for (int i = 0; i < 100; ++i) {
        different.rollDegrees = static_cast<float>(i + 2);
        check(history.select(different, project(103)) == Medium, "collision borrowed a tier");
    }
    history.beginWorld(frame, 2, 1000, 1000);
    check(history.select(first, project(103)) == Full, "collision displaced a live entry");
    history.beginWorld(frame, 3, 1000, 1000);
    history.beginWorld(frame, 4, 1000, 1000);
    check(history.select(first, project(103)) == Medium && !history.matches, "invisible placement retained a tier");
    std::uint64_t serial = 4;
    const auto cut = [&](auto change) {
        history.beginWorld(frame, ++serial, 1000, 1000);
        check(history.select(first, project(110)) == Full, "cut preparation");
        auto altered = frame;
        std::uint32_t width = 1000;
        change(altered, width);
        history.beginWorld(altered, ++serial, width, 1000);
        check(history.select(first, project(103)) == Medium && !history.matches, "stale tier after cut");
    };
    cut([](auto& f, auto&) { f.camera3D.position.x += 3; });
    cut([](auto& f, auto&) { f.camera3D.yawDegrees += 90; });
    cut([](auto& f, auto&) { f.camera3D.rollDegrees += 45; });
    cut([](auto& f, auto&) { f.camera3D.verticalFovDegrees += 20; });
    cut([](auto& f, auto&) { f.resetTemporalHistory = true; });
    cut([](auto&, auto& width) { width = 1024; });
    cut([&](auto&, auto&) { ++serial; });
}

void testGuard() {
    auto clip = identity();
    const CameraBounds tiny{{}, {0.1F, 0.1F, 0.1F}, true};
    clip.at(3, 3) = 5.2F;
    auto choice = screenLodChoice(tiny, clip, 1000, 1000);
    check(choice.target == Far && choice.withPrevious(Full) == Full, "close approach jitter");
    clip.at(3, 3) = 5.4F;
    check(screenLodChoice(tiny, clip, 1000, 1000).withPrevious(Full) == Far, "guard did not release");
    clip.at(3, 3) = 4.9F;
    check(screenLodChoice(tiny, clip, 1000, 1000).withPrevious(Far) == Full, "late close approach");
    clip.at(3, 3) = 20;
    check(!screenLodChoice(tiny, clip, 0, 1000).valid && !screenLodChoice({}, clip, 1000, 1000).valid,
          "bad extent or missing bounds");
    clip.at(0, 0) = std::numeric_limits<float>::quiet_NaN();
    choice = screenLodChoice(tiny, clip, 1000, 1000);
    check(!choice.valid && choice.target == Full, "invalid projection must preserve detail and bypass history");
}

void testRibbonLods() {
    novacore::assets::GltfPrimitiveData source;
    novacore::assets::GltfMaterialData material;
    material.doubleSided = true;
    MeshBounds box;
    for (unsigned i = 0; i < 64; ++i) {
        const auto first = i * 13;
        const float x = float(i % 8) * 0.2F;
        const float z = float(i / 8) * 0.2F;
        for (unsigned r = 0; r < 4; ++r) {
            const float bend = i % 2 && r == 2 ? .032F : 0;
            for (int side : {-1, 0, 1})
                source.positions.push_back({x + .005F * side, r * .03F, z + bend + (side ? 0 : .001F)});
            for (auto v : {first + 3*r, first + 3*r + 1}) {
                if (r < 3) source.indices.insert(source.indices.end(), {v,v+1,v+3,v+1,v+4,v+3});
                else source.indices.insert(source.indices.end(), {v,v+1,first+12});
            }
        }
        source.positions.push_back({x,.12F,z});
    }
    for (const auto& p : source.positions) box.include(p);
    std::vector<VulkanMeshVertex> vertices(source.positions.size());
    const auto plan = buildRibbonLods(source, &material, box, vertices);
    check(bool(plan.ranges), "missing ribbon stream");
    if (!plan.ranges) return;
    const auto near = plan.ranges->select(50);
    const auto mid = plan.ranges->select(16);
    const auto far = plan.ranges->select(0);
    check(near.firstIndex == source.indices.size() && near.indexCount == 64 * 15 + 32 * 3 &&
          near.end() == mid.firstIndex && mid.indexCount == 32 * (3 + 6) + 32 * 3 &&
          mid.end() == far.firstIndex && far.indexCount == 64 * 3 && far.end() == plan.indices.size(),
          "packed ribbon offsets, straight and curved populations");
    check(std::equal(source.indices.begin(), source.indices.end(), plan.indices.begin()), "base indices changed");
    const auto invalid = plan.ranges->select(std::numeric_limits<float>::quiet_NaN());
    check(invalid.firstIndex == near.firstIndex, "nonfinite projection dropped detail");
    for (unsigned i = 0; i < 64; ++i) {
        for (auto v : {13*i,13*i+1,13*i+2})
            check(vertices[v].texcoord1[0] == -8192 && vertices[v].texcoord1[1] == 0, "root moves");
        check(vertices[13*i+12].texcoord1[1] == 1, "tip does not move");
    }
    auto previous = near;
    for (int step = 0; step <= 128; ++step) {
        const auto px = step <= 64 ? 40.f - 24.f * step / 64 : 16.f - 10.f * (step-64) / 64;
        const auto range = plan.ranges->select(px);
        check(range.firstIndex >= previous.firstIndex && range.indexCount <= previous.indexCount &&
              previous.indexCount - range.indexCount <= 15 && range.end() <= plan.indices.size(),
              "receding camera changed multiple cohorts or increased work");
        previous = range;
        std::array<unsigned,64> tips{};
        for (auto j = range.firstIndex; j < range.end(); ++j) {
            const auto v = plan.indices[j];
            check(v < vertices.size() && vertices[v].texcoord1[0] == -8192, "invalid proxy vertex");
            if (v < source.positions.size() && v % 13 == 12) ++tips[v/13];
        }
        check(std::ranges::all_of(tips, [](unsigned n){ return n == 1; }), "missing or duplicated blade");
    }
    const auto candidate = meshCullCandidate(identity(), cameraBounds(box), far, 91, true);
    check(candidate.firstIndex == far.firstIndex && candidate.indexCount == far.indexCount &&
          candidate.firstInstance == 91 && candidate.cull == 3, "indirect ribbon changed cull or instance key");
    vertices.resize(source.positions.size());
    auto skipped = [&] {
        return buildRibbonLods(source, &material, box, vertices).indices.empty() &&
               vertices.size() == source.positions.size();
    };
    source.indexLods = std::make_shared<novacore::assets::GltfPrimitiveData::IndexLods>();
    check(skipped(), "authored tiers must take precedence");
    source.indexLods.reset();
    source.texcoords1.resize(source.positions.size(), {1, 2});
    check(skipped(), "secondary UV would be overwritten");
    source.texcoords1.clear();
    material.alphaMode = "MASK";
    check(skipped(), "cutout ribbon accepted");
    material.alphaMode = "OPAQUE";
    source.skinIndex = 0;
    check(skipped(), "skinned ribbon accepted");
    source.skinIndex = -1;
    source.indices.back() += 1;
    check(skipped(), "partial topology accepted");
    source.indices.back() -= 1;
    source.positions.back().x = std::numeric_limits<float>::quiet_NaN();
    check(skipped(), "non-finite ribbon accepted");
}

void testFlatRibbonLods() {
    novacore::assets::GltfPrimitiveData source;
    novacore::assets::GltfMaterialData material;
    material.doubleSided = true;
    MeshBounds box;
    auto tiers = std::make_shared<novacore::assets::GltfPrimitiveData::IndexLods>();
    for (unsigned i = 0; i < 113; ++i) {
        const unsigned base = i * 7;
        for (unsigned j = 0; j < 7; ++j) {
            const float t = float(j / 2) / 3;
            const float width = j < 6 ? (j % 2 ? .01F : -.01F) : 0;
            source.positions.push_back({float(i % 11)*.1F + width, t*.12F, float(i / 11)*.1F + t*t*.08F});
            source.texcoords.push_back({.5F + width, 1 - t});
            box.include(source.positions.back());
        }
        for (unsigned k : {0,1,2,2,1,3,2,3,4,4,3,5,4,5,6}) source.indices.push_back(base + k);
        for (unsigned k : {0,1,4,4,1,5,4,5,6}) (*tiers)[0].push_back(base + k);
        for (unsigned k : {0,1,6}) (*tiers)[1].push_back(base + k);
    }
    source.indexLods = tiers;
    std::vector<VulkanMeshVertex> buffer(source.positions.size());
    const auto plan = buildRibbonLods(source, &material, box, buffer);
    check(plan.ranges && plan.ranges->select(100).indexCount == 113 * 9 + 57 * 3 &&
          plan.ranges->select(0).indexCount == 113 * 3, "flat strip tiers");
    for (auto i = source.positions.size(); i < buffer.size(); ++i) {
        const auto& v = buffer[i];
        check(v.position[0] >= box.minimum.x && v.position[0] <= box.maximum.x &&
              v.position[1] >= box.minimum.y && v.position[1] <= box.maximum.y &&
              v.position[2] >= box.minimum.z && v.position[2] <= box.maximum.z, "shoot left culling bounds");
    }
    buffer.resize(source.positions.size());
    (*tiers)[1][1] = 7;
    check(!buildRibbonLods(source, &material, box, buffer).ranges, "mixed blade index tier");
}

#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
void testMeshDispatch() {
    RenderFrameInfo frame;
    frame.camera3D.enabled = true;
    frame.camera3D.position = {};
    RenderMesh3D mesh;
    mesh.mesh = {7, 1};
    mesh.geometryLodFromBounds = true;
    mesh.position.z = 100;
    const auto model = mesh_draw::modelMatrixForMesh(mesh);
    GpuMeshAsset asset;
    asset.cameraBounds[0] = sign;
    MeshLodHistory history;
    auto clip = identity();
    float focal = 0;
    const auto draw = [&](const Mat4* projection) {
        return mesh_draw::geometryLodForMesh(mesh, frame.camera3D, asset, model, 0,
            {500, 500}, projection, focal, {1000, 1000}, &history);
    };
    clip.at(3, 3) = 9;
    history.beginWorld(frame, 0, 1000, 1000);
    check(draw(&clip) == Full, "missing LOD buffers");
    asset.hasRibbonLods = true;
    clip.at(3, 3) = 40;
    asset.primitives.emplace_back();
    auto& primitive = asset.primitives.front();
    primitive.indexCount = 300;
    primitive.ribbonLods = std::make_unique<RibbonRanges>();
    auto& cuts = primitive.ribbonLods->cuts;
    for (unsigned i = 0; i <= RibbonRanges::steps; ++i) {
        cuts[0][i] = 300 + 3*i;
        cuts[1][i] = 492 + 3*(i/2);
        cuts[2][i] = 588 + 3*(i/4);
    }
    const auto scene = [&](const Mat4* projection) {
        const auto selection = mesh_draw::sceneLodForMesh(mesh, frame.camera3D, asset, model, 0,
            {500,500}, projection, focal, {1000,1000}, &history, 0.1F);
        return primitive.sceneIndices(selection.tier, selection.ribbonPixels);
    };
    check(scene(&clip).firstIndex == 588 && scene(nullptr).firstIndex == 588 &&
          primitive.drawIndices(Far).count == 300 && history.matches == 0, "world/shadow offset or planar fallback");
    frame.camera3D.position.z = 82;
    const auto transition = scene(&clip);
    auto jitter = clip;
    jitter.at(0, 3) += .003F;
    frame.camera3D.yawDegrees = 30;
    float nativeFocal = 0;
    const auto native = mesh_draw::sceneLodForMesh(mesh, frame.camera3D, asset, model, 0,
        {1000,1000}, &jitter, nativeFocal, {1000,1000}, &history);
    check(transition.firstIndex > 300 && transition.firstIndex < 588 &&
          transition.firstIndex == primitive.sceneIndices(native.tier, native.ribbonPixels).firstIndex &&
          focal * 2 == nativeFocal && history.matches == 0,
          "ribbon changed with camera rotation, projection jitter or internal resolution");
    frame.camera3D.yawDegrees = 0;
    frame.camera3D.position.z = 100;
    check(scene(&clip).firstIndex == 300 && scene(nullptr).firstIndex == 588, "shadow texel density ignored");
    mesh.color[3] = 0.5F;
    check(scene(&clip).firstIndex == 0 && scene(nullptr).firstIndex == 0, "translucent ribbon");
    mesh.color[3] = 1;
    mesh.geometryLodHeightMeters = 1;
    check(scene(&clip).firstIndex == 0 && scene(nullptr).firstIndex == 0, "actor inherited ribbon tiers");
    mesh.geometryLodHeightMeters = 0;
    frame.camera3D.position.z = 0;
    const auto padded = mesh_draw::motionBounds(sign, {-2.F,40.F,.5F});
    check(padded.extent.x >= 1.46F && padded.extent.y >= 9.5F && padded.extent.z >= .115F,
          "motion bound lost scale or mirror");
    asset.hasRibbonLods = false;
    clip.at(3, 3) = 9;
    history = {};
    history.beginWorld(frame, 0, 1000, 1000);
    asset.hasIndexLods = true;
    check(draw(&clip) == Full, "near static");
    history.beginWorld(frame, 1, 1000, 1000);
    clip.at(3, 3) = 9.8F;
    check(draw(nullptr) == Far && history.matches == 0, "shadow polluted world history");
    check(draw(&clip) == Full && history.held == 1, "world dispatch skipped history");
    history.beginWorld(frame, 2, 1000, 1000);
    clip.at(3, 3) = 40;
    asset.usage = MeshResourceUsage::DynamicVertices;
    check(draw(&clip) == Full && !history.matches, "animated mesh used static bounds");
    asset.usage = MeshResourceUsage::Static;
    asset.skinning = std::make_unique<GpuSkinningAsset>();
    asset.skinning->computedSlots[0] = true;
    check(draw(&clip) == Full && !history.matches, "GPU pose used bind bounds");
    mesh.geometryLodHeightMeters = 1.8F;
    check(draw(&clip) == Far && !history.matches, "explicit actor height lost its isolated policy");
}
#endif
} // namespace

int main() {
    testTravel();
    testIdentityAndCuts();
    testGuard();
    testRibbonLods();
    testFlatRibbonLods();
#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
    testMeshDispatch();
#endif
    return failures ? 1 : 0;
}
