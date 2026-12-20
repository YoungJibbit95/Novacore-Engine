#pragma once

#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <vector>

namespace novacore::render::detail {

struct MaterialMipSrgb {
    // Measure linear light in units of one dark sRGB code step. This keeps
    // the linear toe exact and consecutive rounding thresholds >= 1 apart.
    static constexpr double white = 255.0 * 12.92;
    std::array<double, 256> linear;
    std::array<double, 256> threshold;
    std::array<std::uint8_t, static_cast<std::size_t>(white) + 1> lower;

    MaterialMipSrgb() {
        const auto decode = [](double code) {
            const double s = code / 255.0;
            return s <= 0.04045 ? code : white * std::pow((s + 0.055) / 1.055, 2.4);
        };
        for (unsigned i = 0; i < linear.size(); ++i) {
            linear[i] = decode(i);
            threshold[i] = decode(i + 0.5);
        }
        std::uint8_t code = 0;
        for (unsigned i = 0; i < lower.size(); ++i) {
            if (i >= threshold[code]) ++code;
            lower[i] = code;
        }
    }

    [[nodiscard]] std::uint8_t average(std::uint8_t a, std::uint8_t b, std::uint8_t c, std::uint8_t d) const {
        const double mean = (linear[a] + linear[b] + linear[c] + linear[d]) * 0.25;
        const auto code = lower[static_cast<std::size_t>(mean)];
        return static_cast<std::uint8_t>(code + (mean >= threshold[code]));
    }
};

// For even dimensions the linear blit samples the center of each 2x2
// block. Write forward in place, always behind the remaining source texels.
[[nodiscard]] inline bool reduceMaterialBaseMip(std::vector<std::uint8_t>& pixels,
    std::uint32_t& width, std::uint32_t& height, bool srgb) {
    if (!width || !height || width % 2 || height % 2 || pixels.size() % 4 ||
        std::uint64_t{width} * height != pixels.size() / 4) return false;

    const MaterialMipSrgb* table = nullptr;
    if (srgb) {
        static const MaterialMipSrgb lookup;
        table = &lookup;
    }
    const std::size_t row = static_cast<std::size_t>(width) * 4;
    std::size_t dst = 0;
    for (std::size_t y = 0; y < pixels.size(); y += 2 * row) {
        for (std::size_t x = 0; x < row; x += 8) {
            const auto* top = pixels.data() + y + x;
            const auto* bottom = top + row;
            for (unsigned ch = 0; ch < 4; ++ch) {
                const auto a = top[ch], b = top[4 + ch], c = bottom[ch], d = bottom[4 + ch];
                pixels[dst++] = table && ch < 3 ? table->average(a, b, c, d)
                    : static_cast<std::uint8_t>((a + b + c + d + 2) / 4);
            }
        }
    }
    pixels.resize(dst);
    const auto halfHeight = height / 2;
    width /= 2;
    height = halfHeight;
    return true;
}

} // namespace novacore::render::detail
