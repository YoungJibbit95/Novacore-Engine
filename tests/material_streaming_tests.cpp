#include "../engine/src/render/materials/MaterialTextureMath.hpp"
#include "../engine/src/render/vulkan/materials/MaterialBlockCompression.hpp"
#include "../engine/src/render/vulkan/materials/MaterialStreaming.hpp"
#include "../engine/src/render/vulkan/materials/MeshMaterialPreparation.hpp"
#include "fixtures/mesh_material_reference.hpp"
#include "fixtures/material_upload_window.hpp"

#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <memory>
#include <span>
#include <unordered_map>
#include <vector>

namespace {
using namespace novacore::render::detail;
using novacore::render::MeshResourceHandle;
using novacore::render::RenderMesh3D;
using novacore::render::RenderMeshLayer;

void check(bool ok, const char* message) {
    if (!ok) {
        std::cerr << message << '\n';
        std::exit(1);
    }
}

// Independent UNORM reference decoder for the two BC4 blocks of BC5.
int decode(const std::uint8_t* block, unsigned index) {
    std::uint64_t codes = 0;
    for (unsigned i = 0; i < 6; ++i) codes |= std::uint64_t{block[2 + i]} << (8 * i);
    const auto code = static_cast<unsigned>((codes >> (3 * index)) & 7);
    if (code < 2) return block[code];
    check(block[0] > block[1], "unexpected short palette");
    return static_cast<int>(((8 - code) * block[0] + (code - 1) * block[1] + 3) / 7);
}

void testBlocks(unsigned channels) {
    std::vector<std::uint8_t> pixels(64 * 64 * channels);
    for (unsigned i = 0; i < 4096; ++i) {
        pixels[i * channels] = static_cast<std::uint8_t>(i % 64);
        if (channels == 2) pixels[2 * i + 1] = static_cast<std::uint8_t>(255 - i / 64);
    }
    const auto chain = compressMaterialBlocks(pixels, 64, 64, channels, true);
    check(chain && chain->count == 7 && chain->bytes.size() == channels * 2744, "incomplete chain");
    const auto replay = compressMaterialBlocks(pixels, 64, 64, channels, true);
    check(replay && chain->bytes == replay->bytes, "non-deterministic encoding");
    const auto base = compressMaterialBlocks(pixels, 64, 64, channels, false);
    check(base && base->count == 1 && base->bytes.size() == channels * 2048 &&
          std::equal(base->bytes.begin(), base->bytes.end(), chain->bytes.begin()), "non-mip base changed");
    std::size_t next = 0;
    for (unsigned level = 0; level < chain->count; ++level) {
        const auto [offset, w, h] = chain->levels[level];
        const auto step = 1U << level;
        const auto blocks = (w + 3) / 4;
        check(offset == next && w == 64 / step && h == w, "invalid copy extent or offset");
        next += blocks * blocks * 8 * channels;
        for (unsigned y = 0; y < h; ++y) {
            for (unsigned x = 0; x < w; ++x) {
                const auto* block = chain->bytes.data() + offset + (y / 4 * blocks + x / 4) * 8 * channels;
                const auto index = y % 4 * 4 + x % 4;
                const auto r = static_cast<int>(x * step + step / 2);
                const auto g = static_cast<int>(255 - y * step - (step - 1) / 2);
                check(std::abs(decode(block, index) - r) <= 14, "scalar channel error");
                if (channels == 2) check(std::abs(decode(block + 8, index) - g) <= 14, "second channel error");
            }
        }
    }
    check(next == chain->bytes.size(), "wrong final block padding");
}

void testFallbacks() {
    std::vector<std::uint8_t> pixels(4096, 18);
    const auto rectangle = compressMaterialBlocks(pixels, 128, 32, 1, true);
    check(rectangle && rectangle->count == 8 && rectangle->levels[6].width == 2 &&
          rectangle->levels[6].height == 1 && rectangle->bytes.back() == 0, "rectangular tail");
    check(!compressMaterialBlocks(pixels, 63, 64, 1, true), "invalid size");
    check(!compressMaterialBlocks(pixels, 64, 64, 4, true), "unsupported channel count");
    check(!compressMaterialBlocks(pixels, UINT32_MAX, UINT32_MAX, 2, true), "overflow");
    check(!compressMaterialBlocks(pixels, 4096, 1, 1, true), "larger than source");
    pixels.resize(65 * 65);
    check(!compressMaterialBlocks(pixels, 65, 65, 1, true), "odd mip generation");
    const auto odd = compressMaterialBlocks(pixels, 65, 65, 1, false);
    check(odd && odd->bytes.size() == 17 * 17 * 8, "partial edge blocks");
    pixels.resize(4096);
    for (unsigned i = 0; i < pixels.size(); ++i) {
        constexpr std::array<std::uint8_t, 4> ramp{0, 10, 10, 140};
        pixels[i] = ramp[i % 4];
    }
    check(!compressMaterialBlocks(pixels, 64, 64, 1, true), "RMS gate");
    std::fill(pixels.begin(), pixels.end(), 0);
    pixels[0] = 255;
    pixels[1] = 18;
    check(!compressMaterialBlocks(pixels, 64, 64, 1, false), "peak error gate");
}

void testStreaming() {
    MaterialStreamBudget budget{1};
    MaterialStreamCursor<int, 5> cursor;
    std::array<unsigned, 5> attempts{};
    const auto shared = std::make_shared<int>(42);
    for (int frame = 0; frame < 4; ++frame) {
        budget.beginFrame();
        for (unsigned slot = 0; slot < 5; ++slot) {
            const auto image = cursor.resolve(slot, budget, [&]() -> std::shared_ptr<int> {
                if (slot == 2) return shared; // Cache hit after exhausting the allowance.
                if (!budget.startImage()) return {};
                ++attempts[slot];
                if (slot == 1) return {}; // Permanent failure must not block later slots.
                return std::make_shared<int>(static_cast<int>(slot));
            });
            if (budget.deferred) break;
            check((slot == 1) == !image, "failed slot lost");
            if (slot == 2) check(image == shared, "cache hit lost");
        }
        check(budget.used == 1 && budget.deferred == (frame != 3), "quota starvation");
    }
    check(attempts == std::array<unsigned, 5>{1, 1, 0, 1, 1} && budget.deferrals == 3, "repeated work");
    cursor.advance();
    check(cursor.material == 1 && !cursor.resolved[0] && shared.use_count() == 1, "slot references leaked");
    check(!budget.startImage(), "second material bypassed shared quota");
    MaterialStreamBudget eager{};
    for (int i = 0; i < 100; ++i) check(eager.startImage(), "legacy eager path throttled");
}

void testCancellation() {
    auto memory = std::make_shared<MaterialImageBudget>(MaterialImageBudget{1024});
    MaterialStreamBudget budget{1};
    {
        MaterialStreamCursor<MaterialImageAllocation, 2> cursor;
        auto image = cursor.resolve(0, budget, [&] {
            auto allocation = std::make_shared<MaterialImageAllocation>();
            check(budget.startImage() && allocation->reserve(memory, 800), "first allocation");
            allocation->markCached(true, true);
            return allocation;
        });
        image.reset();
        check(!budget.startImage() && !memory->reserve(225) && memory->compressedImages == 1 &&
              memory->used == 800 && memory->cachedImages == 1, "deferred image accounting");
    }
    check(!memory->used && !memory->cachedImages && !memory->compressedImages && !memory->reducedImages,
          "cancelled stream leaked residency");
}

struct TestMesh final {
    MeshResourceHandle handle{};
    GpuMeshState state = GpuMeshState::Resident;
    bool textureSource = true;
    bool attemptedMaterialUpload = false;
    bool materialTextures = false;
    bool fail = false;
    unsigned imagesLeft = 1;
    std::uint32_t materialWait = 0;
    std::size_t materialCandidate = 0;
    bool materialStream = false;

    bool operator==(const TestMesh&) const = default;
};

using MeshTable = std::unordered_map<std::uint64_t, TestMesh>;

std::uint64_t meshKey(MeshResourceHandle handle) {
    return (std::uint64_t{handle.generation} << 32U) | handle.index;
}

TestMesh& registerMesh(MeshTable& table, MeshResourceHandle handle) {
    return table.emplace(meshKey(handle), TestMesh{handle}).first->second;
}

struct MaterialTrace final {
    std::vector<MeshResourceHandle> attempts;
    std::vector<MeshMaterialUpload> results;
    std::size_t lookups = 0;
    std::size_t linearLookups = 0;
};

MaterialTrace comparePreparation(std::span<const RenderMesh3D> meshes, MeshTable& table,
                                 std::uint32_t imageLimit = 0) {
    auto expected = table;
    const auto run = [&](MeshTable& assets, bool linear) {
        MaterialStreamBudget budget{imageLimit};
        MaterialTrace trace;
        const auto key = [&](MeshResourceHandle handle) {
            ++trace.lookups;
            return meshKey(handle);
        };
        const auto upload = [&](TestMesh& asset) {
            check(asset.attemptedMaterialUpload, "upload must observe the attempt flag");
            trace.attempts.push_back(asset.handle);
            while (asset.imagesLeft && budget.startImage()) --asset.imagesLeft;
            asset.materialTextures = !budget.deferred && !asset.fail;
            const auto result = budget.deferred ? MeshMaterialUpload::Deferred :
                (asset.fail ? MeshMaterialUpload::Failed : MeshMaterialUpload::Complete);
            trace.results.push_back(result);
            return result;
        };
        if (linear) novacore::render::test::prepareMeshMaterialsLinear(meshes, assets, key, upload);
        else prepareMeshMaterials(meshes, assets, key, [&](TestMesh& asset, bool) { return upload(asset); },
                                  false, [](const auto&, const auto&) { return true; });
        return trace;
    };
    const auto before = run(expected, true);
    auto after = run(table, false);
    check(after.attempts == before.attempts && after.results == before.results, "material upload order changed");
    check(expected == table, "material residency, progress or fallback changed");
    check(after.lookups <= before.lookups, "extra mesh table lookups");
    after.linearLookups = before.lookups;
    return after;
}

void testRepeatedMeshMaterials() {
    MeshTable table;
    std::vector<RenderMesh3D> meshes(5964);
    meshes.front().mesh = {0, 1};
    check(comparePreparation(meshes, table).lookups == 0, "empty store was probed");
    constexpr std::uint32_t count = 127;
    for (std::uint32_t i = 0; i < count; ++i) registerMesh(table, {i, 1});
    for (std::size_t i = 0; i < meshes.size(); ++i) {
        meshes[i].mesh = {static_cast<std::uint32_t>(i % count), 1};
    }
    check(comparePreparation({}, table).attempts.empty(), "empty list uploaded resources");
    const auto cold = comparePreparation(meshes, table);
    check(cold.linearLookups == meshes.size() && cold.lookups == count && cold.attempts.size() == count,
          "cold pass rechecked duplicate meshes");
    const auto warm = comparePreparation(meshes, table);
    check(warm.linearLookups == meshes.size() && warm.lookups == 0, "warm frame still probed the mesh table");
    std::cout << "Repeated mesh fixture, lookups only (linear / filtered), cold " << cold.linearLookups
              << " / " << cold.lookups << ", warm " << warm.linearLookups << " / " << warm.lookups << '\n';

    // Keep an eligible asset outside the submission. A single newly resident
    // handle should cost one lookup, even when it occurs throughout the frame.
    const MeshResourceHandle unseen{200, 1};
    registerMesh(table, unseen);
    const MeshResourceHandle replaced{55, 1};
    table.erase(meshKey(replaced));
    registerMesh(table, replaced).state = GpuMeshState::PendingUpload;
    check(comparePreparation(meshes, table).lookups == 0, "pending geometry entered material streaming");
    table.at(meshKey(replaced)).state = GpuMeshState::Resident;
    const auto resumed = comparePreparation(meshes, table);
    check(resumed.lookups == 1 && resumed.attempts == std::vector{replaced}, "new resident missed or rechecked");
    check(!table.at(meshKey(unseen)).attemptedMaterialUpload, "unsubmitted mesh consumed upload budget");

    table.erase(meshKey(replaced));
    const MeshResourceHandle next{replaced.index, 2};
    registerMesh(table, next);
    check(comparePreparation(meshes, table).attempts.empty(), "stale generation touched a replacement");
    meshes.back().mesh = next;
    check(comparePreparation(meshes, table).attempts == std::vector{next}, "recycled index never prepared");
}

void testPrioritizedMaterials() {
    MeshTable assets;
    const MeshResourceHandle behind{1,1}, near{257,1}, camera{2,1}, dual{3,1};
    for (auto handle : {behind, near, camera, dual}) registerMesh(assets, handle);
    std::array<RenderMesh3D, 18> meshes;
    meshes[0].mesh = behind;
    meshes[1].mesh = near;
    meshes[2].mesh = dual;
    meshes[2].position.z = 1;
    meshes[3].mesh = near;
    meshes[3].position.z = 1;
    meshes[4].mesh = camera;
    meshes[4].layer = RenderMeshLayer::ViewModel;
    meshes[5].mesh = dual;
    meshes[5].layer = RenderMeshLayer::ViewModel;
    std::vector<MeshResourceHandle> attempts;
    auto prepare = [&](int allowance) {
        prepareMeshMaterials(meshes, assets, meshKey, [&](TestMesh& asset, bool viewModel) {
            check(viewModel == (asset.handle == camera || asset.handle == dual), "wrong material priority");
            attempts.push_back(asset.handle);
            return allowance-- > 0 ? MeshMaterialUpload::Complete : MeshMaterialUpload::Deferred;
        }, true, [](const RenderMesh3D& mesh, const TestMesh&) { return mesh.position.z > 0; });
    };
    prepare(1);
    check(attempts == std::vector{camera, dual}, "camera models first and single shared quota");
    attempts.clear();
    prepare(3);
    check(attempts == std::vector{dual, near, behind}, "visible repeated mesh before offscreen background");
    attempts.clear();
    prepare(0);
    check(attempts.empty(), "no repeat after warmup");
}

void testVisibleDemand() {
    // All handles collide in the pending filter. The third is repeated more
    // than either other mesh but initially has just one visible instance.
    MeshTable assets;
    const MeshResourceHandle first{1,1}, crowd{257,1}, hidden{513,1};
    for (auto handle : {first, crowd, hidden}) registerMesh(assets, handle);
    std::array<RenderMesh3D, 24> meshes{};
    for (std::size_t i = 0; i < meshes.size(); ++i) {
        meshes[i].mesh = i == 0 ? first : i < 6 ? crowd : hidden;
        meshes[i].position.z = i <= 6 ? 1.F : -1.F;
    }
    MaterialStreamBudget quota{1};
    std::vector<MeshResourceHandle> finished;
    const auto frame = [&] {
        quota.beginFrame();
        prepareMeshMaterials(meshes, assets, meshKey, [&](TestMesh& asset, bool) {
            if (!quota.startImage()) return MeshMaterialUpload::Deferred;
            finished.push_back(asset.handle);
            return MeshMaterialUpload::Complete;
        }, true, [](const auto& mesh, const auto&) { return mesh.position.z > 0.F; });
    };
    frame();
    check(finished == std::vector{crowd} && assets.at(meshKey(hidden)).materialWait == 1,
          "priority counted hidden copies or aged once per instance");
    // Reverse the camera and reorder submissions. Last frame's candidate
    // hint must not alias a different asset now occupying that slot.
    for (auto& mesh : meshes) mesh.position.z *= -1.F;
    std::reverse(meshes.begin(), meshes.end());
    frame();
    frame();
    frame();
    check(finished == std::vector{crowd, hidden, first}, "turn did not reprioritize or failed to drain");
}

void testMaterialFairness() {
    MeshTable assets;
    const MeshResourceHandle background{1,1};
    registerMesh(assets, background).imagesLeft = 2;
    std::array<RenderMesh3D, 2> meshes{};
    meshes[0].layer = RenderMeshLayer::ViewModel;
    meshes[1].mesh = background;
    auto& waiting = assets.at(meshKey(background));
    for (unsigned frame = 1; frame <= 32 && !waiting.attemptedMaterialUpload; ++frame) {
        // A newly registered camera mesh on every frame must not prevent
        // an old two-image stream from making progress at quota one.
        assets.erase(meshKey(meshes[0].mesh));
        meshes[0].mesh = {257, frame};
        registerMesh(assets, meshes[0].mesh);
        MaterialStreamBudget budget{1};
        prepareMeshMaterials(meshes, assets, meshKey, [&](TestMesh& asset, bool viewModel) {
            check(viewModel == (asset.handle != background), "wrong layer under pressure");
            while (asset.imagesLeft && budget.startImage()) --asset.imagesLeft;
            return asset.imagesLeft ? MeshMaterialUpload::Deferred : MeshMaterialUpload::Complete;
        }, true, [](const auto&, const auto&) { return false; });
        check(budget.used == 1, "fairness exceeded upload allowance");
        if (frame == 1) check(waiting.imagesLeft == 2, "initial camera lost priority");
    }
    check(waiting.attemptedMaterialUpload && !waiting.imagesLeft, "background stream starved");
}

void testMaterialCursorPriority() {
    MeshTable assets;
    const MeshResourceHandle first{1,1}, resumed{257,1};
    registerMesh(assets, first);
    registerMesh(assets, resumed).materialStream = true;
    std::array<RenderMesh3D, 2> meshes{};
    meshes[0].mesh = first;
    meshes[1].mesh = resumed;
    std::vector<MeshResourceHandle> attempts;
    const auto frame = [&](bool turned) {
        prepareMeshMaterials(meshes, assets, meshKey, [&](TestMesh& asset, bool) {
            attempts.push_back(asset.handle);
            return MeshMaterialUpload::Deferred;
        }, true, [&](const auto& mesh, const auto&) { return !turned || mesh.mesh != resumed; });
    };
    frame(false);
    frame(true);
    check(attempts == std::vector{resumed, first}, "visible cursor lost priority or blocked a camera turn");
}

void testMaterialVisibilitySampling() {
    MeshTable assets;
    const MeshResourceHandle hidden{1,1}, crowd{257,1};
    registerMesh(assets, hidden);
    registerMesh(assets, crowd);
    std::vector<RenderMesh3D> meshes(8192);
    meshes.front().mesh = hidden;
    for (std::size_t i = 1; i < meshes.size(); ++i) meshes[i].mesh = crowd;
    // A single visible instance far beyond the initial samples must be
    // discovered by the rotation even when no uploads can finish.
    meshes.back().position.z = 1.F;
    unsigned calls = 0, selected = 0;
    for (unsigned frame = 0; frame < 8; ++frame) {
        prepareMeshMaterials(meshes, assets, meshKey, [&](TestMesh& asset, bool) {
            if (asset.handle == crowd) ++selected;
            return MeshMaterialUpload::Deferred;
        }, true, [&](const auto& mesh, const auto&) { ++calls; return mesh.position.z > 0.F; });
    }
    check(selected && calls < 2 * meshes.size(), "sparse visible sample missed or unbounded visibility checks");
}

void testMaterialDemandOverflow() {
    MeshTable assets;
    std::vector<RenderMesh3D> meshes(1200);
    for (unsigned i = 0; i < 300; ++i) {
        meshes[i].mesh = {i * 256, 1};
        registerMesh(assets, meshes[i].mesh);
    }
    for (std::size_t i = 300; i < meshes.size(); ++i) meshes[i].mesh = meshes[299].mesh;
    unsigned attempts = 0, visible = 0;
    prepareMeshMaterials(meshes, assets, meshKey, [&](TestMesh& asset, bool) {
        if (!attempts) check(asset.handle == meshes.back().mesh, "overflow lost high-demand mesh");
        ++attempts;
        return MeshMaterialUpload::Complete;
    }, true, [&](const auto&, const auto&) { ++visible; return true; });
    check(attempts == 300 && visible < meshes.size(), "overflow duplicated work or missed candidates");
}

void testMaterialUploadOrder(std::size_t repetitions) {
    MeshTable table;
    const MeshResourceHandle first{257, 1}, second{1, 1}, broken{1, 2}, last{UINT32_MAX - 1, 3};
    const MeshResourceHandle pending{7, 1}, rejected{8, 1}, noSource{9, 1};
    registerMesh(table, last);
    registerMesh(table, broken).fail = true;
    registerMesh(table, second);
    registerMesh(table, first).imagesLeft = 2;
    registerMesh(table, pending).state = GpuMeshState::PendingUpload;
    registerMesh(table, rejected).state = GpuMeshState::Failed;
    registerMesh(table, noSource).textureSource = false;
    const MeshResourceHandle sequence[]{
        {}, {1, 0}, {UINT32_MAX, 1}, {1, 3}, {513, 1}, pending, rejected, noSource,
        first, first, second, broken, last,
    };
    std::vector<RenderMesh3D> meshes;
    for (std::size_t i = 0; i < repetitions; ++i) {
        for (auto handle : sequence) {
            auto& mesh = meshes.emplace_back();
            mesh.mesh = handle;
            if (handle == first) mesh.layer = RenderMeshLayer::ViewModel;
        }
    }

    const auto start = comparePreparation(meshes, table, 1);
    check(start.attempts == std::vector{first} && start.results == std::vector{MeshMaterialUpload::Deferred},
          "partial viewmodel upload did not stop the frame");
    check(table.at(meshKey(first)).imagesLeft == 1 && !table.at(meshKey(first)).attemptedMaterialUpload,
          "deferral lost partial work or blocked retry");
    const auto resume = comparePreparation(meshes, table, 1);
    check(resume.attempts == std::vector{first, second} && table.at(meshKey(first)).materialTextures &&
          !table.at(meshKey(second)).attemptedMaterialUpload, "quota was not shared across layers");
    const auto failure = comparePreparation(meshes, table);
    check(failure.attempts == std::vector{second, broken} && table.at(meshKey(broken)).attemptedMaterialUpload &&
          !table.at(meshKey(broken)).materialTextures && !table.at(meshKey(last)).attemptedMaterialUpload,
          "collision or failure changed the stop point");
    check(comparePreparation(meshes, table).attempts == std::vector{last}, "permanent material failure retried");
    table.at(meshKey(rejected)).state = GpuMeshState::Resident;
    table.at(meshKey(noSource)).textureSource = true;
    check(comparePreparation(meshes, table).attempts == std::vector{rejected, noSource},
          "changed eligibility failed to invalidate selection");
}

void testDeferredMeshRetirement() {
    MeshTable table;
    const MeshResourceHandle partial{17, 1}, other{273, 1}, replacement{17, 2};
    registerMesh(table, partial).imagesLeft = 3;
    registerMesh(table, other);
    std::array<RenderMesh3D, 12> meshes{};
    meshes.front().mesh = partial;
    meshes.back().mesh = other;
    check(comparePreparation(meshes, table, 1).results == std::vector{MeshMaterialUpload::Deferred},
          "expected an interrupted stream before changing the draw list");

    // A hidden partial stream must not reserve the next frame's quota.
    meshes.front().mesh = other;
    check(comparePreparation(meshes, table, 1).attempts == std::vector{other} &&
          table.at(meshKey(partial)).imagesLeft == 2, "offscreen stream progressed");
    table.erase(meshKey(partial));
    registerMesh(table, replacement);
    table.rehash(64);
    meshes.front().mesh = partial;
    meshes.back().mesh = replacement;
    check(comparePreparation(meshes, table, 1).attempts == std::vector{replacement} &&
          table.at(meshKey(replacement)).materialTextures, "retired stream affected a reused index");
}

void testMaterialFilterBoundary() {
    // More than 256 candidates in a single slot. The final handle, including
    // its generation, must remain reachable across the direct/filter boundary.
    constexpr std::uint32_t count = 300;
    MeshTable table;
    std::vector<RenderMesh3D> meshes(count * 4);
    for (std::uint32_t i = 0; i < count; ++i) {
        const MeshResourceHandle handle{i * 256, UINT32_MAX - i};
        registerMesh(table, handle);
        meshes[i].mesh = handle;
    }
    for (std::size_t i = count; i < meshes.size(); ++i) meshes[i].mesh = meshes.front().mesh;
    check(comparePreparation(meshes, table).attempts.size() == count, "shared slot dropped a candidate");
    check(comparePreparation(meshes, table).lookups == 0, "filter omitted at exact threshold");
    meshes.pop_back();
    check(comparePreparation(meshes, table).lookups == meshes.size(), "sparse path unexpectedly scanned registry");
}
} // namespace

int main() {
    testBlocks(1);
    testBlocks(2);
    testFallbacks();
    testStreaming();
    novacore::render::detail::test::exerciseMaterialWindow(check);
    testCancellation();
    testRepeatedMeshMaterials();
    testPrioritizedMaterials();
    testVisibleDemand();
    testMaterialFairness();
    testMaterialCursorPriority();
    testMaterialVisibilitySampling();
    testMaterialDemandOverflow();
    testMaterialUploadOrder(1);
    testMaterialUploadOrder(8);
    testDeferredMeshRetirement();
    testMaterialFilterBoundary();
    std::cout << "Material streaming and BC4/BC5 tests passed\n";
}
