#pragma once

#include "../../../camera/CameraMath.hpp"
#include "../../../visibility/GeometryLod.hpp"

#include <array>
#include <bit>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <vector>

namespace novacore::render::detail {

// CPU state for the primary world view. Submission order changes when the
// game drops placements, so a list offset alone cannot identify an instance.
class MeshLodHistory final {
    struct Placement {
        MeshResourceHandle handle;
        std::array<float, 9> transform;
        bool operator==(const Placement&) const = default;

        [[nodiscard]] std::size_t bucket() const {
            // Only a lookup hint. Compare the entire transform and resource
            // generation before using any tier, even on an exact hash match.
            auto hash = handle.index;
            for (float v : {transform[0], transform[1], transform[2], transform[6]}) {
                hash = (hash ^ std::bit_cast<std::uint32_t>(v)) * 16777619U;
            }
            return (hash ^ (hash >> 16)) % capacity;
        }
    };
    struct Entry {
        std::uint64_t stamp{};
        Placement placement{};
        GeometryLod tier{};
    };
    static constexpr std::size_t capacity = 8192;
    std::vector<Entry> entries_;
    std::uint64_t stamp_{}, serial_{};
    std::uint32_t width_{}, height_{};
    RenderCamera3D camera_{};

public:
    std::size_t matches{}, held{}, changed{};

    void beginWorld(const RenderFrameInfo& frame, std::uint64_t serial,
                    std::uint32_t width, std::uint32_t height) {
        const auto& camera = frame.camera3D;
        const auto axes = cameraFrame(camera);
        const auto previous = cameraFrame(camera_);
        const bool continuous = stamp_ && serial == serial_ + 1 && !frame.resetTemporalHistory &&
            width_ == width && height_ == height && camera.enabled && camera_.enabled &&
            (camera.position - camera_.position).lengthSquared() < 4.0F &&
            std::abs(camera.verticalFovDegrees - camera_.verticalFovDegrees) < 5.0F &&
            camera.nearPlane == camera_.nearPlane && camera.farPlane == camera_.farPlane &&
            dotVec3(axes.forward, previous.forward) > 0.94F && dotVec3(axes.up, previous.up) > 0.94F;
        // Skip a stamp on cuts. Entries are valid for one adjacent frame
        // only, without clearing the table on teleport, resize or reset.
        stamp_ += continuous ? 1 : 2;
        serial_ = serial;
        width_ = width;
        height_ = height;
        camera_ = camera;
        matches = held = changed = 0;
    }

    [[nodiscard]] GeometryLod select(const RenderMesh3D& mesh, ScreenLodChoice choice) {
        if (!choice.valid || !stamp_) return choice.target;
        if (entries_.empty()) entries_.resize(capacity);
        const Placement key{mesh.mesh, {mesh.position.x, mesh.position.y, mesh.position.z,
            mesh.scale.x, mesh.scale.y, mesh.scale.z, mesh.yawDegrees, mesh.pitchDegrees, mesh.rollDegrees}};
        const auto start = key.bucket();
        Entry* free = nullptr;
        for (std::size_t probe = 0; probe < 4; ++probe) {
            auto& entry = entries_[(start + probe) % capacity];
            if (entry.stamp < stamp_ - 1) {
                if (!free) free = &entry;
                continue;
            }
            if (entry.placement != key) continue;
            if (entry.stamp == stamp_) return entry.tier;
            const auto tier = choice.withPrevious(entry.tier);
            ++matches;
            held += tier != choice.target;
            changed += tier != entry.tier;
            entry.stamp = stamp_;
            entry.tier = tier;
            return tier;
        }
        // At capacity preserve existing matches and use today's projection.
        if (free) *free = {stamp_, key, choice.target};
        return choice.target;
    }
};

} // namespace novacore::render::detail
