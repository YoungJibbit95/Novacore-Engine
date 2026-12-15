#include "MaterialBlockCompression.hpp"

#include <algorithm>
#include <bit>

namespace novacore::render::detail {
namespace {

// UNORM eight-entry mode, with the maximum first. Interpolate the error in
// sevenths of a code value so the test is independent of CPU rounding mode.
bool encodeChannel(std::span<const std::uint8_t> pixels, std::uint32_t width, std::uint32_t height,
                   std::uint32_t channels, std::uint32_t channel, std::uint32_t x, std::uint32_t y,
                   std::uint8_t* output, std::uint64_t& squaredError) {
    std::array<std::uint8_t, 16> samples{};
    for (unsigned row = 0; row < 4; ++row) {
        const auto start = std::min(y + row, height - 1) * width;
        for (unsigned col = 0; col < 4; ++col) {
            const auto texel = start + std::min(x + col, width - 1);
            samples[4 * row + col] = pixels[channels * texel + channel];
        }
    }
    const auto [low, high] = std::ranges::minmax(samples);
    output[0] = high;
    output[1] = low;
    const unsigned range = high - low;
    std::uint64_t indices = 0;
    if (range) {
        for (unsigned i = 0; i < samples.size(); ++i) {
            const unsigned distance = 7U * (high - samples[i]);
            const unsigned step = (distance + range / 2) / range;
            const unsigned index = step == 0 ? 0 : step == 7 ? 1 : step + 1;
            indices |= std::uint64_t{index} << (3 * i);
            const int error = static_cast<int>(step * range) - static_cast<int>(distance);
            if (error * error > 14 * 14 * 49) return false;
            // Padded texels on the right and bottom do not enter the quality metric.
            if (x + i % 4 < width && y + i / 4 < height) squaredError += error * error;
        }
    }
    for (unsigned i = 0; i < 6; ++i) output[2 + i] = static_cast<std::uint8_t>(indices >> (8 * i));
    return true;
}

// Match the existing linear 2x2 blit for powers of two. Use uncompressed
// texels to avoid compounding quantization and reuse the scratch buffer.
void reduce(std::span<const std::uint8_t> pixels, std::uint32_t width, std::uint32_t height,
            std::uint32_t channels, std::vector<std::uint8_t>& scratch) {
    const auto cols = std::max(1U, width / 2);
    const auto rows = std::max(1U, height / 2);
    if (scratch.empty()) scratch.resize(rows * cols * channels);
    const auto dx = width > 1 ? channels : 0U;
    const auto dy = height > 1 ? width * channels : 0U;
    std::size_t out = 0;
    for (unsigned y = 0; y < rows; ++y) {
        for (unsigned x = 0; x < cols; ++x) {
            for (unsigned c = 0; c < channels; ++c) {
                const auto i = (2 * y * width + 2 * x) * channels + c;
                const int sum = pixels[i] + pixels[i + dx] + pixels[i + dy] + pixels[i + dx + dy];
                scratch[out++] = static_cast<std::uint8_t>((sum + 2) / 4);
            }
        }
    }
}

} // namespace

std::optional<MaterialBlocks> compressMaterialBlocks(std::span<const std::uint8_t> pixels, std::uint32_t width,
                                                      std::uint32_t height, std::uint32_t channels, bool mips) {
    const auto texels = std::uint64_t{width} * height;
    // Same 16 MP ceiling as the decoder. Skip tiny maps where the driver
    // allocation granularity and the padded mip tail eat most of the saving.
    if ((channels != 1 && channels != 2) || texels < 4096 || texels > 16U * 1024 * 1024 ||
        pixels.size() != texels * channels ||
        (mips && (!std::has_single_bit(width) || !std::has_single_bit(height)))) return std::nullopt;

    MaterialBlocks result;
    std::size_t bytes = 0;
    for (auto w = width, h = height;; w = std::max(1U, w / 2), h = std::max(1U, h / 2)) {
        result.levels[result.count++] = {bytes, w, h};
        bytes += ((w + 3) / 4) * ((h + 3) / 4) * 8 * channels;
        if (!mips || (w == 1 && h == 1)) break;
    }
    if (bytes >= pixels.size()) return std::nullopt;
    result.bytes.resize(bytes);
    std::vector<std::uint8_t> scratch;
    std::array<std::uint64_t, 2> error{};
    std::uint64_t samples = 0;
    for (unsigned level = 0; level < result.count; ++level) {
        const auto [offset, w, h] = result.levels[level];
        auto* out = result.bytes.data() + offset;
        for (unsigned y = 0; y < h; y += 4) {
            for (unsigned x = 0; x < w; x += 4) {
                for (unsigned c = 0; c < channels; ++c, out += 8) {
                    if (!encodeChannel(pixels, w, h, channels, c, x, y, out, error[c])) return std::nullopt;
                }
            }
        }
        samples += w * h;
        // No more than 3/255 RMS per channel across the chain so far.
        if (std::max(error[0], error[1]) > samples * 9 * 49) return std::nullopt;
        if (level + 1 < result.count) {
            reduce(pixels, w, h, channels, scratch);
            pixels = scratch;
        }
    }
    return result;
}

} // namespace novacore::render::detail
