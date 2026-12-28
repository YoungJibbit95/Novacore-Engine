#include "novacore/Novacore.hpp"
#include "novacore/render/WorldMeshDraw.hpp"
#include "../engine/src/render/camera/CameraMath.hpp"
#include "../engine/src/render/vulkan/resources/mesh/DynamicMeshUpdates.hpp"
#include "../engine/src/render/visibility/GeometryLod.hpp"
#include "../engine/src/render/vulkan/resources/mesh/GpuMeshResidency.hpp"
#include "../engine/src/render/vulkan/presentation/SwapchainPresentSemaphores.hpp"

#include <algorithm>
#include <cstdlib>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <limits>
#include <string>
#include <string_view>
#include <utility>

namespace {

int failures = 0;

void expect(bool condition, std::string_view message) {
    if (condition) {
        return;
    }

    ++failures;
    std::cerr << "[fail] " << message << '\n';
}

void testUiDrawDataValidation() {
    using namespace novacore::render;
    UiDrawData data;
    data.width = 1280; data.height = 720;
    data.vertices = {{{0,0}},{{100,0}},{{0,100}}};
    data.indices = {0,1,2};
    data.commands.push_back({0,3,{0,0,1280,720},{}});
    expect(data.valid(), "native UI triangle accepted");
    data.indices[2] = 3;
    expect(!data.valid(), "out-of-bounds UI indices rejected");
    data.indices[2] = 2;
    data.commands[0].indexCount = 6;
    expect(!data.valid(), "out-of-bounds UI draw range rejected");
    data.commands[0].indexCount = 3;
    auto texture = std::make_shared<UiTexture>(UiTexture{1,1,{255,255,255,255}});
    data.commands[0].texture = texture;
    expect(data.valid(), "premultiplied RGBA texture accepted");
    texture->rgba.pop_back();
    expect(!data.valid(), "truncated UI texture rejected");
    data.commands[0].texture.reset();
    data.commands[0].clip[2] = -1;
    expect(!data.valid(), "negative UI scissor rejected");
    data.commands[0].clip[2] = 1280;
    data.vertices[0].position[0] = std::numeric_limits<float>::infinity();
    expect(!data.valid(), "non-finite UI geometry rejected");
}

void testWorldLifetime() {
    novacore::ecs::World world;

    const auto entity = world.createEntity();
    expect(world.isAlive(entity), "created entity is alive");

    world.addComponent(entity, novacore::ecs::NameComponent{"smoke"});
    expect(world.getComponent<novacore::ecs::NameComponent>(entity) != nullptr, "component can be read");

    world.destroyEntity(entity);
    expect(!world.isAlive(entity), "destroyed entity is not alive");
    expect(world.aliveCount() == 0, "alive count returns to zero");
    expect(world.getComponent<novacore::ecs::NameComponent>(entity) == nullptr, "destroy removes components");
}

void testFixedStepAccumulator() {
    novacore::core::FixedStepAccumulator accumulator({60.0, 0.25});
    accumulator.advance(1.0 / 30.0);

    int steps = 0;
    while (accumulator.shouldStep()) {
        accumulator.consumeStep();
        ++steps;
    }

    expect(steps == 2, "1/30s advances exactly two 60Hz ticks");
    expect(accumulator.consumedSteps() == 2, "consumed step counter matches");
    expect(accumulator.alpha() < 0.001, "alpha is near zero after exact fixed steps");
}

void testLoopbackChannel() {
    novacore::net::LoopbackChannel loopback;
    novacore::net::Packet packet{};
    packet.sequence = novacore::net::PacketSequence{7};
    packet.payload = {1, 2, 3, 4};

    loopback.sendToServer(packet);

    novacore::net::Packet received{};
    expect(loopback.tryReceiveForServer(received), "server receives loopback packet");
    expect(received.sequence == novacore::net::PacketSequence{7}, "packet sequence survives loopback");
    expect(received.payload.size() == 4, "packet payload survives loopback");
}

void testSequenceBufferStoresWrapsAndPrunes() {
    novacore::net::SequenceBuffer<std::uint32_t, 4> buffer;

    expect(buffer.empty(), "sequence buffer starts empty");
    expect(buffer.store(10, 100), "sequence buffer stores first value");
    expect(buffer.store(11, 110), "sequence buffer stores next value");
    expect(buffer.store(12, 120), "sequence buffer stores third value");
    expect(buffer.size() == 3, "sequence buffer counts occupied slots");
    expect(buffer.contains(11), "sequence buffer finds stored sequence");
    expect(buffer.find(11) != nullptr && *buffer.find(11) == 110, "sequence buffer reads stored value");
    expect(buffer.newestSequence().has_value() && *buffer.newestSequence() == 12, "sequence buffer tracks newest sequence");
    expect(buffer.oldestSequence().has_value() && *buffer.oldestSequence() == 10, "sequence buffer tracks oldest occupied sequence");

    expect(buffer.store(11, 111), "sequence buffer overwrites matching sequence in-place");
    expect(buffer.size() == 3, "sequence buffer overwrite does not grow size");
    expect(buffer.find(11) != nullptr && *buffer.find(11) == 111, "sequence buffer keeps overwritten value");

    expect(buffer.store(13, 130), "sequence buffer fills final slot");
    expect(buffer.store(14, 140), "sequence buffer wraps and expires oldest slot");
    expect(!buffer.contains(10), "sequence buffer expires entries outside the newest window");
    expect(buffer.contains(14), "sequence buffer keeps newest wrapped entry");
    expect(!buffer.store(9, 90), "sequence buffer rejects stale sequence");

    const auto erased = buffer.eraseThrough(12);
    expect(erased == 2, "sequence buffer erases acknowledged range");
    expect(!buffer.contains(11) && !buffer.contains(12), "sequence buffer removes acknowledged entries");
    expect(buffer.contains(13) && buffer.contains(14), "sequence buffer keeps newer entries after prune");

    expect(buffer.eraseAfter(13) == 1, "sequence buffer erases rollback range after a sequence");
    expect(buffer.contains(13) && !buffer.contains(14), "sequence buffer keeps rollback anchor");
    expect(buffer.newestSequence().has_value() && *buffer.newestSequence() == 13, "sequence buffer recomputes newest after rollback erase");

    std::uint32_t visitedSum = 0;
    buffer.forEach([&](std::uint64_t, std::uint32_t value) {
        visitedSum += value;
    });
    expect(visitedSum == 130, "sequence buffer visits occupied entries");

    buffer.clear();
    expect(buffer.empty(), "sequence buffer clears entries");
    expect(!buffer.newestSequence().has_value(), "sequence buffer clears newest sequence marker");
}

void testInterpolationBufferSamplesSnapshots() {
    novacore::net::InterpolationBuffer<float, 8> buffer;

    expect(!buffer.sample(10).valid(), "empty interpolation buffer has no sample");
    expect(buffer.store(10, 10.0F), "interpolation buffer stores first snapshot");
    expect(buffer.store(14, 14.0F), "interpolation buffer stores second snapshot");
    expect(buffer.store(17, 17.0F), "interpolation buffer stores third snapshot");

    const auto exact = buffer.sample(14);
    expect(exact.valid() && exact.exact, "interpolation buffer reports exact sample");
    expect(exact.from == exact.to && exact.from != nullptr && *exact.from == 14.0F, "exact sample points to matching snapshot");

    const auto middle = buffer.sample(12);
    expect(middle.valid(), "interpolation buffer samples between snapshots");
    expect(middle.interpolating(), "interpolation buffer reports active interpolation");
    expect(middle.fromSequence == 10 && middle.toSequence == 14, "interpolation buffer chooses neighboring snapshots");
    expect(std::abs(middle.alpha - 0.5F) < 0.001F, "interpolation buffer computes normalized alpha");

    const auto oldest = buffer.sample(5);
    expect(oldest.valid() && oldest.clampedToOldest, "interpolation buffer clamps before oldest snapshot");
    expect(oldest.fromSequence == 10 && oldest.toSequence == 10, "oldest clamp uses first snapshot");

    const auto newest = buffer.sample(20);
    expect(newest.valid() && newest.clampedToNewest, "interpolation buffer clamps after newest snapshot");
    expect(newest.fromSequence == 17 && newest.toSequence == 17, "newest clamp uses last snapshot");

    expect(buffer.eraseThrough(14) == 2, "interpolation buffer prunes acknowledged snapshots");
    expect(!buffer.sample(14).exact, "pruned interpolation snapshot is gone");
    expect(buffer.eraseAfter(15) == 1, "interpolation buffer supports rollback erase");
    expect(buffer.empty(), "interpolation buffer is empty after prune and rollback");
}

void testRenderSkyFrameData() {
    novacore::render::RenderFrameInfo frame{};

    expect(!frame.sky.enabled, "render sky is disabled by default");
    frame.sky.enabled = true;
    frame.sky.zenithColor = {0.02F, 0.12F, 0.30F, 1.0F};
    frame.sky.horizonColor = {0.55F, 0.70F, 0.82F, 1.0F};
    frame.sky.groundColor = {0.03F, 0.04F, 0.05F, 1.0F};
    frame.sky.horizonHeight = 0.42F;
    frame.sky.gradientPower = 1.6F;
    frame.sky.exposure = 1.15F;

    expect(frame.sky.enabled, "render sky can be enabled for a frame");
    expect(frame.sky.horizonColor[2] > frame.sky.zenithColor[2], "render sky keeps distinct gradient bands");
    expect(frame.sky.horizonHeight > 0.0F && frame.sky.horizonHeight < 1.0F, "render sky horizon is normalized");
    expect(frame.sky.sunAngularRadiusDegrees > 0.0F, "render sky carries an atmospheric sun disc radius");
    expect(frame.sky.hazeStrength >= 0.0F, "render sky carries haze strength");
    expect(frame.sky.cloudStrength >= 0.0F, "render sky carries cloud strength");

    frame.contactShadows.push_back(novacore::render::RenderContactShadow3D{
        {2.0F, 1.0F, -3.0F},
        0.01F,
        {0.72F, 0.44F},
        1.0F,
        0.8F,
        0.7F,
    });
    expect(frame.lighting.contactShadowsEnabled, "world lighting enables contact shadows by default");
    expect(frame.contactShadows.size() == 1U, "render frame stores contact shadow submissions");
    expect(frame.contactShadows.front().radius.x > frame.contactShadows.front().radius.y, "contact shadows support directional footprints");
}

void testRenderMaterialFallbackFrameData() {
    novacore::render::RenderMesh3D mesh{};

    expect(mesh.material.rimScale == 1.0F, "render mesh material fallback starts neutral for rim");
    expect(mesh.material.specularScale == 1.0F, "render mesh material fallback starts neutral for specular");
    expect(mesh.material.contrastScale == 1.0F, "render mesh material fallback starts neutral for contrast");
    expect(mesh.material.saturationScale == 1.0F, "render mesh material fallback starts neutral for saturation");
    expect(mesh.materialBinding.materialIndex == 0U, "render mesh material binding starts on material slot zero");
    expect(!mesh.materialBinding.descriptorReady, "render mesh material binding starts without a descriptor");
    expect(!mesh.materialBinding.textureBound, "render mesh material binding starts without a texture");
    expect(mesh.materialBinding.fallbackOnly, "render mesh material binding starts in fallback-only mode");
    expect(mesh.layer == novacore::render::RenderMeshLayer::World, "render mesh starts in the world depth layer");
    mesh.layer = novacore::render::RenderMeshLayer::ViewModel;
    expect(mesh.layer == novacore::render::RenderMeshLayer::ViewModel, "render mesh can opt into isolated viewmodel depth");

    mesh.material = novacore::render::RenderMaterialFallback{
        1.35F,
        1.80F,
        1.10F,
        0.75F,
    };

    const auto valid = novacore::render::validateRenderMaterialFallback(mesh.material);
    expect(valid.valid(), "render material fallback accepts tuned values inside runtime limits");
    expect(valid.sanitized.rimScale == mesh.material.rimScale, "render material validation preserves legal rim scale");
    expect(valid.sanitized.specularScale == mesh.material.specularScale, "render material validation preserves legal specular scale");
    expect(valid.sanitized.contrastScale == mesh.material.contrastScale, "render material validation preserves legal contrast scale");
    expect(valid.sanitized.saturationScale == mesh.material.saturationScale, "render material validation preserves legal saturation scale");

    const auto invalid = novacore::render::validateRenderMaterialFallback({
        -2.0F,
        9.0F,
        0.01F,
        12.0F,
    });
    expect(!invalid.valid(), "render material fallback reports out-of-range values");
    expect(invalid.rimScaleClamped, "render material fallback clamps low rim scale");
    expect(invalid.specularScaleClamped, "render material fallback clamps high specular scale");
    expect(invalid.contrastScaleClamped, "render material fallback clamps low contrast scale");
    expect(invalid.saturationScaleClamped, "render material fallback clamps high saturation scale");
    expect(invalid.sanitized.rimScale == 0.0F, "render material fallback clamps rim to minimum");
    expect(invalid.sanitized.specularScale == 3.0F, "render material fallback clamps specular to maximum");
    expect(invalid.sanitized.contrastScale == 0.25F, "render material fallback clamps contrast to minimum");
    expect(invalid.sanitized.saturationScale == 2.5F, "render material fallback clamps saturation to maximum");
}

void testRenderSwapchainExtentStressValidation() {
    const auto stable = novacore::render::evaluateRenderSwapchainExtentStress(1280, 720, 1280, 720);
    expect(stable.currentValid, "swapchain extent stress accepts valid current extent");
    expect(stable.requestedValid, "swapchain extent stress accepts valid requested extent");
    expect(!stable.extentMismatch, "swapchain extent stress leaves matching extents stable");
    expect(!stable.shouldRecreate, "swapchain extent stress does not recreate matching extents");

    const auto resized = novacore::render::evaluateRenderSwapchainExtentStress(1280, 720, 1920, 1080);
    expect(resized.extentMismatch, "swapchain extent stress detects resized window extent");
    expect(resized.shouldRecreate, "swapchain extent stress requests recreate for mismatched extents");
    expect(resized.requestedWidth == 1920 && resized.requestedHeight == 1080, "swapchain extent stress preserves requested extent");

    const auto invalid = novacore::render::evaluateRenderSwapchainExtentStress(1280, 720, 0, 1080);
    expect(!invalid.requestedValid, "swapchain extent stress rejects zero requested dimensions");
    expect(!invalid.shouldRecreate, "swapchain extent stress ignores invalid requested extent");
}

void testPacketBitStream() {
    novacore::net::PacketWriter writer;
    writer.writeU8(7);
    writer.writeU16(513);
    writer.writeU32(0xAABBCCDDU);
    writer.writeU64(0x0102030405060708ULL);
    writer.writeFloat(12.5F);
    writer.writeBytes("ok");

    const auto bytes = writer.finish();
    novacore::net::PacketReader reader(bytes);

    std::uint8_t u8 = 0;
    std::uint16_t u16 = 0;
    std::uint32_t u32 = 0;
    std::uint64_t u64 = 0;
    float value = 0.0F;

    expect(reader.readU8(u8) && u8 == 7, "bitstream reads u8");
    expect(reader.readU16(u16) && u16 == 513, "bitstream reads u16 little endian");
    expect(reader.readU32(u32) && u32 == 0xAABBCCDDU, "bitstream reads u32");
    expect(reader.readU64(u64) && u64 == 0x0102030405060708ULL, "bitstream reads u64");
    expect(reader.readFloat(value) && std::abs(value - 12.5F) < 0.001F, "bitstream reads float");
    const auto text = reader.readBytes(2);
    expect(text.has_value() && *text == "ok", "bitstream reads bytes");
    expect(reader.consumed(), "bitstream consumes payload");
    expect(!reader.readU8(u8), "bitstream rejects overread");
}

void testHeadlessRelativeMouseFallback() {
    novacore::platform::Window window;
    expect(!window.relativeMouseMode(), "relative mouse starts disabled");
    expect(!window.setRelativeMouseMode(true), "headless relative mouse cannot enable without window");
    expect(!window.relativeMouseMode(), "headless relative mouse remains disabled");
}

void testInputActions() {
    novacore::platform::InputActionMap actionMap;
    novacore::platform::InputControl jumpKey{
        novacore::platform::InputControlKind::KeyboardKey,
        32,
    };

    actionMap.bind(novacore::platform::InputBinding{"jump", jumpKey, 1.0F, 0.5F});

    novacore::platform::InputSnapshot snapshot;
    snapshot.setButton(jumpKey, true, novacore::platform::InputDeviceKind::KeyboardMouse);
    actionMap.update(snapshot);

    const auto jump = actionMap.stateOrDefault("jump");
    expect(jump.down, "bound button drives action down state");
    expect(jump.pressed, "first down frame reports pressed");

    snapshot.beginFrame();
    actionMap.update(snapshot);
    expect(!actionMap.stateOrDefault("jump").pressed, "held button does not repeat pressed");

    snapshot.beginFrame();
    snapshot.setButton(jumpKey, false, novacore::platform::InputDeviceKind::KeyboardMouse);
    actionMap.update(snapshot);
    expect(actionMap.stateOrDefault("jump").released, "button release reports released");
}

void testInputShortTapAndPointerSnapshot() {
    novacore::platform::InputActionMap actionMap;
    novacore::platform::InputControl leftMouse{
        novacore::platform::InputControlKind::MouseButton,
        1,
    };
    actionMap.bind(novacore::platform::InputBinding{"primary", leftMouse, 1.0F, 0.5F});

    novacore::platform::InputSnapshot snapshot;
    snapshot.setPointerPosition({640.0F, 360.0F}, novacore::platform::InputDeviceKind::KeyboardMouse);
    snapshot.setButton(leftMouse, true, novacore::platform::InputDeviceKind::KeyboardMouse);
    snapshot.setButton(leftMouse, false, novacore::platform::InputDeviceKind::KeyboardMouse);
    actionMap.update(snapshot);

    const auto primary = actionMap.stateOrDefault("primary");
    expect(!primary.down, "short mouse tap ends frame released");
    expect(primary.pressed, "short mouse tap still reports pressed edge");
    expect(primary.released, "short mouse tap reports release edge");
    expect(snapshot.hasPointerPosition(), "input snapshot tracks pointer position");
    expect(snapshot.pointerPosition().x == 640.0F && snapshot.pointerPosition().y == 360.0F, "input snapshot preserves pointer coordinates");
}

void testTransientMouseAxis() {
    novacore::platform::InputControl mouseX{
        novacore::platform::InputControlKind::MouseAxis,
        0,
    };

    novacore::platform::InputSnapshot snapshot;
    snapshot.addAxisDelta(mouseX, 4.0F, novacore::platform::InputDeviceKind::KeyboardMouse);
    snapshot.addAxisDelta(mouseX, 2.0F, novacore::platform::InputDeviceKind::KeyboardMouse);
    expect(snapshot.axisValue(mouseX) == 6.0F, "mouse axis deltas accumulate in frame");

    snapshot.beginFrame();
    expect(snapshot.axisValue(mouseX) == 0.0F, "mouse axis resets between frames");
}

void testInputDeviceActivity() {
    novacore::platform::InputSystem input;

    expect(input.lastActiveDevice() == novacore::platform::InputDeviceKind::KeyboardMouse, "keyboard/mouse is default input device");
    input.noteControllerActivity();
    expect(input.lastActiveDevice() == novacore::platform::InputDeviceKind::Controller, "controller activity updates active device");
    input.noteKeyboardMouseActivity();
    expect(input.lastActiveDevice() == novacore::platform::InputDeviceKind::KeyboardMouse, "keyboard/mouse activity restores active device");
}

void testFileChangeTracker() {
    const auto path = std::filesystem::temp_directory_path() / "novacore_smoke_file.txt";
    {
        std::ofstream file(path);
        file << "first";
    }

    novacore::io::FileChangeTracker tracker;
    tracker.track(path);
    expect(tracker.trackedCount() == 1, "file tracker records tracked file");
    expect(tracker.pollChanges().empty(), "unchanged file does not emit change");

    {
        std::ofstream file(path, std::ios::app);
        file << "second";
    }

    expect(!tracker.pollChanges().empty(), "modified file emits change");
    std::filesystem::remove(path);
}

void testConfigDocument() {
    constexpr std::string_view json = R"({
        "movement": {
            "sprint_speed": 7.4,
            "enabled": true
        },
        "weapons": [
            { "id": "ar_01", "magazine_size": 30 }
        ]
    })";

    novacore::core::ConfigDocument document;
    const auto result = novacore::core::parseJsonConfig(json, document);

    expect(result.ok(), "json config parses successfully");
    expect(document.numberOr("movement.sprint_speed", 0.0) > 7.3, "nested number can be read");
    expect(document.boolOr("movement.enabled", false), "nested bool can be read");
    expect(document.stringOr("weapons.0.id", "") == "ar_01", "array object string can be read");
    expect(document.intOr("weapons.0.magazine_size", 0) == 30, "array object int can be read");
}

void testConfigRegistry() {
    const auto path = std::filesystem::temp_directory_path() / "novacore_smoke_config.json";
    {
        std::ofstream file(path);
        file << R"({ "value": 1 })";
    }

    novacore::core::ConfigRegistry registry;
    const auto initial = registry.watchJson("smoke", path);
    expect(initial.loaded, "registry loads watched json file");
    expect(registry.watchedCount() == 1, "registry tracks watched config");

    const auto* document = registry.find("smoke");
    expect(document != nullptr, "watched config is available");
    expect(document != nullptr && document->intOr("value", 0) == 1, "watched config value can be read");
    const auto now = std::chrono::steady_clock::now();
    expect(registry.pollReloadsIfDue(now).empty(), "unchanged config is quiet");

    {
        std::ofstream file(path);
        file << R"({ "value": 22 })";
    }

    expect(registry.pollReloadsIfDue(now + std::chrono::milliseconds(200)).empty(),
        "render loop can skip filesystem scans until the next poll");
    const auto events = registry.pollReloadsIfDue(now + std::chrono::milliseconds(250));
    expect(!events.empty(), "registry emits reload event after file change");
    document = registry.find("smoke");
    expect(document != nullptr && document->intOr("value", 0) == 22, "registry reload updates document");
    std::filesystem::remove(path);
}

void testAssetManifestAndRegistry() {
    const auto path = std::filesystem::temp_directory_path() / "novacore_smoke_assets.json";
    {
        std::ofstream file(path);
        file << R"({
            "manifest": {
                "name": "smoke_assets",
                "root": "assets"
            },
            "assets": [
                {
                    "id": "mesh_crate_01",
                    "kind": "mesh",
                    "source": "assets/source/blender/props/mesh_crate_01.blend",
                    "cooked": "assets/export/gltf/props/mesh_crate_01.glb",
                    "streamable": true,
                    "priority": 75,
                    "estimated_bytes": 4096,
                    "tags": ["prop", "smoke"],
                    "dependencies": ["mat_crate_01"]
                },
                {
                    "id": "mat_crate_01",
                    "kind": "material",
                    "source": "assets/materials/mat_crate_01.json",
                    "tags": ["material"]
                }
            ]
        })";
    }

    novacore::assets::AssetManifest manifest;
    const auto loadResult = novacore::assets::loadAssetManifestFromJson(path, manifest);
    expect(loadResult.ok(), "asset manifest loads from json");
    expect(manifest.name() == "smoke_assets", "asset manifest keeps name");
    expect(manifest.recordCount() == 2, "asset manifest keeps records");

    const auto* crate = manifest.find("mesh_crate_01");
    expect(crate != nullptr, "asset manifest finds mesh");
    expect(crate != nullptr && crate->kind == novacore::assets::AssetKind::Mesh, "asset kind parses");
    expect(crate != nullptr && crate->streamable, "asset streamable flag parses");
    expect(crate != nullptr && crate->dependencies.size() == 1, "asset dependencies parse");

    novacore::assets::AssetRegistry registry;
    registry.mountManifest(manifest);
    expect(registry.assetCount() == 2, "asset registry mounts manifest");
    expect(registry.contains("mat_crate_01"), "asset registry finds dependency asset");
    expect(registry.idsForTag("smoke").size() == 1, "asset registry filters by tag");
    expect(registry.streamableAssetIds().size() == 1, "asset registry filters streamable assets");

    std::filesystem::remove(path);
}

void testAssetStreamer() {
    novacore::assets::AssetStreamer streamer;
    streamer.request("low_priority", 1, 10);
    streamer.request("high_priority", 90, 11);
    streamer.request("low_priority", 20, 12);

    expect(streamer.pendingCount() == 2, "asset streamer coalesces duplicate requests");
    const auto selected = streamer.popBudgeted(1);
    expect(selected.size() == 1, "asset streamer respects request budget");
    expect(selected[0].id == "high_priority", "asset streamer pops highest priority first");
    expect(streamer.pendingCount() == 1, "asset streamer keeps unpopped requests");

    novacore::assets::AssetStreamingZone zone{};
    zone.name = "smoke_zone";
    zone.preloadAssets = {"zone_a", "zone_b"};
    streamer.requestZone(zone, 20);
    expect(streamer.pendingCount() == 3, "asset streamer accepts zone preloads");
}

void appendU32(std::string& bytes, std::uint32_t value) {
    bytes.push_back(static_cast<char>(value & 0xFFU));
    bytes.push_back(static_cast<char>((value >> 8U) & 0xFFU));
    bytes.push_back(static_cast<char>((value >> 16U) & 0xFFU));
    bytes.push_back(static_cast<char>((value >> 24U) & 0xFFU));
}

void appendU16(std::string& bytes, std::uint16_t value) {
    bytes.push_back(static_cast<char>(value & 0xFFU));
    bytes.push_back(static_cast<char>((value >> 8U) & 0xFFU));
}

void appendF32(std::string& bytes, float value) {
    char raw[sizeof(float)]{};
    std::memcpy(raw, &value, sizeof(float));
    bytes.append(raw, sizeof(float));
}

void appendPaddedChunk(std::string& bytes, std::string chunk, std::uint32_t chunkType, char padding) {
    while ((chunk.size() % 4U) != 0U) {
        chunk.push_back(padding);
    }
    appendU32(bytes, static_cast<std::uint32_t>(chunk.size()));
    appendU32(bytes, chunkType);
    bytes += chunk;
}

void writeTinyGlb(
    const std::filesystem::path& path,
    std::string nodesJson = R"([{ "mesh": 0 }])",
    std::string sceneNodesJson = "[0]") {
    constexpr std::uint32_t kGlbMagic = 0x46546C67U;
    constexpr std::uint32_t kGlbJsonChunk = 0x4E4F534AU;
    constexpr std::uint32_t kGlbBinaryChunk = 0x004E4942U;

    const std::string json = R"({
        "asset": { "version": "2.0" },
        "scene": 0,
        "scenes": [{ "nodes": )" + sceneNodesJson + R"( }],
        "nodes": )" + nodesJson + R"(,
        "meshes": [{ "primitives": [{ "attributes": { "POSITION": 0 }, "indices": 1, "material": 0 }] }],
        "materials": [{ "name": "mat_smoke" }],
        "buffers": [{ "byteLength": 42 }],
        "bufferViews": [
            { "buffer": 0, "byteOffset": 0, "byteLength": 36 },
            { "buffer": 0, "byteOffset": 36, "byteLength": 6 }
        ],
        "accessors": [
            { "bufferView": 0, "componentType": 5126, "count": 3, "type": "VEC3" },
            { "bufferView": 1, "componentType": 5123, "count": 3, "type": "SCALAR" }
        ]
    })";
    std::string bin;
    appendF32(bin, 0.0F);
    appendF32(bin, 0.0F);
    appendF32(bin, 0.0F);
    appendF32(bin, 1.0F);
    appendF32(bin, 0.0F);
    appendF32(bin, 0.0F);
    appendF32(bin, 0.0F);
    appendF32(bin, 1.0F);
    appendF32(bin, 0.0F);
    appendU16(bin, 0);
    appendU16(bin, 1);
    appendU16(bin, 2);

    std::string chunks;
    appendPaddedChunk(chunks, json, kGlbJsonChunk, ' ');
    appendPaddedChunk(chunks, bin, kGlbBinaryChunk, '\0');

    std::string glb;
    appendU32(glb, kGlbMagic);
    appendU32(glb, 2);
    appendU32(glb, static_cast<std::uint32_t>(12U + chunks.size()));
    glb += chunks;

    std::ofstream file(path, std::ios::binary);
    file.write(glb.data(), static_cast<std::streamsize>(glb.size()));
}

void testGltfMeshDataAppliesNodeTransforms() {
    const auto glbPath = std::filesystem::temp_directory_path() / "novacore_smoke_mesh_transformed.glb";
    writeTinyGlb(
        glbPath,
        R"([
            { "name": "socket_root", "translation": [2.0, 0.0, 0.0], "children": [1] },
            { "name": "socket_muzzle", "mesh": 0, "translation": [0.0, 3.0, 4.0], "scale": [2.0, 1.0, 1.0] }
        ])");

    novacore::assets::GltfMeshData meshData;
    const auto meshDataResult = novacore::assets::loadGltfMeshData(glbPath, meshData);
    expect(meshDataResult.ok(), "glb mesh data imports transformed node hierarchy");
    expect(meshData.primitiveCount() == 1, "transformed glb keeps one mesh primitive instance");
    expect(meshData.nodeMarkers.size() == 2U, "transformed glb exposes named node markers for runtime sockets");
    if (meshData.nodeMarkers.size() == 2U) {
        expect(meshData.nodeMarkers[0].worldPosition.x == 2.0F, "parent node marker keeps world translation");
        expect(meshData.nodeMarkers[1].name == "socket_muzzle", "child node marker keeps socket name");
        expect(meshData.nodeMarkers[1].meshIndex == 0, "mesh node marker records source mesh index");
    }
    expect(!meshData.primitives.empty() && meshData.primitives[0].positions.size() == 3, "transformed glb keeps positions");
    if (!meshData.primitives.empty() && meshData.primitives[0].positions.size() == 3) {
        const auto& positions = meshData.primitives[0].positions;
        expect(positions[0].x == 2.0F && positions[0].y == 3.0F && positions[0].z == 4.0F, "node hierarchy translates first vertex");
        expect(positions[1].x == 4.0F && positions[1].y == 3.0F && positions[1].z == 4.0F, "node hierarchy scales child mesh x");
        expect(positions[2].x == 2.0F && positions[2].y == 4.0F && positions[2].z == 4.0F, "node hierarchy preserves child mesh y");
    }

    std::filesystem::remove(glbPath);
}

void testGltfMeshAndMarkersShareNestedTransform() {
    const auto path = std::filesystem::temp_directory_path() / "novacore_nested_mesh_markers.glb";
    // Root TRS followed by a column-major child matrix. Socket and mesh must
    // receive the same hierarchy exactly once, including nonuniform scale.
    writeTinyGlb(path, R"([
        {"translation":[10,20,30],"rotation":[0,0.7071067812,0,0.7071067812],"scale":[2,3,4],"children":[1]},
        {"matrix":[1,0,0,0,0,1,0,0,0,0,1,0,1,2,3,1],"children":[2,3]},
        {"name":"weapon_mesh","mesh":0},
        {"name":"socket_muzzle","translation":[0,0,1]}
    ])");
    novacore::assets::GltfMeshData mesh{};
    const auto result = novacore::assets::loadGltfMeshData(path, mesh);
    expect(result.ok(), "nested cooked socket fixture imports");
    expect(mesh.primitives.size() == 1U && mesh.primitives.front().positions.size() == 3U, "nested fixture keeps its triangle");
    if (result.ok() && mesh.primitives.size() == 1U && mesh.primitives.front().positions.size() == 3U) {
        const auto near = [](novacore::math::Vec3 a, novacore::math::Vec3 b) {
            return (a - b).lengthSquared() < 0.000001F;
        };
        const auto& primitive = mesh.primitives.front();
        expect(primitive.nodeTransformBaked, "static weapon hierarchy is baked once");
        expect(near(primitive.positions.front(), {22.0F, 26.0F, 28.0F}), "parent TRS times child matrix transforms mesh origin");
        expect(near(primitive.positions[1], {22.0F, 26.0F, 26.0F}), "local X scales before parent yaw");
        const auto muzzle = std::ranges::find_if(mesh.nodeMarkers, [](const auto& marker) { return marker.name == "socket_muzzle"; });
        expect(muzzle != mesh.nodeMarkers.end(), "nested muzzle marker is retained");
        if (muzzle != mesh.nodeMarkers.end()) {
            expect(near(muzzle->worldPosition, {26.0F, 26.0F, 28.0F}), "socket uses the same asset-scene space as baked vertices");
            expect(near(muzzle->worldPosition - primitive.positions.front(), {4.0F, 0.0F, 0.0F}), "socket offset receives scale exactly once");
            expect(near(muzzle->worldForward, {1.0F, 0.0F, 0.0F}), "socket local +Z rotates with its parent and normalizes");
            expect(near(muzzle->worldUp, {0.0F, 1.0F, 0.0F}), "socket local +Y remains normalized up");
        }
    }
    std::filesystem::remove(path);
}

void testGltfMetadataAndMeshCatalog() {
    const auto path = std::filesystem::temp_directory_path() / "novacore_smoke_mesh.metadata.json";
    {
        std::ofstream file(path);
        file << R"({
            "id": "mesh_crate_01",
            "source": "assets/source/blender/props/mesh_crate_01.blend",
            "export": "assets/export/gltf/props/mesh_crate_01.glb",
            "category": "prop",
            "scale_meters": true,
            "runtime_up_axis": "Y",
            "gameplay_forward_axis": "+Z",
            "sockets": ["socket_root"],
            "collision": "col_mesh_crate_01",
            "lods": ["mesh_crate_01_lod0"],
            "license": "original_project_asset",
            "generated_by": "smoke"
        })";
    }

    novacore::assets::AssetRecord meshRecord{};
    meshRecord.id = "mesh_crate_01";
    meshRecord.kind = novacore::assets::AssetKind::Mesh;
    meshRecord.sourcePath = "assets/source/blender/props/mesh_crate_01.blend";
    meshRecord.cookedPath = "assets/export/gltf/props/mesh_crate_01.glb";
    meshRecord.estimatedBytes = 4096;
    meshRecord.tags = {"prop", "smoke"};

    novacore::assets::GltfAssetMetadata metadata;
    const auto metadataResult = novacore::assets::loadGltfAssetMetadataFromJson(path, metadata);
    expect(metadataResult.ok(), "glTF metadata loads from json");
    expect(metadata.id == meshRecord.id, "glTF metadata keeps asset id");
    expect(metadata.sockets.size() == 1, "glTF metadata parses sockets");
    expect(novacore::assets::metadataPathForCookedAsset(meshRecord).generic_string() ==
               "assets/export/gltf/props/mesh_crate_01.metadata.json",
           "metadata path is derived from cooked glTF path");
    expect(novacore::assets::validateGltfAssetMetadata(meshRecord, metadata).empty(), "glTF metadata validates against record");

    novacore::core::ConfigDocument source;
    source.set("id", metadata.id);
    source.set("export", metadata.exportPath.generic_string());
    source.set("source", metadata.sourcePath.generic_string());
    source.set("scale_meters", "true");
    source.set("runtime_up_axis", "Y");
    source.set("gameplay_forward_axis", "+Z");
    const auto accepted = [&] {
        novacore::assets::GltfAssetMetadata asset;
        return novacore::assets::parseGltfAssetMetadata(source, asset).ok() &&
               novacore::assets::validateGltfAssetMetadata(meshRecord, asset).empty();
    };
    source.set("license", "original_project_asset + CC BY 4.0");
    expect(!accepted(), "a composite mesh needs attribution and source metadata");
    source.set("attribution", "Crate by Example Studio");
    source.set("external_assets.0", "https://example.org/crate");
    source.set("license_url", "https://creativecommons.org/licenses/by/4.0/");
    expect(!accepted(), "the sidecar must say how the source was changed");
    source.set("modifications", "Reworked UVs");
    expect(accepted(), "a credited composite mesh validates");
    source.set("license", "CC BY 4.0");
    source.set("modifications", "none");
    expect(accepted(), "an unmodified attributed source mesh validates");
    const auto credited = source;
    for (const auto* field : {"attribution", "modifications"}) {
        for (const auto* scalar : {"null", "true", "3.7e2"}) {
            novacore::core::ConfigDocument invalid;
            const auto json = std::string{"{\""} + field + "\":" + scalar + "}";
            expect(novacore::core::parseJsonConfig(json, invalid).ok(), "parse a JSON scalar in a credit field");
            source.set(field, invalid.stringOr(field, ""));
            expect(!accepted(), "credit fields reject flattened JSON scalars");
            source = credited;
        }
    }
    source.set("external_assets.0", "https://:443");
    expect(!accepted(), "the credit link cannot have an empty host");
    source = credited;
    source.set("license_url", "https://creativecommons.org/licenses/by-nc/4.0/");
    expect(!accepted(), "a different license link fails closed");
    source.set("license_url", "https://creativecommons.org/licenses/by/4.0/");
    source.set("external_assets.0", "   ");
    expect(!accepted(), "a source URL is required");
    source.set("external_assets.0", "https://example.org/crate");
    source.set("attribution", "   ");
    expect(!accepted(), "whitespace is not an attribution");
    source.set("attribution", "Crate by Example Studio");
    source.set("license", "unverified");
    expect(!accepted(), "the license allowlist still rejects unknown values");

    const auto glbPath = std::filesystem::temp_directory_path() / "novacore_smoke_mesh.glb";
    writeTinyGlb(glbPath);

    novacore::assets::GltfSceneInfo sceneInfo;
    const auto sceneInfoResult = novacore::assets::loadGltfSceneInfo(glbPath, sceneInfo);
    expect(sceneInfoResult.ok(), "glb scene info loads");
    expect(sceneInfo.container == novacore::assets::GltfContainerKind::BinaryGlb, "glb scene info records container kind");
    expect(sceneInfo.meshCount == 1, "glb scene info counts meshes");
    expect(sceneInfo.nodeCount == 1, "glb scene info counts nodes");
    expect(sceneInfo.materialCount == 1, "glb scene info counts materials");
    expect(sceneInfo.accessorCount == 2, "glb scene info counts accessors");
    expect(sceneInfo.bufferViewCount == 2, "glb scene info counts buffer views");
    expect(sceneInfo.binaryBytes == 44, "glb scene info records padded binary chunk bytes");

    novacore::assets::GltfMeshData meshData;
    const auto meshDataResult = novacore::assets::loadGltfMeshData(glbPath, meshData);
    expect(meshDataResult.ok(), "glb mesh data imports");
    expect(meshData.primitiveCount() == 1, "glb mesh data counts primitives");
    expect(meshData.vertexCount() == 3, "glb mesh data counts vertices");
    expect(meshData.indexCount() == 3, "glb mesh data counts indices");
    expect(
        !meshData.primitives.empty() && meshData.primitives[0].positions.size() > 1 &&
            meshData.primitives[0].positions[1].x == 1.0F,
        "glb mesh data reads position floats");
    expect(
        !meshData.primitives.empty() && meshData.primitives[0].indices.size() > 2 &&
            meshData.primitives[0].indices[2] == 2,
        "glb mesh data reads unsigned short indices");

    novacore::render::MeshCatalog meshes;
    const auto meshHandle = meshes.registerImportedGltfAsset(meshRecord, metadata, meshData);
    expect(meshHandle.isValid(), "mesh catalog creates mesh handle");
    expect(meshes.meshCount() == 1, "mesh catalog counts registered mesh");
    const auto* mesh = meshes.find(meshHandle);
    expect(mesh != nullptr && mesh->assetId == meshRecord.id, "mesh handle resolves to asset source");
    expect(mesh != nullptr && mesh->metadata.has_value(), "mesh source keeps metadata");
    expect(mesh != nullptr && mesh->sceneInfo.has_value(), "mesh source keeps glb scene info");
    expect(mesh != nullptr && mesh->meshData.has_value(), "mesh source keeps glb mesh data");
    expect(meshes.findByAssetId(meshRecord.id) == mesh, "mesh catalog resolves by asset id");

    novacore::assets::AssetRecord sceneRecord{};
    sceneRecord.id = "scene_arena_01";
    sceneRecord.kind = novacore::assets::AssetKind::Scene;
    sceneRecord.cookedPath = "assets/export/gltf/environments/scene_arena_01.glb";
    expect(meshes.registerAsset(sceneRecord).isValid(), "mesh catalog accepts glTF scene records");

    novacore::assets::AssetRecord materialRecord{};
    materialRecord.id = "mat_crate_01";
    materialRecord.kind = novacore::assets::AssetKind::Material;
    materialRecord.cookedPath = "assets/materials/mat_crate_01.json";
    expect(!novacore::render::isRenderableAssetRecord(materialRecord), "material is not renderable as mesh");
    expect(!meshes.registerAsset(materialRecord).isValid(), "mesh catalog rejects non-renderable records");

    auto shared = meshes.sharedMeshData(meshRecord.id);
    expect(shared && mesh && mesh->meshData && shared.get() == &*mesh->meshData,
        "renderer input aliases the exact import after catalog growth");
    expect(!meshes.sharedMeshData(sceneRecord.id) && !meshes.sharedMeshData("absent"),
        "metadata-only and missing assets have no shared geometry");
    novacore::render::Renderer renderer;
    expect(!renderer.registerSharedStaticMesh("empty", {}).isValid(), "shared static registration rejects null");
    const auto resource = renderer.registerSharedStaticMesh(meshRecord.id, shared);
    const std::weak_ptr<const novacore::assets::GltfMeshData> lifetime(shared);
    const auto sharedBytes = renderer.meshResourceStats().sharedStaticGeometryBytes;
    expect(resource.isValid() && sharedBytes == 3 * (sizeof(novacore::math::Vec3) + sizeof(std::uint32_t)),
        "single position/index triangle reports its shared CPU payload in bytes");
    expect(renderer.registerMeshResource(meshRecord.id, meshData) == resource &&
        renderer.meshResourceStats().sharedStaticGeometryBytes == sharedBytes,
        "duplicate registration keeps initial storage and accounts for geometry once");
    expect(!renderer.updateMeshResourceVertices(resource, meshData), "shared catalog mesh rejects animated updates");
    const auto actor = renderer.registerSharedMeshResource("observer", shared,
        novacore::render::MeshResourceUsage::DynamicVertices);
    expect(actor.isValid() && actor != resource && renderer.updateMeshResourceVertices(actor, meshData) &&
        renderer.meshResourceStats().sharedStaticGeometryBytes == sharedBytes,
        "an actor can animate its own handle over the same immutable bind mesh");
    renderer.releaseMeshResource(actor);
    shared.reset();
    meshes.clear();
    const auto replacement = meshes.registerAsset(sceneRecord);
    expect(replacement.index == meshHandle.index && meshes.find(meshHandle) == nullptr,
        "a stale import handle cannot resolve to a replacement after clear");
    {
        const auto retained = lifetime.lock();
        expect(retained && retained->indexCount() == 3 && renderer.meshResourceStats().totalVertices == 3,
            "renderer retains original CPU vertices after catalog clear");
    }
    renderer.releaseMeshResource(resource);
    expect(lifetime.expired() && renderer.meshResourceStats().sharedStaticGeometryBytes == 0,
        "releasing the renderer drops its last CPU geometry reference and byte count");

    std::filesystem::remove(path);
    std::filesystem::remove(glbPath);
}

novacore::assets::GltfMeshData makeSmokeMeshData(std::string_view pathSuffix) {
    novacore::assets::GltfPrimitiveData primitive{};
    primitive.meshIndex = 0;
    primitive.primitiveIndex = 0;
    primitive.materialIndex = 0;
    primitive.positions = {
        {-0.5F, 0.0F, 0.0F},
        {0.5F, 0.0F, 0.0F},
        {0.0F, 1.0F, 0.0F},
    };
    primitive.normals = {
        {0.0F, 0.0F, 1.0F},
        {0.0F, 0.0F, 1.0F},
        {0.0F, 0.0F, 1.0F},
    };
    primitive.texcoords = {
        {0.0F, 0.0F},
        {1.0F, 0.0F},
        {0.5F, 1.0F},
    };
    primitive.indices = {0, 1, 2};

    novacore::assets::GltfMeshData meshData{};
    meshData.path = std::filesystem::path("assets/export/gltf/smoke") / pathSuffix;
    meshData.sceneInfo.path = meshData.path;
    meshData.sceneInfo.container = novacore::assets::GltfContainerKind::BinaryGlb;
    meshData.sceneInfo.meshCount = 1;
    meshData.sceneInfo.nodeCount = 1;
    meshData.sceneInfo.materialCount = 1;
    meshData.sceneInfo.accessorCount = 3;
    meshData.sceneInfo.bufferViewCount = 3;
    meshData.primitives.push_back(std::move(primitive));
    return meshData;
}

void testGpuMeshResidencyTransitions() {
    using namespace novacore::render::detail;
    GpuMeshResidency inventory;
    constexpr GpuMeshShape dynamic{2, 37, 48, true};
    constexpr GpuMeshShape fixed{1, 9, 21, false};
    inventory.queued(false);
    inventory.queued(false);
    inventory.uploaded(dynamic);
    inventory.uploadFailed();
    auto stats = inventory.stats();
    expect(stats.pendingUploadResources == 0 && stats.failedResources == 1 && stats.residentResources == 1,
           "mesh upload failure removes just its pending entry");
    expect(stats.dynamicVertexResources == 1 && stats.totalPrimitives == 2 &&
           stats.totalVertices == 37 && stats.totalIndices == 48,
           "only resident mesh geometry contributes to GPU totals");
    inventory.queued(true);
    expect(inventory.stats().failedResources == 0 && inventory.stats().pendingUploadResources == 1,
           "retry replaces a failed entry with a pending entry");
    inventory.removed(GpuMeshState::PendingUpload, {});
    expect(inventory.stats().pendingUploadResources == 0, "cancellation removes the retried pending upload");
    inventory.queued(false);
    inventory.uploaded(fixed);
    inventory.removed(GpuMeshState::Resident, dynamic);
    stats = inventory.stats();
    expect(stats.residentResources == 1 && stats.dynamicVertexResources == 0 && stats.totalPrimitives == 1 &&
           stats.totalVertices == 9 && stats.totalIndices == 21,
           "retirement drops just the removed mesh while the deferred queue still owns its buffers");
    inventory.queued(false);
    inventory.uploadFailed();
    inventory.removed(GpuMeshState::Failed, {});
    expect(inventory.stats().failedResources == 0, "removing a failed entry leaves resident geometry intact");
    inventory = {};
    stats = inventory.stats();
    expect(stats.residentResources == 0 && stats.failedResources == 0 && stats.pendingUploadResources == 0 &&
           stats.totalPrimitives == 0 && stats.totalVertices == 0 && stats.totalIndices == 0,
           "renderer teardown clears every GPU inventory count");
}

void testWorldMeshDrawReuse() {
    using namespace novacore;
    const world::WorldObject placed{"arch", "Arch", {4, 5, 6}, world::WorldMeshInstance{
        "long-stone-arcade-with-three-openings", {15, 75, 35}, {-2, 4, 1}}};
    render::RenderMesh3D slot;
    slot.mesh = {11, 12};
    slot.assetId = "previous-camera-attachment-with-another-identifier";
    slot.castsShadow = slot.receivesShadow = false;
    slot.skyPanorama = true;
    slot.surfaceRippleSeconds = 13;
    slot.geometryLodHeightMeters = 47;
    slot.materialBinding.descriptorReady = true;
    slot.color = {0, 0, 0, 0};
    expect(!render::writeWorldMeshDraw(slot, placed, {}) &&
           !render::writeWorldMeshDraw(slot, world::WorldObject{}, {1, 1}) &&
           slot.mesh.index == 11 && slot.skyPanorama && slot.surfaceRippleSeconds == 13,
           "invalid input does not consume an existing draw slot");
    expect(render::writeWorldMeshDraw(slot, placed, {0, 4}) && slot.mesh == render::MeshResourceHandle{0, 4}
           && slot.assetId == "long-stone-arcade-with-three-openings" && slot.position.y == 5
           && slot.scale.x == -2 && slot.scale.y == 4 && slot.pitchDegrees == 15
           && slot.yawDegrees == 75 && slot.rollDegrees == 35 && slot.castsShadow && slot.receivesShadow
           && !slot.skyPanorama && slot.surfaceRippleSeconds == -1 && slot.geometryLodHeightMeters == 0
           && slot.geometryLodFromBounds && !slot.materialBinding.descriptorReady && slot.color[3] == 1,
           "reusing a draw retains no previous handle, material, animation, LOD or shadow policy");
    expect(render::writeWorldMeshDraw(slot, placed, {0, 5}) && slot.mesh.generation == 5,
           "a changed resource generation is honored even with the same asset id");
}

void testProjectedMeshLod() {
    using enum novacore::render::detail::GeometryLod;
    using novacore::render::detail::geometryLodForCoverage;
    using namespace novacore::render::detail;
    const novacore::world::WorldObject placed{"portal", "Portal", {}, novacore::world::WorldMeshInstance{"portal-asset"}};
    const auto draw = novacore::render::worldMeshDraw(placed, {0, 1});
    expect(draw && draw->geometryLodFromBounds && !novacore::render::RenderMesh3D{}.geometryLodFromBounds,
           "authored placements share bounds-based LOD while arbitrary draws retain their policy");
    const CameraBounds local{{0, 2, 0}, {0.5F, 1, 0.25F}, true};
    auto model = identity();
    model.at(0, 3) = 100;
    model.at(1, 1) = -2;
    const auto clipAt = [&](float x, float depth) {
        novacore::render::RenderCamera3D camera{};
        camera.position = {x, -4, depth};
        camera.yawDegrees = 180.0F;
        camera.verticalFovDegrees = 90.0F;
        return multiply(cameraViewProjection(camera, 2560, 1440), model);
    };
    expect(geometryLodForScreenBounds(local, clipAt(100, 0), 2560, 1440) == Full &&
           geometryLodForScreenBounds(local, clipAt(100, 24), 2560, 1440) == Full &&
           geometryLodForScreenBounds(local, clipAt(100, 33), 2560, 1440) == Medium &&
           geometryLodForScreenBounds(local, clipAt(100, 60), 2560, 1440) == Far,
           "mirrored, offset authored mesh selects all tiers around its transformed center");
    expect(geometryLodForScreenBounds({}, clipAt(100, 45), 2560, 1440) == Full &&
           geometryLodForShadowBounds(local, model, {1,-2,1}, {100,-4,24}, 720) == Medium,
           "unknown bounds retain detail and shadow tiers use their own thresholds");
    const CameraBounds sign{{0,2,0}, {1,0.2F,0.05F}, true};
    expect(geometryLodForScreenBounds(sign, clipAt(100, 15), 2560, 1440) == Medium &&
           geometryLodForScreenBounds(sign, clipAt(80, 15), 2560, 1440) == Medium &&
           geometryLodForScreenBounds(sign, clipAt(80, 15), 1280, 720) == Far,
           "a 96 pixel wide sign retains its tier at the edge until the viewport shrinks");
    const CameraBounds beam{{0,2,0}, {0.3F,0.15F,5}, true};
    expect(geometryLodForScreenBounds(beam, clipAt(100, 20), 2560, 1440) == Far &&
           geometryLodForScreenBounds(beam, clipAt(90, 20), 2560, 1440) == Full &&
           geometryLodForShadowBounds(beam, model, {1,-2,1}, {100,-4,20}, 720) == Full,
           "long beams simplify end-on but perspective reveals their length off-axis and casters stay radial");
    auto invalidClip = clipAt(100, 45);
    invalidClip.at(1,2) = std::numeric_limits<float>::quiet_NaN();
    expect(geometryLodForScreenBounds(beam, clipAt(100, 4), 2560, 1440) == Full &&
           geometryLodForScreenBounds(beam, clipAt(100, 45), 0, 1440) == Full &&
           geometryLodForScreenBounds(beam, invalidClip, 2560, 1440) == Full,
           "bounds crossing the eye plane and invalid projection inputs retain full detail");
    const CameraBounds smallProp{{0,2,0}, {0.25F,0.12F,0.20F}, true};
    expect(geometryLodForScreenBounds(smallProp, clipAt(100, 5.1F), 1920, 1080) == Full &&
           geometryLodForScreenBounds(smallProp, clipAt(100, 5.3F), 1920, 1080) == Medium &&
           geometryLodForScreenBounds(smallProp, clipAt(100, 8.0F), 1920, 1080) == Far &&
           geometryLodForScreenBounds(smallProp, clipAt(100, -5.0F), 1920, 1080) == Far,
           "small props retain detail within five metres of view depth, then simplify and skip the near tier behind the eye");
    novacore::render::RenderCamera3D offsetCamera{};
    offsetCamera.position = {80,-4,15};
    offsetCamera.yawDegrees = 180.0F;
    offsetCamera.verticalFovDegrees = 90.0F;
    const auto fullClip = multiply(cameraViewProjection(offsetCamera, 1920, 1080), model);
    auto scaledClip = multiply(cameraViewProjection(offsetCamera, 1536, 864), model);
    // One subpixel translation in clip space matches temporal jitter.
    for (std::size_t column = 0; column < 4; ++column) {
        scaledClip.at(0,column) += 0.0002F * scaledClip.at(3,column);
        scaledClip.at(1,column) -= 0.0003F * scaledClip.at(3,column);
    }
    expect(geometryLodForScreenBounds(sign, fullClip, 1920, 1080) == Medium &&
           geometryLodForScreenBounds(sign, scaledClip, 1920, 1080) == Medium,
           "internal resolution scaling and temporal jitter preserve tiers at the edge for the same display coverage");
    expect(geometryLodForCoverage({0, 0, 4}, 1.8F, 720.0F, false) == Full &&
           geometryLodForCoverage({0, 0, 4}, 1.8F, 720.0F, true) == Full,
           "close actors keep full detail in both passes");
    expect(geometryLodForCoverage({0, 0, 7}, 1.8F, 720.0F, false) == Full &&
           geometryLodForCoverage({0, 0, 7}, 1.8F, 720.0F, true) == Medium,
           "small shadows simplify independently before the lit character");
    expect(geometryLodForCoverage({0, 0, 12}, 1.8F, 720.0F, false) == Medium &&
           geometryLodForCoverage({0, 0, 20}, 1.8F, 720.0F, false) == Far,
           "medium and distant character tiers follow their screen coverage");
    expect(geometryLodForCoverage({0, 0, -7}, 1.8F, 720.0F, true) ==
           geometryLodForCoverage({0, 0, 7}, 1.8F, 720.0F, true),
           "off-camera casters keep the corresponding radial shadow tier");
    expect(geometryLodForCoverage({0, 0, 20}, 1.8F, 1'440.0F, false) == Medium &&
           geometryLodForCoverage({0, 0, 20}, 0.0F, 720.0F, false) == Full,
           "zoom or resolution retains visible detail and geometry LOD is opt-in");
}

void testRendererMeshResourceRegistry() {
    novacore::render::Renderer renderer;

    const auto initialFrameStats = renderer.backendFrameStats();
    expect(!initialFrameStats.swapchainReady, "renderer backend frame stats start with no swapchain");
    expect(initialFrameStats.submittedFrames == 0, "renderer backend frame stats start with zero submitted frames");
    novacore::render::RenderFrameInfo timingFrame{};
    expect(!timingFrame.cpuTimingEnabled, "CPU frame timing is opt-in");
    timingFrame.cpuTimingEnabled = true;
    renderer.beginFrame(timingFrame);
    renderer.endFrame();
    const auto noBackendCpuTiming = renderer.backendFrameStats().cpuTimings;
    expect(!noBackendCpuTiming.measured && noBackendCpuTiming.attemptedFrame == 0 &&
           noBackendCpuTiming.submittedFrame == 0 && noBackendCpuTiming.backendMs == 0,
           "profiling with no active Vulkan backend supplies no fabricated CPU measurement");
    expect(!renderer.supportsGpuSkinning() && !renderer.updateSkinnedMeshResource({}, 0, {}),
           "renderers without Vulkan compute leave palette updates to the CPU fallback");
    expect(initialFrameStats.swapchainRecreateCount == 0, "renderer backend frame stats start with zero recreates");
    expect(initialFrameStats.swapchainExtentMismatchCount == 0, "renderer backend frame stats start with zero extent mismatches");
    expect(initialFrameStats.debugObjectNameCount == 0, "renderer backend frame stats start with zero debug object names");
    expect(initialFrameStats.debugRegionCount == 0, "renderer backend frame stats start with zero debug regions");
    expect(initialFrameStats.pipelineCreateAttemptCount == 0, "renderer backend frame stats start with zero pipeline attempts");
    expect(initialFrameStats.pipelineCreateSuccessCount == 0, "renderer backend frame stats start with zero pipeline successes");
    expect(initialFrameStats.pipelineCreateFailureCount == 0, "renderer backend frame stats start with zero pipeline failures");
    expect(initialFrameStats.pipelineCreateSkippedCount == 0, "renderer backend frame stats start with zero skipped pipelines");
    expect(initialFrameStats.requestedSwapchainWidth == 0, "renderer backend frame stats start with no requested swapchain width");
    expect(initialFrameStats.requestedSwapchainHeight == 0, "renderer backend frame stats start with no requested swapchain height");
    expect(initialFrameStats.lastUiRectCount == 0, "renderer backend frame stats start with zero UI rects");
    expect(initialFrameStats.lastUiLineCount == 0, "renderer backend frame stats start with zero UI lines");
    expect(initialFrameStats.lastUiTextCount == 0, "renderer backend frame stats start with zero UI text");
    expect(!initialFrameStats.debugLabelsAvailable, "renderer backend frame stats start with debug labels unavailable");

    auto triangle = makeSmokeMeshData("triangle.glb");
    const auto invalid = renderer.registerMeshResource("bad_empty_mesh", novacore::assets::GltfMeshData{});
    expect(!invalid.isValid(), "renderer mesh resources reject empty mesh data");

    const auto first = renderer.registerMeshResource("smoke_triangle", triangle);
    expect(first.isValid(), "renderer mesh resource creates a valid handle");
    expect(renderer.findMeshResource("smoke_triangle") == first, "renderer mesh resource resolves by asset id");

    auto stats = renderer.meshResourceStats();
    expect(stats.registeredResources == 1, "mesh resource stats count registered resource");
    expect(stats.totalPrimitives == 1, "mesh resource stats count primitives");
    expect(stats.totalVertices == 3, "mesh resource stats count vertices");
    expect(stats.totalIndices == 3, "mesh resource stats count indices");
    expect(stats.gpuUploadAttemptCount == 0, "mesh resource stats start with zero GPU upload attempts");
    expect(stats.gpuUploadSuccessCount == 0, "mesh resource stats start with zero GPU upload successes");
    expect(stats.gpuUploadFailureCount == 0, "mesh resource stats start with zero GPU upload failures");
    expect(stats.gpuUploadQueueProcessedCount == 0, "mesh resource stats start with zero processed GPU uploads");
    expect(stats.gpuUploadRetireCount == 0, "mesh resource stats start with zero retired GPU uploads");
    expect(stats.gpuUploadDestroyedCount == 0, "mesh resource stats start with zero destroyed GPU uploads");
    expect(stats.pendingUploadResources == 0, "mesh resource stats are CPU-only before renderer create");
    expect(stats.residentResources == 0, "mesh resource stats have no resident GPU resources before renderer create");

    const auto duplicate = renderer.registerMeshResource("smoke_triangle", triangle);
    expect(duplicate == first, "duplicate mesh resource registration returns existing handle");
    stats = renderer.meshResourceStats();
    expect(stats.registeredResources == 1, "duplicate mesh resource registration does not grow registry");

    auto secondMesh = makeSmokeMeshData("second.glb");
    secondMesh.primitives.front().positions.push_back({0.0F, -1.0F, 0.0F});
    secondMesh.primitives.front().normals.push_back({0.0F, 0.0F, 1.0F});
    secondMesh.primitives.front().texcoords.push_back({0.5F, -1.0F});
    secondMesh.primitives.front().indices = {0, 1, 2, 0, 2, 3};
    const auto second = renderer.registerMeshResource("smoke_quad", secondMesh);
    expect(second.isValid(), "renderer mesh resource accepts second mesh");
    expect(second != first, "renderer mesh resource handles are unique per asset");

    stats = renderer.meshResourceStats();
    expect(stats.registeredResources == 2, "mesh resource stats count two registered resources");
    expect(stats.totalPrimitives == 2, "mesh resource stats aggregate primitive counts");
    expect(stats.totalVertices == 7, "mesh resource stats aggregate vertex counts");
    expect(stats.totalIndices == 9, "mesh resource stats aggregate index counts");

    expect(!renderer.meshUploadFailed(first), "registered CPU mesh has no GPU upload error");
    renderer.releaseMeshResource(first);
    expect(!renderer.meshUploadFailed(first) && !renderer.meshUploadFailed({}),
        "retired and invalid handles cannot report another scene's upload error");
    expect(!renderer.findMeshResource("smoke_triangle").isValid(), "released mesh resource no longer resolves by asset id");
    expect(renderer.findMeshResource("smoke_quad") == second, "unreleased mesh resource survives neighbor release");

    stats = renderer.meshResourceStats();
    expect(stats.registeredResources == 1, "mesh resource stats drop released resource");
    expect(stats.totalVertices == 4, "mesh resource stats keep remaining vertex count");
    expect(stats.totalIndices == 6, "mesh resource stats keep remaining index count");

    const auto reused = renderer.registerMeshResource("smoke_triangle_reloaded", triangle);
    expect(reused.isValid(), "mesh resource can reuse a released slot");
    expect(reused.index == first.index, "mesh resource registry reuses freed slot indices");
    expect(reused.generation != first.generation, "mesh resource registry bumps generation on reused slot");
    expect(renderer.findMeshResource("smoke_triangle_reloaded") == reused, "reloaded mesh resolves by new asset id");

    renderer.releaseMeshResource(second);
    renderer.releaseMeshResource(reused);
    stats = renderer.meshResourceStats();
    expect(stats.registeredResources == 0, "mesh resource registry releases all resources cleanly");
    expect(stats.totalVertices == 0, "mesh resource registry clears vertex stats after full release");
    expect(stats.totalIndices == 0, "mesh resource registry clears index stats after full release");

    const auto dynamic = renderer.registerMeshResource(
        "animated_triangle",
        triangle,
        novacore::render::MeshResourceUsage::DynamicVertices);
    expect(dynamic.isValid(), "dynamic vertex mesh resource creates a valid handle");
    stats = renderer.meshResourceStats();
    expect(stats.dynamicVertexResources == 1, "mesh resource stats report dynamic vertex resources");

    auto animatedTriangle = triangle;
    animatedTriangle.primitives.front().positions.front().y = 0.25F;
    expect(
        renderer.updateMeshResourceVertices(dynamic, animatedTriangle),
        "dynamic mesh accepts compatible animated vertex data");
    animatedTriangle.primitives.front().positions.push_back({0.0F, 0.0F, 0.0F});
    expect(
        !renderer.updateMeshResourceVertices(dynamic, animatedTriangle),
        "dynamic mesh rejects vertex-count changes that would invalidate GPU buffers");
    expect(
        !renderer.updateMeshResourceVertices({}, triangle),
        "dynamic mesh update rejects invalid handles");
    renderer.releaseMeshResource(dynamic);
}

void testSwapchainPresentSemaphores() {
    novacore::render::detail::SwapchainPresentSemaphores<std::uint32_t> present;
    std::uint32_t next = 1;
    const auto create = [&] { return next++; };
    std::vector<std::uint32_t> destroyed;
    const auto destroy = [&](std::uint32_t handle) { destroyed.push_back(handle); };
    expect(!present.create(0, create, destroy) && next == 1,
           "a swapchain without enumerated images allocates no present semaphores");
    if (!present.create(3, create, destroy)) {
        expect(false, "a three-image swapchain creates a semaphore for each image");
        return;
    }
    // Graphics slots alternate 0, 1, 0, 1, independently of image acquisition.
    expect(present.forImage(2) == 3 && present.forImage(0) == 1 && present.forImage(1) == 2 &&
               present.forImage(2) == 3,
           "present semaphore reuse follows the acquired image instead of the graphics slot");
    present.clear(destroy);
    expect(destroyed == std::vector<std::uint32_t>{1, 2, 3},
           "resize retires every semaphore belonging to the old swapchain");

    unsigned attempts = 0;
    const auto failThird = [&]() -> std::uint32_t { return ++attempts == 3 ? 0 : create(); };
    expect(!present.create(4, failThird, destroy) && attempts == 3 &&
               destroyed == std::vector<std::uint32_t>{1, 2, 3, 4, 5},
           "partial creation frees only the semaphores that were successfully created");
    present.clear(destroy);
    expect(destroyed.size() == 5, "cleanup after a rolled-back create avoids duplicate destruction");
    if (!present.create(4, create, destroy)) {
        expect(false, "a replacement swapchain may enumerate a different image count");
        return;
    }
    expect(present.forImage(0) == 6 && present.forImage(3) == 9,
           "a replacement swapchain has new semaphores and its own image count");
    present.clear(destroy);
    present.clear(destroy);
    expect(destroyed == std::vector<std::uint32_t>{1, 2, 3, 4, 5, 6, 7, 8, 9},
           "shutdown releases all replacement semaphores exactly once");
}

void testMappedDynamicVertexCopies() {
    using novacore::render::detail::copyMappedDynamicVertices;
    const std::array<float, 10> vertex{1, 2, 3, 0, 1, 0, .25F, .5F, .75F, 1};
    const auto packed = std::as_bytes(std::span{vertex});
    std::array<std::byte, sizeof(vertex) + 4> safeSlot{};
    safeSlot.fill(std::byte{0xcd});
    auto otherSlot = safeSlot;
    expect(copyMappedDynamicVertices(safeSlot.data(), safeSlot.size(), packed), "valid mapped slot receives a pose");
    expect(std::memcmp(safeSlot.data(), vertex.data(), sizeof(vertex)) == 0 &&
               safeSlot.back() == std::byte{0xcd} && otherSlot.front() == std::byte{0xcd},
           "copy preserves exact vertex bytes, spare capacity and the untouched slot");
    const auto previous = safeSlot;
    expect(!copyMappedDynamicVertices(safeSlot.data(), sizeof(vertex) - 1, packed) &&
               !copyMappedDynamicVertices(nullptr, safeSlot.size(), packed) &&
               !copyMappedDynamicVertices(safeSlot.data(), safeSlot.size(), {}) && safeSlot == previous,
           "undersized, missing and empty mapped copies leave slot memory intact");
}

void testDynamicMeshPoseReachesEveryFrameSlot() {
    using namespace novacore::render;
    using namespace novacore::render::detail;
    std::vector<PendingDynamicMeshUpdate> pending;
    std::array<PendingDynamicPrimitiveUpdate, kDynamicMeshFrameCount> buffers;
    std::array<int, kDynamicMeshFrameCount> uploads{};
    bool resident = true;
    bool writeSucceeds = true;
    const MeshResourceHandle first{3U, 1U};
    const auto queue = [&](float pose, MeshResourceHandle handle) {
        PendingDynamicMeshUpdate update;
        update.handle = handle;
        update.primitives.push_back({{{pose, 2.0F, 3.0F}}, {{0.0F, pose, 0.0F}}});
        queuePendingDynamicMeshUpdate(pending, std::move(update));
    };
    const auto upload = [&](const PendingDynamicMeshUpdate& update, std::size_t safeSlot) {
        if (!resident || !writeSucceeds) { return DynamicMeshUploadResult::Retry; }
        buffers[safeSlot] = update.primitives.front();
        ++uploads[safeSlot];
        return DynamicMeshUploadResult::Uploaded;
    };
    const auto hasPose = [&](std::size_t slot, float pose) {
        return buffers[slot].positions.size() == 1U && buffers[slot].normals.size() == 1U &&
            buffers[slot].positions.front().x == pose && buffers[slot].normals.front().y == pose;
    };

    queue(1.0F, first);
    processPendingDynamicMeshUpdates(pending, 0U, upload);
    expect(hasPose(0U, 1.0F) && buffers[1].positions.empty() && pending.size() == 1U,
           "new pose writes only the safe frame slot and retains the other dirty slot");
    processPendingDynamicMeshUpdates(pending, 0U, upload);
    expect(uploads[0] == 1, "repeating the same safe slot does not upload unchanged vertices");
    processPendingDynamicMeshUpdates(pending, 1U, upload);
    expect(hasPose(0U, 1.0F) && hasPose(1U, 1.0F) && pending.empty(),
           "next render without a fixed-tick update still receives the latest pose");
    processPendingDynamicMeshUpdates(pending, 1U, upload);
    expect(uploads[1] == 1, "fully consumed pose does not upload again");

    queue(2.0F, first);
    processPendingDynamicMeshUpdates(pending, 0U, upload);
    queue(3.0F, first);
    expect(pending.size() == 1U, "a newer pose coalesces the same handle instead of adding stale work");
    processPendingDynamicMeshUpdates(pending, 1U, upload);
    expect(hasPose(0U, 2.0F) && hasPose(1U, 3.0F) && pending.size() == 1U,
           "replacement updates only the newly safe slot and dirties the old slot again");
    processPendingDynamicMeshUpdates(pending, 0U, upload);
    expect(hasPose(0U, 3.0F) && hasPose(1U, 3.0F) && pending.empty(),
           "both slots converge on the replacement pose, never the superseded payload");

    queue(4.0F, first);
    resident = false;
    processPendingDynamicMeshUpdates(pending, 0U, upload);
    expect(pending.size() == 1U && hasPose(0U, 3.0F), "residency delay retains the pending pose");
    resident = true;
    writeSucceeds = false;
    processPendingDynamicMeshUpdates(pending, 0U, upload);
    expect(pending.size() == 1U && hasPose(0U, 3.0F), "failed upload remains dirty for a later safe retry");
    writeSucceeds = true;
    processPendingDynamicMeshUpdates(pending, 0U, upload);
    processPendingDynamicMeshUpdates(pending, 1U, upload);
    expect(hasPose(0U, 4.0F) && hasPose(1U, 4.0F) && pending.empty(), "retry eventually updates both slots");

    const MeshResourceHandle reused{first.index, first.generation + 1U};
    queue(5.0F, first);
    queue(6.0F, reused);
    discardPendingDynamicMeshUpdate(pending, first);
    expect(pending.size() == 1U && pending.front().handle == reused,
           "release discards exactly its generation and preserves the reused slot's new payload");
    processPendingDynamicMeshUpdates(pending, 0U, upload);
    processPendingDynamicMeshUpdates(pending, 1U, upload);
    expect(hasPose(0U, 6.0F) && hasPose(1U, 6.0F) && pending.empty(), "released generation never reaches a reused resource");
    queue(7.0F, reused);
    int discards = 0;
    const auto discard = [&](const auto&, std::size_t) { ++discards; return DynamicMeshUploadResult::Discard; };
    processPendingDynamicMeshUpdates(pending, kDynamicMeshFrameCount, discard);
    expect(discards == 0 && pending.size() == 1U, "invalid frame slot never accesses a frame buffer");
    processPendingDynamicMeshUpdates(pending, 0U, discard);
    processPendingDynamicMeshUpdates(pending, 1U, discard);
    expect(discards == 1 && pending.empty(), "permanently removed or incompatible resources discard stale work once");
}

void testPhysicsCharacterControllerSurfaces() {
    novacore::physics::PhysicsWorld world;
    world.setBounds({12.0F, 6.0F, 12.0F});
    world.addStaticCollider(novacore::physics::StaticCollider{
        "low_step",
        novacore::physics::SurfaceKind::Cover,
        {0.0F, 0.18F, 2.0F},
        {1.0F, 0.18F, 1.0F},
        true,
        novacore::physics::RampDirection::None,
        0.36F,
    });
    world.addStaticCollider(novacore::physics::StaticCollider{
        "slide_ramp",
        novacore::physics::SurfaceKind::Ramp,
        {3.0F, 0.45F, 0.0F},
        {1.2F, 0.45F, 2.0F},
        true,
        novacore::physics::RampDirection::PositiveZ,
    });
    world.addStaticCollider(novacore::physics::StaticCollider{
        "left_wallrun_panel",
        novacore::physics::SurfaceKind::WallRun,
        {-4.0F, 1.3F, 0.0F},
        {0.15F, 1.3F, 2.5F},
        true,
    });
    world.addStaticCollider(novacore::physics::StaticCollider{
        "mid_ledge",
        novacore::physics::SurfaceKind::Ledge,
        {6.0F, 0.65F, 0.0F},
        {1.2F, 0.65F, 1.2F},
        true,
    });

    expect(world.colliderCount() == 4, "physics world stores static colliders");
    expect(world.findStaticCollider("left_wallrun_panel") != nullptr, "physics world finds static collider by id");
    expect(std::string_view(novacore::physics::surfaceKindName(novacore::physics::SurfaceKind::WallRun)) == "wall_run",
           "physics surface names are stable for debug UI");
    expect(
        std::string_view(novacore::physics::contactRoleName(novacore::physics::CharacterContactRole::Sweep)) == "sweep",
        "physics contact role names are stable for debug UI");

    const auto open = world.resolveCharacter(novacore::physics::CharacterQuery{{0.0F, 0.0F, -3.0F}, 0.42F, 1.80F});
    expect(open.grounded, "physics character grounds on floor");
    expect(open.groundColliderId == "floor_main", "physics character reports default floor id");
    expect(!open.blocked, "open physics lane has no blocking correction");
    expect(open.contacts.size() == 1, "open physics lane records one floor contact");
    expect(open.contacts.front().role == novacore::physics::CharacterContactRole::Ground, "open physics lane contact is ground role");
    expect(open.contacts.front().walkable, "open physics lane contact is walkable");

    const auto step = world.resolveCharacter(novacore::physics::CharacterQuery{{0.0F, 0.0F, 2.0F}, 0.42F, 1.80F});
    expect(step.grounded, "physics character grounds on low step");
    expect(step.stepped, "physics character reports step-up");
    expect(step.groundColliderId == "low_step", "physics character reports stepped collider");
    expect(step.position.y > 0.34F && step.position.y < 0.38F, "physics step resolves top height");
    expect(!step.contacts.empty(), "physics step records contact manifold");
    expect(step.contacts.front().role == novacore::physics::CharacterContactRole::Step, "physics step contact records step role");

    novacore::physics::CharacterQuery rising{};
    rising.position = {0.0F, 0.09F, -3.0F};
    rising.radius = 0.42F;
    rising.height = 1.80F;
    rising.snapDownDistance = 0.35F;
    rising.enableGroundSnap = false;
    const auto risingResult = world.resolveCharacter(rising);
    expect(!risingResult.grounded, "physics character can disable ground snap while rising");
    expect(risingResult.position.y > 0.08F, "disabled ground snap preserves upward jump clearance");

    novacore::physics::CharacterQuery airborneStep{};
    airborneStep.position = {0.0F, 0.12F, 2.0F};
    airborneStep.radius = 0.42F;
    airborneStep.height = 1.80F;
    airborneStep.enableStepUp = false;
    airborneStep.enableGroundSnap = false;
    const auto airborneStepResult = world.resolveCharacter(airborneStep);
    expect(!airborneStepResult.grounded, "physics character can disable airborne step-up");
    expect(!airborneStepResult.stepped, "disabled step-up avoids step telemetry while airborne");

    const auto ramp = world.resolveCharacter(novacore::physics::CharacterQuery{{3.0F, 0.28F, 0.0F}, 0.42F, 1.80F});
    expect(ramp.grounded, "physics character grounds on ramp");
    expect(ramp.onRamp, "physics character reports ramp state");
    expect(ramp.groundColliderId == "slide_ramp", "physics character reports ramp collider");
    expect(ramp.groundNormal.y > 0.90F, "physics ramp normal is walkable");
    expect(ramp.groundNormal.z < 0.0F, "positive-z physics ramp normal leans against slope");

    const auto rampHigh = world.resolveCharacter(novacore::physics::CharacterQuery{{3.0F, 0.08F, 1.85F}, 0.42F, 1.80F});
    expect(rampHigh.grounded, "physics character can walk onto the high end of a ramp");
    expect(rampHigh.groundColliderId == "slide_ramp", "high ramp walk reports ramp collider");
    expect(rampHigh.position.y > 0.82F, "high ramp walk resolves near ramp top");

    novacore::physics::CharacterQuery rampAirborne{};
    rampAirborne.position = {3.0F, 0.08F, 1.85F};
    rampAirborne.radius = 0.42F;
    rampAirborne.height = 1.80F;
    rampAirborne.enableGroundSnap = false;
    rampAirborne.enableStepUp = false;
    const auto rampAirborneResult = world.resolveCharacter(rampAirborne);
    expect(!rampAirborneResult.grounded, "disabled step-up prevents airborne ramp magnetism");

    const auto probe = world.probeWall(novacore::physics::WallProbe{{-3.48F, 0.5F, 0.0F}, 0.42F, 1.80F, 0.35F});
    expect(probe.hit, "physics wall probe detects nearby wallrun panel");
    expect(probe.kind == novacore::physics::SurfaceKind::WallRun, "physics wall probe preserves wallrun surface kind");
    expect(probe.colliderId == "left_wallrun_panel", "physics wall probe reports collider id");
    expect(probe.tangent.lengthSquared() > 0.5F, "physics wall probe produces runnable tangent");

    const auto wallContact = world.resolveCharacter(novacore::physics::CharacterQuery{{-4.0F, 0.0F, 0.0F}, 0.42F, 1.80F});
    expect(wallContact.blocked, "physics character is pushed out of wallrun panel");
    expect(wallContact.nearWallRunSurface, "physics character records wallrun-capable contact");
    expect(wallContact.wallColliderId == "left_wallrun_panel", "physics character reports wallrun contact id");
    expect(wallContact.contacts.size() >= 2, "physics character records floor and wall contacts");
    expect(
        std::any_of(
            wallContact.contacts.begin(),
            wallContact.contacts.end(),
            [](const novacore::physics::CharacterContact& contact) {
                return contact.role == novacore::physics::CharacterContactRole::Wall &&
                    contact.colliderId == "left_wallrun_panel" &&
                    contact.blocking;
            }),
        "physics wall contact appears in contact manifold");

    novacore::physics::CharacterQuery wallProbeQuery{};
    wallProbeQuery.position = {-3.30F, 0.80F, 0.0F};
    wallProbeQuery.radius = 0.42F;
    wallProbeQuery.height = 1.80F;
    wallProbeQuery.snapDownDistance = 0.10F;
    wallProbeQuery.wallProbeDistance = 0.62F;
    wallProbeQuery.enableGroundSnap = false;
    const auto wallProbeContact = world.resolveCharacter(wallProbeQuery);
    expect(!wallProbeContact.grounded, "physics wall probe query can stay airborne");
    expect(wallProbeContact.nearWallRunSurface, "physics character uses configurable wall probe distance");
    expect(wallProbeContact.wallColliderId == "left_wallrun_panel", "configurable wall probe reports wallrun id");

    const auto ledge = world.resolveCharacter(novacore::physics::CharacterQuery{{6.0F, 0.0F, 0.0F}, 0.42F, 1.80F});
    expect(ledge.blocked, "physics ledge blocks when above step height");
    expect(!ledge.stepped, "physics ledge does not count as step-up");
    expect(ledge.lastColliderId == "mid_ledge", "physics ledge reports collider id");

    novacore::physics::CharacterQuery offLedge{};
    offLedge.position = {6.0F, 1.30F, 2.05F};
    offLedge.radius = 0.42F;
    offLedge.height = 1.80F;
    offLedge.snapDownDistance = 0.20F;
    const auto offLedgeResult = world.resolveCharacter(offLedge);
    expect(!offLedgeResult.grounded, "physics character loses ground when past ledge support");
    expect(offLedgeResult.groundColliderId.empty(), "off-ledge query reports no stale ground collider");

    novacore::physics::CharacterSweepQuery fastLedgeSweep{};
    fastLedgeSweep.startPosition = {2.0F, 0.0F, 0.0F};
    fastLedgeSweep.desiredDisplacement = {7.0F, 0.0F, 0.0F};
    fastLedgeSweep.radius = 0.42F;
    fastLedgeSweep.height = 1.80F;
    const auto fastLedgeResult = world.sweepCharacter(fastLedgeSweep);
    expect(fastLedgeResult.hit, "physics character sweep catches fast ledge tunneling");
    expect(fastLedgeResult.hitColliderId == "mid_ledge", "physics sweep reports first blocking collider id");
    expect(fastLedgeResult.resolve.position.x < 4.45F, "physics sweep stops before high ledge face");
    expect(fastLedgeResult.resolve.blocked, "physics sweep marks blocked movement");
    expect(!fastLedgeResult.sweepContacts.empty(), "physics sweep stores sweep contact manifold");
    expect(fastLedgeResult.sweepContacts.front().role == novacore::physics::CharacterContactRole::Sweep, "physics sweep contact role is explicit");
    expect(
        std::any_of(
            fastLedgeResult.resolve.contacts.begin(),
            fastLedgeResult.resolve.contacts.end(),
            [](const novacore::physics::CharacterContact& contact) {
                return contact.role == novacore::physics::CharacterContactRole::Sweep &&
                    contact.colliderId == "mid_ledge";
            }),
        "physics sweep contact is merged into final resolve contacts");

    novacore::physics::CharacterSweepQuery stepSweep{};
    stepSweep.startPosition = {0.0F, 0.0F, -0.35F};
    stepSweep.desiredDisplacement = {0.0F, 0.0F, 2.75F};
    stepSweep.radius = 0.42F;
    stepSweep.height = 1.80F;
    const auto stepSweepResult = world.sweepCharacter(stepSweep);
    expect(!stepSweepResult.hit, "physics sweep does not side-block a valid low step");
    expect(stepSweepResult.resolve.grounded, "physics sweep resolves low step as ground");
    expect(stepSweepResult.resolve.stepped, "physics sweep preserves step telemetry");
    expect(stepSweepResult.resolve.groundColliderId == "low_step", "physics sweep grounds on stepped collider");

    novacore::physics::CharacterSweepQuery wallSlideSweep{};
    wallSlideSweep.startPosition = {-2.6F, 0.0F, -2.0F};
    wallSlideSweep.desiredDisplacement = {-2.0F, 0.0F, 3.5F};
    wallSlideSweep.radius = 0.42F;
    wallSlideSweep.height = 1.80F;
    wallSlideSweep.wallProbeDistance = 0.50F;
    const auto wallSlideResult = world.sweepCharacter(wallSlideSweep);
    expect(wallSlideResult.hit, "physics sweep hits wallrun panel during diagonal movement");
    expect(wallSlideResult.hitColliderId == "left_wallrun_panel", "physics sweep reports wallrun panel hit");
    expect(wallSlideResult.resolve.position.x > -3.48F, "physics sweep keeps capsule outside wallrun panel");
    expect(wallSlideResult.resolve.position.z > -0.20F, "physics sweep keeps tangential slide movement");
    expect(wallSlideResult.resolve.nearWallRunSurface, "physics sweep preserves wallrun surface telemetry");

    const auto mantle = world.probeMantle(novacore::physics::MantleProbe{
        {6.0F, 0.0F, -2.05F},
        {0.0F, 0.0F, 1.0F},
        0.42F,
        1.80F,
        1.35F,
        0.44F,
        1.45F,
        0.18F,
    });
    expect(mantle.hit, "physics mantle probe detects reachable ledge top");
    expect(mantle.colliderId == "mid_ledge", "physics mantle probe reports collider id");
    expect(mantle.kind == novacore::physics::SurfaceKind::Ledge, "physics mantle probe preserves surface kind");
    expect(mantle.targetPosition.y > 1.25F && mantle.targetPosition.y < 1.35F, "physics mantle target lands on ledge top");
    expect(mantle.normal.z < 0.0F, "physics mantle normal faces the approach direction");

    const auto mantled = world.resolveCharacter(novacore::physics::CharacterQuery{mantle.targetPosition, 0.42F, 1.80F});
    expect(mantled.grounded, "physics character grounds after mantle target snap");
    expect(!mantled.blocked, "physics mantle target does not side-block the character");
    expect(mantled.groundColliderId == "mid_ledge", "physics mantle target grounds on the ledge");
}

void testPhysicsSystemCharacterMotor() {
    novacore::physics::PhysicsWorld world;
    world.setBounds({14.0F, 8.0F, 14.0F});
    for (auto collider : novacore::physics::makeDefaultPhysicsSandboxColliders()) {
        world.addStaticCollider(std::move(collider));
    }

    const auto stats = novacore::physics::summarizePhysicsWorld(world);
    expect(stats.staticColliderCount == 6U, "physics system sandbox fixture creates six colliders");
    expect(stats.blockingColliderCount == 5U, "physics system separates blocking and trigger colliders");
    expect(stats.wallRunColliderCount == 1U, "physics system counts wall-run surfaces");
    expect(stats.slideColliderCount == 1U, "physics system counts slide surfaces");
    expect(stats.kinematicColliderCount == 1U, "physics system counts kinematic support colliders");
    const auto slideResponse = novacore::physics::surfaceResponseFor(novacore::physics::SurfaceKind::Slide);
    expect(slideResponse.slideAssist && slideResponse.frictionScale < 0.50F, "physics system exposes low-friction slide surface response");
    const auto wallResponse = novacore::physics::surfaceResponseFor(novacore::physics::SurfaceKind::WallRun);
    expect(wallResponse.wallRunAssist && !wallResponse.walkable, "physics system exposes wall-run surface response");

    novacore::physics::CharacterMotorConfig config{};
    novacore::physics::CharacterMotorState state{};
    state.position = {0.0F, 0.0F, -3.0F};
    state.capsuleHeight = config.standingHeight;

    std::uint32_t groundedTicks = 0;
    std::uint32_t sweptTicks = 0;
    for (std::uint32_t tick = 0; tick < 90U; ++tick) {
        novacore::physics::CharacterMotorInput input{};
        input.move = {0.0F, 0.0F, 1.0F};
        input.forward = {0.0F, 0.0F, 1.0F};
        input.sprintHeld = tick < 45U;
        input.jumpPressed = tick == 20U;
        const auto step = novacore::physics::stepCharacterMotor(world, state, input, config, 1.0F / 60.0F);
        state = step.state;
        if (step.state.grounded) {
            ++groundedTicks;
        }
        if (step.swept) {
            ++sweptTicks;
        }
    }

    expect(state.tick == 90U, "physics character motor advances deterministic ticks");
    expect(state.position.z > -0.50F, "physics character motor moves forward through the sandbox");
    expect(sweptTicks > 40U, "physics character motor uses sweeps for movement");
    expect(groundedTicks > 20U, "physics character motor preserves grounded telemetry across steps and jumps");

    novacore::physics::PhysicsWorld supportWorld;
    supportWorld.setBounds({8.0F, 4.0F, 8.0F});
    supportWorld.addStaticCollider(novacore::physics::StaticCollider{
        "support_platform",
        novacore::physics::SurfaceKind::Cover,
        {0.0F, 0.16F, 0.0F},
        {1.25F, 0.16F, 1.25F},
        true,
        novacore::physics::RampDirection::None,
        0.32F,
        {1.20F, 0.0F, 0.0F},
    });
    novacore::physics::CharacterMotorState supportState{};
    supportState.position = {0.0F, 0.32F, 0.0F};
    supportState.capsuleHeight = config.standingHeight;
    std::uint32_t supportedTicks = 0;
    float supportVelocityX = 0.0F;
    for (std::uint32_t tick = 0; tick < 12U; ++tick) {
        novacore::physics::CharacterMotorInput supportInput{};
        const auto supportStep = novacore::physics::stepCharacterMotor(supportWorld, supportState, supportInput, config, 1.0F / 60.0F);
        if (supportStep.carriedBySupport && supportStep.supportColliderId == "support_platform") {
            ++supportedTicks;
            supportVelocityX = supportStep.supportVelocity.x;
        }
        supportState = supportStep.state;
    }
    expect(supportedTicks >= 8U, "physics character motor detects repeated moving support contact");
    expect(supportVelocityX > 1.0F, "physics character motor reports moving support velocity");
    expect(supportState.position.x > 0.08F, "physics character motor carries the character with the support");

    novacore::physics::CharacterMotorInput supportJumpInput{};
    supportJumpInput.jumpPressed = true;
    const auto supportJump = novacore::physics::stepCharacterMotor(
        supportWorld,
        supportState,
        supportJumpInput,
        config,
        1.0F / 60.0F);
    expect(supportJump.jumped, "physics character motor can jump from a moving support");
    expect(supportJump.supportColliderId == "support_platform", "physics jump keeps source support telemetry");
    expect(supportJump.state.velocity.x > 1.0F, "physics jump inherits moving support horizontal velocity");

    novacore::physics::CharacterMotorState replayStart{};
    replayStart.position = {0.0F, 0.0F, -3.0F};
    replayStart.capsuleHeight = config.standingHeight;
    const auto script = novacore::physics::makeSandboxMovementScript(96U);
    const auto replay = novacore::physics::runCharacterMotorReplay(
        world,
        replayStart,
        script,
        novacore::physics::CharacterMotorReplayDesc{config});

    expect(replay.stable, "physics movement replay reports stable deterministic state");
    expect(replay.simulatedTicks == 96U, "physics movement replay honors scripted tick count");
    expect(replay.frames.size() == 96U, "physics movement replay keeps per-tick frames by default");
    expect(replay.jumpTicks == 1U, "physics movement replay records jump event telemetry");
    expect(replay.sweptTicks > 40U, "physics movement replay records sweep telemetry");
    expect(replay.finalState.tick == replay.simulatedTicks, "physics movement replay final tick matches simulated ticks");
}

void testEngineSandboxRunsStandalone() {
    novacore::sandbox::EngineSandboxOptions options{};
    options.tickCount = 96U;
    const auto result = novacore::sandbox::runEngineSandbox(options);

    const auto findScenario = [](const novacore::sandbox::EngineSandboxRunResult& run, std::string_view id) {
        return std::find_if(
            run.scenarios.begin(),
            run.scenarios.end(),
            [id](const novacore::sandbox::EngineSandboxScenarioResult& scenario) {
                return scenario.id == id;
            });
    };

    expect(result.stable, "engine sandbox run completes all headless scenarios");
    expect(result.exitCode == novacore::sandbox::EngineSandboxExitCode::Success, "engine sandbox success exit code is explicit");
    expect(result.passedCount == result.scenarios.size(), "engine sandbox counts passed scenarios");
    expect(result.failedCount == 0U, "engine sandbox reports no failed scenarios");
    expect(result.scenarios.size() >= 4U, "engine sandbox runs multiple standalone scenarios");
    expect(findScenario(result, "fixed_step_clock") != result.scenarios.end(), "engine sandbox includes fixed-step scenario");
    expect(findScenario(result, "ecs_lifecycle") != result.scenarios.end(), "engine sandbox includes ECS scenario");
    expect(findScenario(result, "net_loopback_packets") != result.scenarios.end(), "engine sandbox includes network loopback scenario");
    expect(findScenario(result, "asset_manifest_parse") != result.scenarios.end(), "engine sandbox includes asset manifest scenario");
    expect(result.summary.find("NovaCore Engine Sandbox") != std::string::npos, "engine sandbox exposes concise summary text");

    const auto fixedStep = findScenario(result, "fixed_step_clock");
    expect(fixedStep != result.scenarios.end() && fixedStep->simulatedTicks == 96U, "engine sandbox honors requested tick count");
    expect(fixedStep != result.scenarios.end() && !fixedStep->telemetry.empty(), "engine sandbox emits scenario telemetry by default");

    novacore::sandbox::EngineSandboxOptions filtered{};
    filtered.tickCount = 32U;
    filtered.includeTelemetry = false;
    filtered.scenarioIds.push_back("net_loopback_packets");
    const auto filteredResult = novacore::sandbox::runEngineSandbox(filtered);
    expect(filteredResult.stable, "engine sandbox filtered run succeeds");
    expect(filteredResult.scenarios.size() == 1U, "engine sandbox filters scenarios by id");
    expect(filteredResult.scenarios.front().id == "net_loopback_packets", "engine sandbox runs requested scenario only");
    expect(filteredResult.scenarios.front().telemetry.empty(), "engine sandbox can suppress telemetry events");

    novacore::sandbox::EngineSandboxOptions missing{};
    missing.scenarioIds.push_back("missing_scenario");
    const auto missingResult = novacore::sandbox::runEngineSandbox(missing);
    expect(!missingResult.stable, "engine sandbox missing filter is not stable");
    expect(missingResult.exitCode == novacore::sandbox::EngineSandboxExitCode::NoScenarioSelected,
           "engine sandbox reports no selected scenario distinctly");

    const auto text = novacore::sandbox::formatEngineSandboxText(result);
    const auto json = novacore::sandbox::formatEngineSandboxJson(filteredResult);
    expect(text.find("fixed_step_clock") != std::string::npos, "engine sandbox text output includes scenario ids");
    expect(json.find("\"net_loopback_packets\"") != std::string::npos, "engine sandbox json output includes selected scenario id");
    expect(novacore::sandbox::engineSandboxExitCodeValue(novacore::sandbox::EngineSandboxExitCode::InvalidArguments) == 2,
           "engine sandbox reserves invalid-argument exit code");
}

void testVulkanRuntimeProbeIsStable() {
    const auto info = novacore::render::probeVulkanRuntime();
    const auto summary = novacore::render::vulkanRuntimeSummary(info);

    expect(!summary.empty(), "vulkan runtime probe returns a summary");
    if (info.loaderAvailable) {
        expect(info.instanceApiVersion > 0, "vulkan runtime probe reports instance version when loader is available");
    }
}

} // namespace

int main() {
    testUiDrawDataValidation();
    testWorldLifetime();
    testFixedStepAccumulator();
    testLoopbackChannel();
    testSequenceBufferStoresWrapsAndPrunes();
    testInterpolationBufferSamplesSnapshots();
    testRenderSkyFrameData();
    testRenderMaterialFallbackFrameData();
    testRenderSwapchainExtentStressValidation();
    testPacketBitStream();
    testHeadlessRelativeMouseFallback();
    testInputActions();
    testInputShortTapAndPointerSnapshot();
    testTransientMouseAxis();
    testInputDeviceActivity();
    testFileChangeTracker();
    testConfigDocument();
    testConfigRegistry();
    testAssetManifestAndRegistry();
    testAssetStreamer();
    testGltfMeshDataAppliesNodeTransforms();
    testGltfMeshAndMarkersShareNestedTransform();
    testGltfMetadataAndMeshCatalog();
    testGpuMeshResidencyTransitions();
    testRendererMeshResourceRegistry();
    testWorldMeshDrawReuse();
    testProjectedMeshLod();
    testSwapchainPresentSemaphores();
    testMappedDynamicVertexCopies();
    testDynamicMeshPoseReachesEveryFrameSlot();
    testPhysicsCharacterControllerSurfaces();
    testPhysicsSystemCharacterMotor();
    testEngineSandboxRunsStandalone();
    testVulkanRuntimeProbeIsStable();

    if (failures > 0) {
        std::cerr << failures << " NovaCore smoke test(s) failed\n";
        return EXIT_FAILURE;
    }

    std::cout << "NovaCore smoke tests passed\n";
    return EXIT_SUCCESS;
}
