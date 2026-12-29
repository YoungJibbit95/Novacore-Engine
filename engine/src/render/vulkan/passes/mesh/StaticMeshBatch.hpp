#pragma once

#include "../../../visibility/CameraCulling.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <limits>

namespace novacore::render::detail {

// Reject distant side-plane misses before computing two trigonometric
// rotations and transforming the box. In each world axis the maximum
// displacement from the pivot is bounded by the scaled local L1 radius,
// independent of rotation, nonuniform scaling, pivot offset or mirroring.
// Pad for transform and plane roundoff. Untrusted data takes the usual path.
[[nodiscard]] inline bool outsideMeshSides(const CameraFrustum& frustum, const CameraBounds& local,
                                            math::Vec3 position, math::Vec3 scale, bool grass) {
    if (!frustum.valid || !local.valid) return false;
    const auto& c = local.center;
    const auto& e = local.extent;
    const float reach = (std::abs(c.x) + e.x) * std::abs(scale.x) +
                        (std::abs(c.y) + e.y) * std::abs(scale.y) +
                        (std::abs(c.z) + e.z) * std::abs(scale.z) + (grass ? 0.70F : 0.F);
    const auto& coefficients = frustum.coefficientScale;
    const float magnitude = (std::abs(position.x) + reach) * coefficients[0] +
                            (std::abs(position.y) + reach) * coefficients[1] +
                            (std::abs(position.z) + reach) * coefficients[2] + coefficients[3];
    const float guard = (1.F + magnitude) * (128.F * std::numeric_limits<float>::epsilon());
    if (!std::isfinite(guard) || !(e.x >= 0 && e.y >= 0 && e.z >= 0)) return false;
    for (unsigned side = 0; side < 2; ++side) {
        const auto& plane = frustum.planes[side];
        const auto& n = plane.absolute;
        const float distance = dotVec3(plane.normal, position) + plane.offset;
        if (distance < -((n.x + n.y + n.z) * reach + guard)) return true;
    }
    return false;
}

// An invalid projection covers everything, so it cannot change draw order.
// A footprint is never used to reject geometry or to choose a coarser LOD.
struct MeshFootprint {
    float left = -1.F, right = 1.F, top = -1.F, bottom = 1.F;

    [[nodiscard]] bool overlaps(const MeshFootprint& other) const {
        return left <= other.right && right >= other.left &&
               top <= other.bottom && bottom >= other.top;
    }
};

// Bound x/w and y/w independently in the actual (jittered) clip transform.
// The local box includes grass displacement. W and each numerator get their
// own floating-point error guard before division, then a full raster pixel.
[[nodiscard]] inline MeshFootprint meshFootprint(const Mat4& clip, const CameraBounds& local,
                                                 float pixelX, float pixelY) {
    const auto& c = local.center;
    const auto& e = local.extent;
    if (!local.valid || !(e.x >= 0 && e.y >= 0 && e.z >= 0)) return {};
    struct Interval { float low, high; };
    const auto range = [&](unsigned row) {
        const math::Vec3 axis{clip.at(row,0), clip.at(row,1), clip.at(row,2)};
        const auto t = clip.at(row,3);
        const auto center = dotVec3(axis, c) + t;
        const auto radius = dotVec3({std::abs(axis.x), std::abs(axis.y), std::abs(axis.z)}, e);
        const auto magnitude = std::abs(axis.x * c.x) + std::abs(axis.y * c.y) +
                               std::abs(axis.z * c.z) + std::abs(t) + radius;
        const auto padded = radius + (1.F + magnitude) * (64.F * std::numeric_limits<float>::epsilon());
        return Interval{center - padded, center + padded};
    };
    const auto w = range(3);
    if (!(w.low > 0) || !std::isfinite(w.high)) return {};
    const auto nearScale = 1.F / w.low, farScale = 1.F / w.high;
    const auto project = [&](unsigned row, float pixel) {
        const auto v = range(row);
        return Interval{v.low * (v.low < 0 ? nearScale : farScale) - pixel,
                        v.high * (v.high > 0 ? nearScale : farScale) + pixel};
    };
    const auto x = project(0, pixelX), y = project(1, pixelY);
    // Limit reordering to whole, finite rectangles. Edge and eye crossings
    // then need no special handling for clipping or viewport rounding.
    if (!(x.low >= -1.F && x.high <= 1.F && y.low >= -1.F && y.high <= 1.F)) return {};
    return {x.low, x.high, y.low, y.high};
}

// Pull a draw forward to an earlier matching state only across disjoint
// footprints. Equal-depth surfaces thus keep their original first writer.
// Move small slot indices, never mapped GPU candidates or instance data.
template<class Key, class Draw>
class StaticMeshBatch final {
public:
    static constexpr std::size_t capacity = 24;
    [[nodiscard]] std::size_t size() const { return count_; }

    void push(Key key, MeshFootprint footprint, const Draw& draw) {
        const auto slot = count_;
        entries_[slot] = {key, footprint};
        draws_[slot] = draw;
        order_[slot] = static_cast<std::uint8_t>(slot);
        ++count_;
        for (auto i = slot; i > 0; --i) {
            const auto& previous = entries_[order_[i - 1]];
            if (previous.key == key) {
                if (i != slot) {
                    std::move_backward(order_.begin() + i, order_.begin() + slot, order_.begin() + count_);
                    order_[i] = static_cast<std::uint8_t>(slot);
                }
                break;
            }
            if (previous.footprint.overlaps(footprint)) break;
        }
    }

    template<class Emit>
    void flush(Emit&& emit) {
        for (std::size_t i = 0; i < count_; ++i) emit(draws_[order_[i]]);
        count_ = 0;
    }

private:
    struct Entry { Key key; MeshFootprint footprint; };
    std::array<Entry, capacity> entries_;
    std::array<Draw, capacity> draws_;
    std::array<std::uint8_t, capacity> order_;
    std::size_t count_ = 0;
};

} // namespace novacore::render::detail
