// Standalone C++23 test driver. The generated include contains the real
// production compactor, executed once per lane with two explicit rendezvous.
#include "MeshCullBatch.hpp"
#include "MeshHiZ.hpp"
#include "MeshInstanceBatch.hpp"

#include <array>
#include <bit>
#include <coroutine>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <memory>
#include <optional>
#include <stdexcept>
#include <string>
#include <utility>

#if defined(MESH_TEST_VULKAN)
#include "mesh_instance_dispatch.hpp"
#endif

namespace replay {
using namespace novacore::render::detail;
using uint = std::uint32_t;
constexpr uint capacity = kMeshCommandCapacity;
static_assert(capacity == 16384 && kMeshCullGroupSize == 64);
namespace producer {
// Use the actual comparison of the private graphics state, with lightweight
// identities in place of driver handles. No graphics library on the CPU path.
using VkPipeline = std::uintptr_t;
using VkBuffer = std::uintptr_t;
struct VulkanMaterialTextures { struct Asset {}; };
#include "mesh_batch_state.inc"
}

struct uvec2 {
    uint x, y;
    uvec2() = default;
    uvec2(uint a, uint b) : x(a), y(b) {}
    uint operator[](uint i) const { return i == 0 ? x : y; }
    bool operator==(const uvec2&) const = default;
};
struct uvec4 {
    uint x, y, z, w;
    explicit uvec4(uint a = 0) : x(a), y(a), z(a), w(a) {}
    uvec4(uint a, uint b, uint c, uint d) : x(a), y(b), z(c), w(d) {}
};
struct IndexedCommand {
    uint indexCount, instanceCount, firstIndex;
    int vertexOffset;
    uint firstInstance;
    IndexedCommand() = default;
    IndexedCommand(uint n, uint instances, uint first, int offset, uint instance)
        : indexCount(n), instanceCount(instances), firstIndex(first), vertexOffset(offset), firstInstance(instance) {}
    bool operator==(const IndexedCommand&) const = default;
};
struct Input {
    MeshCullHeader dispatch;
    MeshRunStarts starts;
    std::array<MeshCullCandidate, capacity> draws;
};
struct Output {
    std::array<IndexedCommand, capacity> commands;
    std::array<uint, capacity> counts;
};
using Diagnostics = std::array<uvec2, capacity>;
static_assert(sizeof(uvec2) == 8 && sizeof(IndexedCommand) == 20 && offsetof(Input, draws) == 2064);
static_assert(offsetof(Output, counts) == capacity * 20 && sizeof(Output) == capacity * 24);
Input input;
MeshHiZPacket depth;
Output expected, actual;
Diagnostics decisions, expectedDiagnostics, actualDiagnostics;
auto& commands = actual.commands;
auto& drawCounts = actual.counts;
auto& rejections = actualDiagnostics;
uvec4 dispatchAndCount;
uint flags;
uint cases;

void require(bool ok, const std::string& reason) {
    if (!ok) throw std::runtime_error("case " + std::to_string(cases) + ": " + reason);
}

// CPU scope starts after the visibility decision. Use captured rejections
// directly, or exact synthetic classifications also exercised by Vulkan.
struct Candidate { uint clip, center, extent; uvec4 draw; };
struct {
    Candidate operator[](uint i) const {
        const auto& d = input.draws.at(i);
        return {i, 0, 0, {d.firstIndex, d.indexCount, d.firstInstance, d.cull}};
    }
} candidates;
struct {
    uvec2 operator[](uint g) const {
        return {input.starts.at(2 * g), input.starts.at(2 * g + 1)};
    }
} runStarts;
bool outside(Candidate p) { return decisions[p.clip].x && !decisions[p.clip].y; }
bool meshHiZOccluded(uint i, uint, uint) { return decisions[i].y != 0; }
int findLSB(uint x) { return x ? std::countr_zero(x) : -1; }
int findMSB(uint x) { return 31 - std::countl_zero(x); }
uint bitCount(uint x) { return static_cast<uint>(std::popcount(x)); }
void atomicOr(uint& dest, uint bits) { dest |= bits; }

struct Lane {
    struct promise_type {
        Lane get_return_object() { return Lane{std::coroutine_handle<promise_type>::from_promise(*this)}; }
        std::suspend_always initial_suspend() noexcept { return {}; }
        std::suspend_always final_suspend() noexcept { return {}; }
        void return_void() noexcept {}
        void unhandled_exception() { throw; }
    };
    using Handle = std::coroutine_handle<promise_type>;
    Handle point;
    explicit Lane(Handle h) : point(h) {}
    Lane(const Lane&) = delete;
    Lane(Lane&& other) noexcept : point(std::exchange(other.point, Handle{})) {}
    ~Lane() { if (point) point.destroy(); }
};

namespace control {
uint visibleMask[2];
#define NOVACORE_MESH_INSTANCE_RUNS 0
#include "mesh_runs.inc"
#undef NOVACORE_MESH_INSTANCE_RUNS
}
namespace trial {
uint visibleMask[2];
#define NOVACORE_MESH_INSTANCE_RUNS 1
#if !defined(MESH_TEST_VULKAN)
// Standalone CPU checks also exercise the shipping dense diagnostic bit.
// The four archived Vulkan overlays use the original diagnostic contract.
#define NOVACORE_MESH_LINK_STATS 1
#endif
#include "mesh_runs.inc"
#undef NOVACORE_MESH_INSTANCE_RUNS
#undef NOVACORE_MESH_LINK_STATS
}

void simulate(bool combine) {
    const auto& h = input.dispatch;
    dispatchAndCount = uvec4(h.x, h.y, h.z, h.count);
    auto invoke = combine ? trial::dispatch : control::dispatch;
    const uint phases = flags & 2u ? 3u : 1u;
    for (uint group = 0; group < h.x; ++group) {
        std::array<std::optional<Lane>, 64> lanes;
        for (uint i = 0; i < 64; ++i) lanes[i].emplace(invoke(64 * group + i));
        for (uint phase = 0; phase < phases; ++phase) {
            for (uint i = 0; i < 64; ++i) {
                // Every odd stride permutes the 64 lanes. Vary order at both barriers.
                const uint lane = (i * (11 + 2 * phase) + cases + 7 * group + phase) & 63u;
                auto handle = lanes[lane]->point;
                handle.resume();
                if (handle.done() != (phase + 1 == phases)) require(false, "non-uniform barrier");
            }
        }
    }
}

bool starts(uint i) { return (input.starts[i / 32] & (1u << (i % 32))) != 0; }
struct Work {
    uint records{}, visible{}, calls{};
    std::uint64_t indices{};
};

// Independent scalar oracle. Walk original slots, never compacted neighbors.
// Count records per API call, including an explicit zero for fully culled runs.
Work reference(bool combine) {
    Work work;
    uint base = 0;
    bool adjacent = false;
    for (uint i = 0; i < input.dispatch.count; ++i) {
        const auto& d = input.draws[i];
        const bool visible = !decisions[i].x;
        if (flags & 1u) expectedDiagnostics[i] = decisions[i];
        work.visible += visible;
        if (visible) work.indices += d.indexCount;
        const IndexedCommand cmd{d.indexCount, uint(visible), d.firstIndex, 0, d.firstInstance};
        if (!(flags & 2u)) {
            expected.commands[i] = cmd;
            ++work.records;
            continue;
        }
        if (i % 64 == 0 && !starts(i)) require(false, "missing workgroup start");
        if (starts(i)) {
            base = i;
            expected.counts[base] = 0;
            adjacent = false;
            ++work.calls;
        }
        if (!visible) {
            adjacent = false;
            continue;
        }
        auto& count = expected.counts[base];
        if (combine && adjacent && d.indexCount && d.firstInstance < capacity) {
            const auto& previous = input.draws[i - 1];
            if (previous.indexCount == d.indexCount && previous.firstIndex == d.firstIndex &&
                std::uint64_t(previous.firstInstance) + 1 == d.firstInstance) {
                ++expected.commands[base + count - 1].instanceCount;
#if !defined(MESH_TEST_VULKAN)
                if (flags & 1u) expectedDiagnostics[i] = {0, 2};
#endif
                continue;
            }
        }
        expected.commands[base + count++] = cmd;
        adjacent = true;
        ++work.records;
    }
    return work;
}

void compare(const char* variant) {
    // Include untouched counts, every unused command tail and disabled counters.
    if (std::memcmp(&actual, &expected, sizeof(Output)) == 0 &&
        std::memcmp(&actualDiagnostics, &expectedDiagnostics, sizeof(Diagnostics)) == 0) return;
    for (uint i = 0; i < capacity; ++i) {
        const auto where = std::string(variant) + " at slot " + std::to_string(i);
        require(actual.counts[i] == expected.counts[i], "draw count " + where);
        require(actual.commands[i] == expected.commands[i], "command " + where);
        require(actualDiagnostics[i] == expectedDiagnostics[i], "diagnostics " + where);
    }
    require(false, "unexpected padding");
}

// Expand only the records the indirect Count call will consume. This is a
// second check independent of the oracle's choice of command boundaries.
void expand(const Work& work) {
    if (!(flags & 2u)) return;
    uint instances = 0;
    std::uint64_t indices = 0;
    for (uint base = 0; base < input.dispatch.count;) {
        uint end = base + 1;
        while (end < input.dispatch.count && !starts(end)) ++end;
        uint i = base;
        const uint count = drawCounts[base];
        require(count <= end - base, "stale or overflowing Count");
        for (uint n = 0; n < count; ++n) {
            const auto& cmd = commands[base + n];
            while (i < end && decisions[i].x) ++i;
            require(cmd.instanceCount && cmd.instanceCount <= end - i, "instance crosses Count");
            for (uint j = 0; j < cmd.instanceCount; ++j, ++i) {
                const auto& d = input.draws[i];
                if (decisions[i].x || d.firstIndex != cmd.firstIndex || d.indexCount != cmd.indexCount ||
                    cmd.vertexOffset != 0 || std::uint64_t(cmd.firstInstance) + j != d.firstInstance)
                    require(false, "instance gap, changed geometry or order");
            }
            instances += cmd.instanceCount;
            indices += std::uint64_t(cmd.indexCount) * cmd.instanceCount;
        }
        while (i < end && decisions[i].x) ++i;
        require(i == end, "missing instance");
        base = end;
    }
    require(instances == work.visible && indices == work.indices, "changed index work");
}

#if defined(MESH_TEST_VULKAN)
std::unique_ptr<mesh_test::Dispatch> device;
bool deviceCombine;
#endif

Work exercise(uint settings) {
    flags = settings;
    ++cases;
    Work before{}, after{};
    for (bool combine : {false, true}) {
        const int poison = 0x80 | (cases & 127u);
        std::memset(&expected, poison, sizeof(expected));
        std::memset(&expectedDiagnostics, poison, sizeof(expectedDiagnostics));
        actual = expected;
        actualDiagnostics = expectedDiagnostics;
        const auto work = reference(combine);
        simulate(combine);
        compare(combine ? "CPU trial" : "CPU control");
        expand(work);
#if defined(MESH_TEST_VULKAN)
        if (device && combine == deviceCombine) {
            std::memset(&actual, poison, sizeof(actual));
            std::memset(&actualDiagnostics, poison, sizeof(actualDiagnostics));
            device->run(flags, &input, &actual, &actualDiagnostics, &depth);
            compare(combine ? "Vulkan trial" : "Vulkan control");
        }
#endif
        (combine ? after : before) = work;
    }
    require(before.calls == after.calls && before.visible == after.visible &&
            before.indices == after.indices && before.records >= after.records, "work mismatch");
    return after;
}

void fill(uint n, uint limit = 64) {
    input.dispatch = meshCullHeader(n);
    input.starts.fill(0);
    for (uint i = 0; i < n; i += meshDrawSlice(i, n - i, limit, true)) markMeshRun(input.starts, i);
    for (uint i = 0; i < n; ++i) {
        const CameraBounds bounds{{0, 0, 0.25f}, {0.01f, 0.01f, 0}, true};
        input.draws[i] = meshCullCandidate(identity(), bounds, {6, 12}, i, true);
        decisions[i] = {};
    }
    depth.header = {1, 1920, 1080, 1};
    depth.depth.fill(0.5f);
}
void hide(uint i, bool hiz) {
    auto& d = input.draws.at(i);
    if (hiz) d.center[2] = 0.75f;
    else d.center[0] = 4;
    decisions[i] = {d.indexCount, uint(hiz)};
}

void contracts() {
    using trial::meshInstanceLink;
    const uvec4 key{6, 9, 0, 8}, next{6, 9, 0, 9};
    require(meshInstanceLink({1, 0}, 32, key, next), "word crossing");
    require(!meshInstanceLink({1, 1}, 32, key, next) && !meshInstanceLink({0, 0}, 2, key, next) &&
            !meshInstanceLink({1, 0}, 0, key, next), "invalid start");
    require(!meshInstanceLink({1, 0}, 3, key, {6, 9, 1, 9}) &&
            !meshInstanceLink({1, 0}, 3, key, {5, 9, 0, 9}) &&
            !meshInstanceLink({1, 0}, 3, key, {6, 3, 0, 9}) &&
            !meshInstanceLink({1, 0}, 3, {6, 0, 0, 8}, {6, 0, 0, 9}), "geometry mismatch");
    require(!meshInstanceLink({1, 0}, 1, {6, 9, 0, ~0u}, {6, 9, 0, 0}) &&
            !meshInstanceLink({1, 0}, 1, {6, 9, 0, capacity - 1}, {6, 9, 0, capacity}), "instance overflow");
    for (uint first = 0; first < 64; ++first) {
        for (uint last = first; last < 64; ++last) {
            // Adversarial set bits beyond both ends of a maximal chain.
            MeshRunStarts mask{};
            for (uint j = 0; j < 64; ++j)
                if (j != first && j != last + 1) markMeshRun(mask, j);
            require(trial::meshInstanceCount({mask[0], mask[1]}, first) == last - first + 1,
                    "chain length");
        }
    }
    struct Span { uint buffer, offset, count; };
    producer::VulkanMaterialTextures::Asset material, replacement;
    const producer::MeshBatchState left{1, 2, 3, &material, 4, false, false};
    Span span{1, 0, 2};
    const auto change = [&](auto field, auto value) {
        auto other = left;
        other.*field = value;
        require(!extendMeshInstanceBatch(span, left, Span{1, 40, 1}, other, 20), "state change");
    };
    using State = producer::MeshBatchState;
    change(&State::pipeline, 9u);
    change(&State::vertices, 9u);
    change(&State::indices, 9u); // different resolved LOD or index buffer
    change(&State::material, &replacement);
    change(&State::materialIndex, 9);
    change(&State::panorama, true);
    change(&State::receivesShadow, true);
    require(!extendMeshInstanceBatch(span, left, Span{2, 40, 1}, left, 20) &&
            !extendMeshInstanceBatch(span, left, Span{1, 60, 1}, left, 20) &&
            extendMeshInstanceBatch(span, left, Span{1, 40, 1}, left, 20) && span.count == 3,
            "indirect span continuity");
    const std::pair shadow{2u, 3u};
    require(!extendMeshInstanceBatch(span, shadow, Span{1, 60, 1}, std::pair{9u, 3u}, 20) &&
            !extendMeshInstanceBatch(span, shadow, Span{1, 60, 1}, std::pair{2u, 9u}, 20) &&
            extendMeshInstanceBatch(span, shadow, Span{1, 60, 1}, shadow, 20), "shadow state");
}

void synthetic() {
    contracts();
    fill(64);
    require(exercise(3).records == 1 && commands[0].instanceCount == 64, "full chain");
    fill(131);
    require(exercise(2).records == 3 && commands[128].instanceCount == 3, "group split");
    for (uint cap : {1u, 13u, 31u, 32u, 33u, 63u, 64u, 512u}) {
        fill(129, cap);
        auto w = exercise(3);
        require(w.records == 2 * ((63 + cap) / cap) + 1 && w.records == w.calls, "device limit");
    }
    fill(64);
    for (uint i : {1u, 30u, 31u, 32u, 33u, 63u}) markMeshRun(input.starts, i);
    require(exercise(3).records == 7, "state boundary");
    for (uint i = 0; i < 64; ++i) hide(i, i % 2 == 0);
    require(!exercise(3).records, "all rejected");
    fill(3);
    hide(1, true);
    input.draws[2].firstInstance = 1;
    require(exercise(3).records == 2, "joined across Hi-Z rejection");
    hide(1, false);
    require(exercise(3).records == 2, "joined across frustum rejection");
    fill(5);
    for (uint i = 0; i < 5; ++i) input.draws[i].firstInstance = i < 3 ? 0u : 1u;
    markMeshRun(input.starts, 3); // uninstanced 0/1 reactive bit is per append
    require(exercise(3).records == 5, "uninstanced ranges");
    // A prior full group must not leak membership into the inactive tail.
    // A marked state change at 31 must split two otherwise identical runs.
    fill(98);
    markMeshRun(input.starts, 95);
    for (uint i = 0; i < 98; ++i) {
        input.draws[i].firstInstance = capacity - 98 + i;
        input.draws[i].cull = 1; // shadow-style frustum only
    }
    require(exercise(3).records == 3 && commands[95].instanceCount == 3 &&
            commands[95].firstInstance == capacity - 3, "word crossing at capacity");
    // Separate consecutive appends with repeated firstInstance per range.
    // A rejected range in the middle must not create artificial adjacency.
    fill(6);
    for (uint i = 0; i < 6; ++i) {
        input.draws[i].firstInstance = i / 2;
        input.draws[i].firstIndex = (i % 2) * 12;
    }
    hide(1, false);
    hide(3, false);
    require(exercise(3).records == 4, "joined across hidden ranges");
    fill(9);
    for (uint i = 0; i < 9; ++i) {
        input.draws[i].center[0] = 4;
        input.draws[i].cull = 0; // untrusted bounds remain visible
    }
    require(exercise(2).records == 1, "untrusted bounds");
    fill(68);
    hide(31, false);
    hide(32, true);
    hide(63, true);
    hide(64, false);
    require(exercise(3).records == 3 && commands[0].instanceCount == 31 &&
            commands[1].instanceCount == 30 && commands[64].instanceCount == 3, "edge holes");
    fill(8);
    input.draws[1].firstIndex += 3;
    input.draws[3].indexCount -= 3;
    input.draws[5].firstInstance = 12;
    input.draws[7].firstInstance = 6;
    require(exercise(3).records == 8, "range or instance discontinuity");
    fill(64);
    depth.header[0] = 0;
    for (uint i = 0; i < 64; ++i) input.draws[i].center[2] = 0.75f;
    require(exercise(3).records == 1, "inactive depth packet");
    fill(64);
    for (uint i = 0; i < 64; ++i) if (i % 2) hide(i, true);
    input.starts.fill(0);
    require(exercise(0).records == 64 && exercise(1).records == 64, "fallback changed cardinality");
    fill(capacity);
    require(exercise(3).records == capacity / 64, "capacity");
    fill(1);
    hide(0, true);
    require(!exercise(3).records, "retired slot reuse");
    fill(0);
    exercise(3);
    uint seed = 0x732ea891u;
    auto random = [&] { seed = seed * 1664525u + 1013904223u; return seed >> 8; };
    for (uint round = 0; round < 96; ++round) {
        const uint n = 1 + random() % 345;
        fill(n, 1 + random() % 77);
        for (uint i = 0; i < n; ++i) {
            auto& d = input.draws[i];
            if (random() % 9 == 0) d.firstIndex = 0;
            if (random() % 7 == 0) d.indexCount = 21;
            if (random() % 11 == 0) d.firstInstance = random() % capacity;
            if (random() % 17 == 0) markMeshRun(input.starts, i);
            const uint choice = random() % 8;
            if (choice < 2) hide(i, choice != 0);
            if (choice == 2) d.cull = 0;
        }
        if (!(round & 2u)) input.starts.fill(~0u); // mask not provided on fallback
        exercise(round & 3u);
    }
}

void read(const std::filesystem::path& path, void* dst, std::size_t bytes) {
    require(std::filesystem::file_size(path) == bytes, "unexpected length " + path.string());
    std::ifstream file(path, std::ios::binary);
    file.exceptions(std::ios::failbit | std::ios::badbit);
    file.read(static_cast<char*>(dst), static_cast<std::streamsize>(bytes));
}

void capture(const std::filesystem::path& dir) {
    std::uint64_t stamp{};
    uint n{}, compact{}, calls{};
    std::ifstream receipt(dir / "finished.txt");
    require((receipt >> stamp >> n >> compact >> calls) && n && n <= capacity && compact <= 1, "receipt");
    read(dir / "binding0.bin", &input, offsetof(Input, draws) + n * sizeof(MeshCullCandidate));
    const auto& h = input.dispatch;
    require(h.count == n && h.x == meshCullHeader(n).x && h.y == 1 && h.z == 1, "dispatch");
    read(dir / "binding2.bin", &decisions, n * sizeof(uvec2));
    const auto path = dir / "binding3.bin";
    const auto size = std::filesystem::file_size(path);
    require(size == sizeof(uint) || size == sizeof(depth), "depth packet length");
    read(path, &depth, static_cast<std::size_t>(size));
    require(size == sizeof(depth) || !depth.header[0], "truncated depth packet");
    const auto w = exercise(1u | (compact << 1));
    require(!compact || calls == w.calls, "indirect call count");
    std::cout << "frame " << stamp << " calls " << calls << " visible " << w.visible
              << " records " << w.records << " saved " << ((compact ? w.visible : n) - w.records)
              << " indices " << w.indices << '\n';
}
} // namespace replay

int main(int argc, char** argv) try {
    using namespace replay;
    int next = 1;
#if defined(MESH_TEST_VULKAN)
    require(argc >= 3, "expected SPIR-V path and mode");
    deviceCombine = std::string(argv[2]) == "1";
    device = std::make_unique<mesh_test::Dispatch>();
    device->init(argv[1], {sizeof(input), sizeof(actual), sizeof(actualDiagnostics), sizeof(depth)});
    next = 3;
#endif
    synthetic();
    for (; next < argc; ++next) capture(argv[next]);
    std::cout << "compaction cases " << cases << '\n';
    return 0;
} catch (const std::exception& e) {
    std::cerr << e.what() << '\n';
    return 1;
}
