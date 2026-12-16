#pragma once
#include <cstddef>
namespace novacore::render::detail {
template<class Span, class State>
[[nodiscard]] constexpr bool extendMeshInstanceBatch(Span& current, const State& currentState,
        const Span& next, const State& nextState, std::size_t commandBytes) {
    if (!current.count || !next.count || currentState != nextState || current.buffer != next.buffer ||
        current.offset + commandBytes * current.count != next.offset) return false;
    current.count += next.count;
    return true;
}
} // namespace novacore::render::detail

#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
#include "GpuMeshDraws.hpp"

namespace novacore::render::detail {

// A pending draw records immediately before any incompatible state is bound.
// Coalescing adjacent command spans preserves primitive and submission order.
template<class State>
struct MeshInstanceBatch {
    State state{};
    MeshIndirectSpan span{};

    [[nodiscard]] bool extend(const State& next, MeshIndirectSpan commands) {
        return extendMeshInstanceBatch(span, state, commands, next, sizeof(VkDrawIndexedIndirectCommand));
    }

    void flush(VkCommandBuffer command, GpuMeshDraws* draws) {
        if (span) draws->draw(command, span);
        span = {};
    }
};

} // namespace novacore::render::detail
#endif
