#pragma once

#include "../../lighting/DirectionalShadowMath.hpp"
#include "novacore/render/LocalIrradiance.hpp"
#include "novacore/render/Renderer.hpp"

#include <cstddef>
#include <cstring>
#include <memory>
#include <span>

namespace novacore::render::detail {

// std430 at set 1, binding 7. Only the header and the live probe prefix
// are published. Shader coordinates are bounded by the validated dimensions.
struct alignas(16) LocalIrradianceHeader final {
    std::array<float, 4> origin, spacing;
    std::array<std::uint32_t, 4> dimensions;
};
static_assert(sizeof(LocalIrradianceHeader) == 48 && offsetof(LocalIrradianceHeader, spacing) == 16 &&
              offsetof(LocalIrradianceHeader, dimensions) == 32);
static_assert(sizeof(decltype(LocalIrradianceField::probes)::value_type) == 16);
inline constexpr std::size_t irradianceSlotBytes = sizeof(LocalIrradianceHeader) + 16 * kLocalIrradianceMaxProbes;
inline constexpr std::size_t irradianceFallbackBytes = sizeof(LocalIrradianceHeader) + 16;

[[nodiscard]] constexpr std::size_t irradianceSlotStride(std::size_t alignment) {
    return (irradianceSlotBytes + alignment - 1) / alignment * alignment;
}

struct IrradianceUpload final {
    bool active = false;
    std::size_t bytes = 0;
};

// One identity per fence slot. A weak reference lets retired worlds release
// their CPU probes even if no subsequent camera frame visits this slot.
struct LocalIrradianceSlot final {
    std::weak_ptr<const LocalIrradianceField> uploaded;

    [[nodiscard]] IrradianceUpload update(std::span<std::byte> destination, const RenderFrameInfo& frame) {
        const auto& field = frame.localIrradiance;
        if (!localIrradianceRequested(frame) || !frame.camera3D.enabled ||
            !validShadowReceiverCamera(frame.camera3D)) return {};
        const auto probes = std::as_bytes(std::span{field->probes});
        const auto size = sizeof(LocalIrradianceHeader) + probes.size();
        if (destination.size() < size) return {};
        if (uploaded.lock() == field) return {true, 0};
        const LocalIrradianceHeader header{field->origin, field->spacing, field->dimensions};
        std::memcpy(destination.data(), &header, sizeof(header));
        std::memcpy(destination.data() + sizeof(header), probes.data(), probes.size());
        uploaded = field;
        return {true, size};
    }
};

} // namespace novacore::render::detail
