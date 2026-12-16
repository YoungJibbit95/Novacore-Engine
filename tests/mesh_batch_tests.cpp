#include "../engine/src/render/vulkan/passes/mesh/MeshInstanceBatch.hpp"
#include <cstdint>

namespace {
struct Span {
    std::uint64_t buffer, offset;
    std::uint32_t count;
};

constexpr bool adjacentDrawsKeepOrder() {
    using novacore::render::detail::extendMeshInstanceBatch;
    constexpr int same = 1;
    constexpr int other = 2;
    constexpr std::size_t commandBytes = 20;
    Span batch{1, 100, 1};
    const auto extend = [&](Span next, int nextState) {
        return extendMeshInstanceBatch(batch, same, next, nextState, commandBytes);
    };
    if (!extend({1, 120, 3}, same) || batch.count != 4) return false;
    if (extend({1, 180, 1}, other) || extend({2, 180, 1}, same)) return false;
    if (extend({1, 200, 1}, same) || extend({1, 160, 1}, same) || extend({1, 180, 0}, same)) return false;
    if (!extend({1, 180, 1}, same) || batch.count != 5 || batch.offset != 100) return false;
    batch.count = 0;
    return !extend({1, 100, 1}, same);
}
static_assert(adjacentDrawsKeepOrder());
} // namespace

int main() { return adjacentDrawsKeepOrder() ? 0 : 1; }
