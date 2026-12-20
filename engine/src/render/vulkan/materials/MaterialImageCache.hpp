#pragma once

#include "../../materials/MaterialTextureMath.hpp"

#include <algorithm>
#include <array>
#include <cassert>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <span>
#include <vector>

namespace novacore::render::detail {

// A routing hint, never image identity. Inspect a bounded window away from
// common file headers and trailers, even on a miss before the stream quota.
// Equal payloads always share a tag. Collisions still require exact equality.
inline constexpr std::size_t kMaterialImageProbeBytes = 64;

[[nodiscard]] inline std::uint64_t materialImageTag(std::span<const std::uint8_t> bytes) {
    const auto length = std::min(bytes.size(), kMaterialImageProbeBytes);
    const auto sample = bytes.subspan((bytes.size() - length) / 2, length);
    return imageContentHash(sample) ^ (std::uint64_t{bytes.size()} * 1099511628211ULL);
}

// Device-local weak index of uploaded glTF images. The first compatible
// upload wins, including when a later upload offers a different base mip.
// Only successful publication grows storage. No per-bucket allocations.
template <typename Image>
class MaterialImageCache final {
public:
    using Source = std::shared_ptr<const std::vector<std::uint8_t>>;

    template <typename AcceptFormat>
    [[nodiscard]] std::shared_ptr<Image> find(const Source& source, MaterialMipRequest request,
                                              const MaterialImageBudget* budget, AcceptFormat accepts) {
        if (!source || source->empty()) return {};
        // Each published image owns exactly one mark on this device budget.
        // Defaults, the sky and unfinished transfers carry no such mark.
        if (!budget || budget->cachedImages < entries_.size()) prune();
        if (entries_.empty()) return {};

        const auto tag = materialImageTag(*source);
        auto link = bucket(tag).first;
        while (link) {
            const auto& entry = entries_[link - 1];
            link = entry.next;
            if (entry.tag != tag) continue;
            auto image = entry.image.lock();
            if (image && accepts(image->sourceFormat) &&
                request.accepts(image->completeMipChain, image->allocation.reduced()) &&
                sameImageContent(image->source, source)) {
                return image;
            }
        }
        return {};
    }

    // The texture owns the immutable encoded bytes. Append before committing
    // the budget mark so failed vector growth leaves both index and mark intact.
    void publish(const std::shared_ptr<Image>& image, bool reduced, bool compressed) {
        assert(image && image->source && !image->source->empty());
        entries_.push_back({image, materialImageTag(*image->source), 0});
        append(entries_.size() - 1);
        image->allocation.markCached(reduced, compressed);
    }

    void clear() noexcept {
        entries_.clear();
        buckets_ = {};
    }

private:
    // One-based links keep zero as the empty sentinel across vector growth.
    struct Entry {
        std::weak_ptr<Image> image;
        std::uint64_t tag;
        std::size_t next;
    };
    struct Bucket {
        std::size_t first = 0;
        std::size_t last = 0;
    };
    std::array<Bucket, 256> buckets_{};
    std::vector<Entry> entries_;

    Bucket& bucket(std::uint64_t tag) noexcept {
        return buckets_[tag % buckets_.size()];
    }

    void append(std::size_t index) noexcept {
        auto& entry = entries_[index];
        auto& chain = bucket(entry.tag);
        entry.next = 0;
        if (chain.last) entries_[chain.last - 1].next = index + 1;
        else chain.first = index + 1;
        chain.last = index + 1;
    }

    void prune() {
        std::erase_if(entries_, [](const Entry& entry) { return entry.image.expired(); });
        buckets_ = {};
        for (std::size_t i = 0; i < entries_.size(); ++i) append(i);
    }
};

} // namespace novacore::render::detail
