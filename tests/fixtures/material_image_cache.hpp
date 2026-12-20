#pragma once

#include "../../engine/src/render/vulkan/materials/MaterialImageCache.hpp"
#include "../../engine/src/render/vulkan/materials/MaterialStreaming.hpp"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <memory>
#include <vector>

namespace novacore::render::test::material_cache {

enum class Format { Srgb, Rgba, MetallicRoughness };
using Bytes = std::vector<std::uint8_t>;
using Source = std::shared_ptr<const Bytes>;
using Check = void (*)(bool, const char*);

struct Image final {
    Source source;
    Format sourceFormat{};
    bool completeMipChain = false;
    detail::MaterialImageAllocation allocation;
};

struct Fixture final {
    Check expect;
    std::shared_ptr<detail::MaterialImageBudget> budget =
        std::make_shared<detail::MaterialImageBudget>(detail::MaterialImageBudget{1024 * 1024});
    detail::MaterialImageCache<Image> cache;
    struct OriginalEntry {
        std::weak_ptr<Image> image;
        std::uint64_t hash;
    };
    std::vector<OriginalEntry> linear;
    std::size_t oldLocks = 0;
    std::size_t formatChecks = 0;

    explicit Fixture(Check check) : expect(check) {}

    std::shared_ptr<Image> add(const Source& bytes, Format format, bool mips, bool reduced = false,
                               bool compressed = false) {
        auto image = std::make_shared<Image>();
        image->source = bytes;
        image->sourceFormat = format;
        image->completeMipChain = mips;
        if (!image->allocation.reserve(budget, 128)) return {};
        cache.publish(image, reduced, compressed);
        linear.push_back({image, detail::imageContentHash(*bytes)});
        return image;
    }

    std::shared_ptr<Image> lookup(const Source& bytes, Format format, detail::MaterialMipRequest request) {
        // The original loop scans live images in publication order and checks
        // the complete payload hash before byte equality. Neither path owns an image.
        std::erase_if(linear, [](const auto& entry) { return entry.image.expired(); });
        const auto hash = detail::imageContentHash(*bytes);
        std::shared_ptr<Image> expected;
        oldLocks = 0;
        for (const auto& entry : linear) {
            ++oldLocks;
            auto image = entry.image.lock();
            if (image && (image->sourceFormat == format ||
                          (format == Format::MetallicRoughness && image->sourceFormat == Format::Rgba)) &&
                request.accepts(image->completeMipChain, image->allocation.reduced()) && entry.hash == hash &&
                detail::sameImageContent(image->source, bytes)) {
                expected = image;
                break;
            }
        }
        formatChecks = 0;
        auto actual = cache.find(bytes, request, budget.get(), [&](Format stored) {
            ++formatChecks;
            return stored == format || (stored == Format::Rgba && format == Format::MetallicRoughness);
        });
        expect(actual == expected, "image selection differs from the original full-hash scan");
        return actual;
    }
};

inline void checkFormats(Check expect, const Bytes& png) {
    Fixture fixture(expect);
    auto encoded = std::make_shared<const Bytes>(png);
    auto copy = std::make_shared<const Bytes>(png);
    auto reduced = fixture.add(encoded, Format::Rgba, true, true, true);
    auto base = fixture.add(copy, Format::MetallicRoughness, false);
    auto complete = fixture.add(copy, Format::Rgba, true);
    auto color = fixture.add(encoded, Format::Srgb, true);
    expect(fixture.lookup(copy, Format::MetallicRoughness, {true, true}) == reduced,
           "older compatible RGBA beats a later full-resolution image with a shared source pointer");
    expect(fixture.lookup(encoded, Format::MetallicRoughness, {false, false}) == base,
           "non-mip sampler requires original level zero");
    expect(fixture.lookup(encoded, Format::MetallicRoughness, {true, false}) == complete,
           "shared AO/MR request requires a complete unreduced chain");
    expect(fixture.lookup(copy, Format::Rgba, {false, false}) == complete,
           "packed metallic/roughness cannot satisfy a red-channel request");
    expect(fixture.lookup(copy, Format::Srgb, {true, false}) == color, "linear and sRGB are not interchangeable");
    expect(fixture.budget->cachedImages == 4 && fixture.budget->used == 512 &&
           fixture.budget->reducedImages == 1 && fixture.budget->compressedImages == 1,
           "lookups must not change image accounting");
    reduced.reset();
    base.reset();
    expect(fixture.lookup(encoded, Format::MetallicRoughness, {true, true}) == complete &&
           fixture.budget->cachedImages == 2 && !fixture.budget->compressedImages && !fixture.budget->reducedImages,
           "retirement did not reveal the next compatible entry");
    fixture.cache.clear();
    fixture.linear.clear();
    expect(!fixture.lookup(copy, Format::Srgb, {true, false}) && fixture.budget->used == 256,
           "shutdown must unlink without destroying images held by descriptors");
}

inline void checkCollisionAndQuota(Check expect) {
    Fixture fixture(expect);
    Bytes bytes(1024, 17);
    auto original = std::make_shared<const Bytes>(bytes);
    bytes.back() = 44;
    auto altered = std::make_shared<const Bytes>(bytes);
    expect(detail::materialImageTag(*original) == detail::materialImageTag(*altered),
           "fixture must exercise identical routing tags");
    detail::MaterialStreamBudget quota{1};
    const auto load = [&](const Source& source) -> std::shared_ptr<Image> {
        if (auto hit = fixture.lookup(source, Format::Srgb, {true, false})) return hit;
        if (!quota.startImage()) return {};
        return fixture.add(source, Format::Srgb, true);
    };
    auto first = load(original);
    expect(first && load(std::make_shared<const Bytes>(*original)) == first && !quota.deferred && quota.used == 1,
           "equal content from another import consumes no second image");
    expect(!load(altered) && quota.deferred && quota.deferrals == 1 && fixture.budget->cachedImages == 1,
           "a changed byte outside the probe must defer instead of aliasing the old image");
    quota.beginFrame();
    auto second = load(altered);
    expect(second && first != second && load(original) == first && load(altered) == second,
           "deferred collision did not resume against the right payload");
    std::weak_ptr<const Bytes> retired = original;
    original.reset();
    first.reset();
    expect(retired.expired() && fixture.budget->used == 128, "the weak index retained encoded data or image memory");
    quota.beginFrame();
    fixture.budget->limit = 128;
    bytes.front() = 1;
    auto third = std::make_shared<const Bytes>(bytes);
    expect(!load(third) && quota.used == 1 && fixture.budget->rejected == 1 && load(altered) == second,
           "failed allocation published an image or blocked an existing hit");
    second.reset();
    quota.beginFrame();
    auto retry = load(third);
    expect(retry && fixture.budget->cachedImages == 1 && quota.used == 1, "failed image poisoned a later retry");
    retry.reset();
    expect(!fixture.budget->cachedImages && !fixture.budget->used, "last owner did not release its budget");
}

inline void checkProbeBoundaries(Check expect) {
    Fixture fixture(expect);
    for (const std::size_t length : {1U, 63U, 64U, 65U, 66U, 1024U * 1024U}) {
        Bytes payload(length, 27);
        const auto image = fixture.add(std::make_shared<const Bytes>(payload), Format::Srgb, true);
        expect(fixture.lookup(std::make_shared<const Bytes>(payload), Format::Srgb, {true, true}) == image,
               "probe boundary lost an equal payload");
        payload.front() ^= 1U;
        expect(!fixture.lookup(std::make_shared<const Bytes>(payload), Format::Srgb, {true, true}),
               "probe boundary aliased different content");
    }
    expect(fixture.budget->used == 0, "expired source remained pinned across image sizes");
}

inline void checkGrowthAndRetirement(Check expect) {
    Fixture fixture(expect);
    std::vector<std::shared_ptr<Image>> live;
    // Same sampled bytes, distinct lengths. Every 256th entry shares a
    // bucket. Grow the backing vector, then retire heads, middles and tails.
    for (std::size_t i = 0; i < 768; ++i) {
        live.push_back(fixture.add(std::make_shared<const Bytes>(128 + i, std::uint8_t{9}), Format::Rgba, true));
    }
    expect(fixture.lookup(live.back()->source, Format::Rgba, {true, false}) == live.back() &&
           fixture.oldLocks == live.size() && fixture.formatChecks == 1,
           "an exact tag should lock only its candidate after vector growth");
    std::cout << "Image lookup, linear locks / indexed format checks: " << fixture.oldLocks
              << " / " << fixture.formatChecks << '\n';
    for (std::size_t index : {0U, 257U, 514U}) live[index].reset();
    for (const auto& image : live) {
        if (image) expect(fixture.lookup(image->source, Format::Rgba, {false, false}) == image,
                          "compaction lost a live chain entry");
    }
    auto next = fixture.add(std::make_shared<const Bytes>(128 + 768, std::uint8_t{9}), Format::Rgba, true);
    expect(fixture.lookup(next->source, Format::Rgba, {true, false}) == next,
           "append to a rebuilt chain failed");
    live.clear();
    expect(fixture.lookup(next->source, Format::Rgba, {true, false}) == next &&
           fixture.budget->cachedImages == 1 && fixture.budget->used == 128,
           "mass retirement left stale links or strong cache ownership");
}

} // namespace novacore::render::test::material_cache
