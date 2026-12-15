#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <span>
#include <optional>
#include <vector>

namespace novacore::render::detail {

// Only material lookups with normalized UVs qualify. A uniform image
// samples identically at every coordinate and every level of its mip chain.
// Compare all bytes including alpha, never just a hash or a few texels.
[[nodiscard]] inline bool uniformRgba(std::span<const std::uint8_t> pixels) {
    return pixels.size() >= 4 && pixels.size() % 4 == 0 &&
           std::memcmp(pixels.data(), pixels.data() + 4, pixels.size() - 4) == 0;
}

// Keep small images on the normal mip and anisotropy path. Collapsing at
// most 4 KiB of base texels offers little benefit after allocation alignment.
[[nodiscard]] inline bool collapseUniformMaterial(std::span<const std::uint8_t> pixels) {
    return pixels.size() > 4096 && uniformRgba(pixels);
}

enum class MaterialChannels { Rgba, GreenBlue };
enum class ScalarChannel { Sample, Zero, One };
using ScalarMapping = std::array<ScalarChannel, 4>;

// A single linear channel is sufficient only when a view swizzle reconstructs
// every required byte. Copies and endpoints also commute with linear mip filtering.
// The GreenBlue contract matches the existing glTF metallic/roughness RG view.
[[nodiscard]] inline std::optional<ScalarMapping> packScalarMaterial(std::vector<std::uint8_t>& rgba,
                                                                     MaterialChannels channels) {
    if (rgba.empty() || rgba.size() % 4 != 0) return std::nullopt;
    const bool mr = channels == MaterialChannels::GreenBlue;
    const std::size_t sample = mr ? 1 : 0;
    const auto alpha = mr ? 255 : rgba[3];
    if (alpha != 0 && alpha != 255) return std::nullopt;

    bool blueCopiesSample = true;
    bool blueConstant = rgba[2] == 0 || rgba[2] == 255;
    for (std::size_t offset = 0; offset < rgba.size(); offset += 4) {
        if (!mr && (rgba[offset] != rgba[offset + 1] || rgba[offset + 3] != alpha)) return std::nullopt;
        blueCopiesSample &= rgba[offset + 2] == rgba[offset + sample];
        blueConstant &= rgba[offset + 2] == rgba[2];
        if (!blueCopiesSample && !blueConstant) return std::nullopt;
    }

    using enum ScalarChannel;
    const auto blue = blueCopiesSample ? Sample : (rgba[2] == 0 ? Zero : One);
    const auto texels = rgba.size() / 4;
    for (std::size_t i = 0; i < texels; ++i) rgba[i] = rgba[4 * i + sample];
    rgba.resize(texels);
    return ScalarMapping{mr ? Zero : Sample, Sample, blue, alpha == 0 ? Zero : One};
}

struct LinearRgConstants final {
    bool blueOne;
    bool alphaOne;
};

// Keep independent occlusion and roughness channels for dielectric ORM maps.
// Fixed endpoints can be reconstructed by the image view after mip filtering.
// Inspect the whole source before modifying any texels.
[[nodiscard]] inline std::optional<LinearRgConstants> packLinearMaterialRg(std::vector<std::uint8_t>& rgba) {
    if (rgba.empty() || rgba.size() % 4 != 0) return std::nullopt;
    const auto blue = rgba[2], alpha = rgba[3];
    if ((blue != 0 && blue != 255) || (alpha != 0 && alpha != 255)) return std::nullopt;
    for (std::size_t offset = 0; offset < rgba.size(); offset += 4) {
        if (rgba[offset + 2] != blue || rgba[offset + 3] != alpha) return std::nullopt;
    }

    const auto texels = rgba.size() / 4;
    for (std::size_t i = 0; i < texels; ++i) {
        rgba[2 * i] = rgba[4 * i];
        rgba[2 * i + 1] = rgba[4 * i + 1];
    }
    rgba.resize(texels * 2);
    return LinearRgConstants{blue == 255, alpha == 255};
}

} // namespace novacore::render::detail
