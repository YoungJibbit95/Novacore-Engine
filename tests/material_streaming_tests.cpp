#include "../engine/src/render/materials/MaterialTextureMath.hpp"
#include "../engine/src/render/vulkan/materials/MaterialBlockCompression.hpp"
#include "../engine/src/render/vulkan/materials/MaterialStreaming.hpp"

#include <algorithm>
#include <array>
#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <memory>
#include <vector>

namespace {
using namespace novacore::render::detail;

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
} // namespace

int main() {
    testBlocks(1);
    testBlocks(2);
    testFallbacks();
    testStreaming();
    testCancellation();
    std::cout << "Material streaming and BC4/BC5 tests passed\n";
}
