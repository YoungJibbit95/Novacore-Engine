#pragma once

#include "novacore/render/Renderer.hpp"

#include <algorithm>
#include <chrono>
#include <cstdio>
#include <span>
#include <vector>

namespace novacore::render::detail {

// Optional A/B trace. Timestamp queries retire in a different frame from
// the corresponding scene. Join by submission ID, including across switches.
class HistoryProfile final {
public:
    using Clock = std::chrono::steady_clock;
    struct Shadow {
        RenderCamera3D camera{};
        math::Vec3 sun{};
        float distance{};
        std::uint32_t requested{}, active{}, resolution{};
        std::uint64_t depthBytes{}, casterDraws{}, dynamicDraws{}, indices{};
        double depthMs{}, worldMs{};
        bool irradianceRequested{}, irradianceActive{};
        std::uint64_t irradianceBytes{}, irradianceUpload{};
        double materialCpuUs{};
    };
    struct Hdr {
        bool linear{};
        std::uint32_t flags{};
        std::uint64_t bytes{};
        std::uint32_t displayWidth{}, displayHeight{};
        double resolveMs{};
    };
    struct Lighting {
        RenderCamera3D camera{};
        float dusk{}, sunHeight{};
        std::uint32_t lights{}, downlights{};
    };
    struct Geometry {
        RenderCamera3D camera{};
        std::uint64_t indices{}, saved{}, rejectedIndices{};
        std::uint32_t candidates{}, rejected{}, occluded{}, joined{};
        bool dense{}, compact{}, ready{};
        double worldMs{};
    };
    enum class Mode { Height, Mist, Fallback, Budget, Inactive };
    struct Pose {
        std::uint64_t indices{}, copiedBytes{}, residentBytes{};
        unsigned draws{};
    };
    struct Sample {
        std::uint64_t id;
        std::uint32_t width, height;
        Mode mode;
        double presentIntervalMs;
        double gpuMs{}, historyMs{};
        bool depthRequested{}, depthCaptured{}, uploadBacklog{};
        std::uint32_t draws{}, indices{};
        double reflectionMs{}, opaqueMs{};
        bool terrainLayers{};
        std::uint32_t paths{};
        Hdr hdr{};
        Lighting lighting{};
        Pose pose{};
        unsigned contacts{};
        std::uint64_t historyBytes{};
    };

    void start(bool history, bool water = false, bool terrain = false, bool hdr = false, bool lighting = false,
               bool geometry = false, bool shadows = false, bool irradiance = false) {
        *this = {};
        history_ = history;
        water_ = water;
        terrain_ = terrain;
        hdr_ = hdr;
        lighting_ = lighting;
        geometry_ = geometry;
        irradiance_ = irradiance;
        shadows_ = shadows || irradiance;
        if (shadows_) shadowRows_.reserve(capacity);
        if (geometry_) geometryRows_.reserve(capacity);
        if (enabled()) samples_.reserve(capacity);
    }
    [[nodiscard]] bool enabled() const { return history_ || water_ || terrain_ || hdr_ || lighting_ || geometry_ || shadows_; }
    [[nodiscard]] bool shadowsEnabled() const { return shadows_; }
    [[nodiscard]] bool irradianceEnabled() const { return irradiance_; }
    void captureIrradiance(bool requested, bool active, std::uint64_t reserved, std::uint64_t uploaded, double cpuUs) {
        currentShadow_.irradianceRequested = requested;
        currentShadow_.irradianceActive = active;
        currentShadow_.irradianceBytes = reserved;
        currentShadow_.irradianceUpload = uploaded;
        currentShadow_.materialCpuUs = cpuUs;
    }
    [[nodiscard]] std::span<const Shadow> shadowRows() const { return shadowRows_; }
    void captureShadows(const RenderFrameInfo& frame, unsigned active, std::uint64_t bytes,
                        std::uint64_t casters, std::uint64_t dynamic, std::uint64_t indices) {
        const auto& d = frame.directionalShadows;
        currentShadow_ = {frame.camera3D, frame.lighting.sunDirection, d.distance,
                          d.enabled ? d.cascades : 0U, active, d.resolution, bytes, casters, dynamic, indices};
    }
    [[nodiscard]] bool geometryEnabled() const { return geometry_; }
    [[nodiscard]] std::span<const Geometry> geometryRows() const { return geometryRows_; }
    void geometry(const RenderCamera3D& camera, const WorldMeshVisibilityStats& stats,
                  std::uint32_t candidates, bool dense, bool compact) {
        currentGeometry_ = {camera, stats.submittedIndices, stats.lodReducedIndices, 0,
                            candidates, 0, 0, 0, dense, compact, candidates == 0};
    }
    void retireGeometry(std::uint64_t id, std::uint64_t indices, std::uint32_t rejected,
                        std::uint32_t occluded, std::uint32_t joined) {
        if (geometryRows_.empty() || !id) return;
        const auto i = id - samples_.front().id;
        if (i >= geometryRows_.size() || samples_[i].id != id) return;
        auto& row = geometryRows_[i];
        if (indices > row.indices || rejected > row.candidates || occluded > rejected ||
            joined > row.candidates - rejected) return;
        row.rejectedIndices = indices;
        row.rejected = rejected;
        row.occluded = occluded;
        row.joined = joined;
        row.ready = true;
    }
    void hdr(bool linear, std::uint32_t flags, std::uint64_t bytes, std::uint32_t width, std::uint32_t height) {
        currentHdr_ = {linear, flags, bytes, width, height};
    }
    [[nodiscard]] std::span<const Sample> samples() const { return samples_; }

    void prepare(const RenderFrameInfo& frame, bool requested, bool active, bool budgetBlocked,
                 bool uploadBacklog = false) {
        uploadBacklog_ = uploadBacklog;
        depthRequested_ = frame.meshWaterDepthEnabled;
        terrainLayers_ = frame.terrain.enabled;
        paths_ = frame.terrain.pathCount;
        if (lighting_) {
            const auto& l = frame.lighting;
            currentLighting_ = {frame.camera3D, l.duskBlend, l.sunDirection.y};
            for (std::size_t i = 0; i < l.pointLightCount && i < l.pointLights.size(); ++i) {
                if (!(l.pointLights[i].intensity > 0)) continue;
                ++currentLighting_.lights;
                if (l.pointLights[i].downlight) ++currentLighting_.downlights;
            }
        }
        if (active) mode_ = Mode::Mist;
        else if (requested) mode_ = budgetBlocked ? Mode::Budget : Mode::Fallback;
        else mode_ = frame.lighting.heightFog.density > 0 && frame.camera3D.enabled ? Mode::Height : Mode::Inactive;
    }

    void capture(bool depth, std::uint32_t draws, std::uint32_t indices) {
        depthCaptured_ = depth;
        draws_ = draws;
        indices_ = indices;
    }

    void capturePose(Pose stats) { currentPose_ = stats; }
    void captureContact(unsigned quality, std::uint64_t bytes) {
        currentContacts_ = quality;
        historyBytes_ = bytes;
    }

    void presented(std::uint64_t id, std::uint32_t width, std::uint32_t height,
                   bool accepted, Clock::time_point now = Clock::now()) {
        if (!enabled() || samples_.size() == capacity) return;
        const double interval = accepted && last_ != Clock::time_point{}
            ? std::chrono::duration<double, std::milli>(now - last_).count() : 0.;
        last_ = accepted ? now : Clock::time_point{};
        samples_.push_back({id, width, height, mode_, interval, 0., 0.,
                            depthRequested_, depthCaptured_, uploadBacklog_, draws_, indices_, 0., 0., terrainLayers_, paths_,
                            currentHdr_, currentLighting_, currentPose_, currentContacts_, historyBytes_});
        if (geometry_) geometryRows_.push_back(currentGeometry_);
        if (shadows_) shadowRows_.push_back(currentShadow_);
    }

    void retire(const RenderGpuTimings& timing) {
        if (samples_.empty() || !timing.submittedFrame) return;
        const auto index = timing.submittedFrame - samples_.front().id;
        if (index >= samples_.size()) return;
        auto& sample = samples_[index];
        if (sample.id != timing.submittedFrame) return;
        sample.gpuMs = timing.skinningMs + timing.shadowMs + timing.worldMs + timing.postMs + timing.uiMs;
        sample.historyMs = timing.historyMs; // Already included in worldMs.
        sample.reflectionMs = timing.reflectionMs;
        sample.opaqueMs = timing.opaqueMs;
        sample.hdr.resolveMs = sample.hdr.linear ? timing.hdrResolveMs : 0.;
        if (geometry_) geometryRows_[index].worldMs = timing.worldMs;
        if (shadows_) {
            shadowRows_[index].depthMs = timing.shadowMs;
            shadowRows_[index].worldMs = timing.worldMs;
        }
    }

    // Keep file I/O and formatting out of the measured frame loop. A zero
    // interval or total means missing evidence, never a zero-cost frame.
    void writeAndReset(std::FILE* file = stdout) {
        if (shadows_) {
            std::fputs("shadow_profile,submitted,width,height,x,y,z,yaw,pitch,roll,fov,sun_x,sun_y,sun_z,"
                       "range,requested,cascades,resolution,depth_bytes,casters,dynamic,indices,contacts,mist,"
                       "upload_backlog,present_interval_ms,gpu_ms,shadow_ms,world_ms,history_ms\n", file);
            for (std::size_t i = 0; i < samples_.size(); ++i) {
                const auto& s = samples_[i];
                const auto& row = shadowRows_[i];
                const auto& c = row.camera;
                std::fprintf(file, "shadow_profile,%llu,%u,%u,%.9g,%.9g,%.9g,%.9g,%.9g,%.9g,%.9g,%.9g,%.9g,%.9g,"
                                   "%.9g,%u,%u,%u,%llu,%llu,%llu,%llu,%u,%d,%d,%.6f,%.6f,%.6f,%.6f,%.6f\n",
                    static_cast<unsigned long long>(s.id), s.width, s.height, c.position.x, c.position.y,
                    c.position.z, c.yawDegrees, c.pitchDegrees, c.rollDegrees, c.verticalFovDegrees,
                    row.sun.x, row.sun.y, row.sun.z, row.distance, row.requested, row.active, row.resolution,
                    static_cast<unsigned long long>(row.depthBytes), static_cast<unsigned long long>(row.casterDraws),
                    static_cast<unsigned long long>(row.dynamicDraws), static_cast<unsigned long long>(row.indices),
                    s.contacts, s.mode == Mode::Mist, s.uploadBacklog, s.presentIntervalMs, s.gpuMs,
                    row.depthMs, row.worldMs, s.historyMs);
            }
            if (samples_.size() == capacity) std::fputs("shadow_profile_capacity_reached\n", file);
            if (irradiance_) {
                std::fputs("irradiance_profile,submitted,requested,active,storage_bytes,upload_bytes,"
                           "material_cpu_us,opaque_ms,world_ms,gpu_ms,present_interval_ms,upload_backlog\n", file);
                for (std::size_t i = 0; i < samples_.size(); ++i) {
                    const auto& s = samples_[i];
                    const auto& row = shadowRows_[i];
                    std::fprintf(file, "irradiance_profile,%llu,%d,%d,%llu,%llu,%.6f,%.6f,%.6f,%.6f,%.6f,%d\n",
                        static_cast<unsigned long long>(s.id), row.irradianceRequested, row.irradianceActive,
                        static_cast<unsigned long long>(row.irradianceBytes),
                        static_cast<unsigned long long>(row.irradianceUpload), row.materialCpuUs,
                        s.opaqueMs, row.worldMs, s.gpuMs, s.presentIntervalMs, s.uploadBacklog);
                }
            }
        }
        if (geometry_) {
            std::fprintf(file, "geometry_profile,submitted,width,height,x,y,z,yaw,pitch,roll,fov,near,far,"
                               "dense,compact,ready,candidates,rejected,occluded,joined,world_indices,lod_saved,"
                               "rejected_indices,upload_backlog,present_interval_ms,gpu_ms,world_ms,opaque_ms\n");
            for (std::size_t i = 0; i < samples_.size(); ++i) {
                const auto& s = samples_[i];
                const auto& g = geometryRows_[i];
                const auto& c = g.camera;
                std::fprintf(file, "geometry_profile,%llu,%u,%u,%.9g,%.9g,%.9g,%.9g,%.9g,%.9g,%.9g,%.9g,%.9g,"
                                   "%d,%d,%d,%u,%u,%u,%u,%llu,%llu,%llu,%d,%.6f,%.6f,%.6f,%.6f\n",
                    static_cast<unsigned long long>(s.id), s.width, s.height, c.position.x, c.position.y,
                    c.position.z, c.yawDegrees, c.pitchDegrees, c.rollDegrees, c.verticalFovDegrees, c.nearPlane,
                    c.farPlane, g.dense, g.compact, g.ready, g.candidates, g.rejected, g.occluded, g.joined,
                    static_cast<unsigned long long>(g.indices), static_cast<unsigned long long>(g.saved),
                    static_cast<unsigned long long>(g.rejectedIndices), s.uploadBacklog, s.presentIntervalMs,
                    s.gpuMs, g.worldMs, s.opaqueMs);
            }
            if (samples_.size() == capacity) std::fputs("geometry_profile_capacity_reached\n", file);
        }
        if (history_) writeHistory(file);
        if (lighting_) {
            std::fprintf(file, "light_profile,submitted,width,height,world_width,world_height,hdr,flags,"
                               "x,y,z,yaw,pitch,roll,fov,dusk,sun_y,lights,downlights,reflection_draws,"
                               "present_interval_ms,gpu_ms,opaque_ms,reflection_ms,history_ms,hdr_ms\n");
            for (const auto& s : samples_) {
                const auto& v = s.lighting;
                const auto& c = v.camera;
                std::fprintf(file, "light_profile,%llu,%u,%u,%u,%u,%d,%u,%.5f,%.5f,%.5f,%.5f,%.5f,%.5f,%.5f,"
                                   "%.6f,%.6f,%u,%u,%u,%.6f,%.6f,%.6f,%.6f,%.6f,%.6f\n",
                    static_cast<unsigned long long>(s.id), s.hdr.displayWidth, s.hdr.displayHeight,
                    s.width, s.height, s.hdr.linear, s.hdr.flags, c.position.x, c.position.y, c.position.z,
                    c.yawDegrees, c.pitchDegrees, c.rollDegrees, c.verticalFovDegrees, v.dusk, v.sunHeight,
                    v.lights, v.downlights, s.draws, s.presentIntervalMs, s.gpuMs, s.opaqueMs,
                    s.reflectionMs, s.historyMs, s.hdr.resolveMs);
            }
            if (samples_.size() == capacity) std::fputs("light_profile_capacity_reached\n", file);
        }
        if (hdr_) {
            std::fprintf(file, "hdr_profile,submitted,width,height,world_width,world_height,linear_hdr,flags,"
                               "device_bytes,present_interval_ms,gpu_ms,hdr_ms\n");
            for (const auto& s : samples_)
                std::fprintf(file, "hdr_profile,%llu,%u,%u,%u,%u,%d,%u,%llu,%.6f,%.6f,%.6f\n",
                    static_cast<unsigned long long>(s.id), s.hdr.displayWidth, s.hdr.displayHeight, s.width, s.height,
                    s.hdr.linear, s.hdr.flags, static_cast<unsigned long long>(s.hdr.bytes),
                    s.presentIntervalMs, s.gpuMs, s.hdr.resolveMs);
            if (samples_.size() == capacity) std::fputs("hdr_profile_capacity_reached\n", file);
        }
        if (terrain_) {
            std::fprintf(file, "terrain_profile,submitted,width,height,layers,paths,reflection_draws,indices,"
                              "present_interval_ms,gpu_ms,reflection_ms,opaque_ms,history_ms\n");
            for (const auto& s : samples_)
                std::fprintf(file, "terrain_profile,%llu,%u,%u,%d,%u,%u,%u,%.6f,%.6f,%.6f,%.6f,%.6f\n",
                    static_cast<unsigned long long>(s.id), s.width, s.height, s.terrainLayers,
                    s.paths, s.draws, s.indices, s.presentIntervalMs, s.gpuMs,
                    s.reflectionMs, s.opaqueMs, s.historyMs);
            if (samples_.size() == capacity) std::fputs("terrain_profile_capacity_reached\n", file);
        }
        if (water_) {
            std::fprintf(file, "water_profile,submitted,width,height,mesh_depth,depth_capture,draws,indices,"
                              "present_interval_ms,gpu_ms,reflection_ms,opaque_ms,history_ms\n");
            for (const auto& s : samples_)
                std::fprintf(file, "water_profile,%llu,%u,%u,%d,%d,%u,%u,%.6f,%.6f,%.6f,%.6f,%.6f\n",
                    static_cast<unsigned long long>(s.id), s.width, s.height, s.depthRequested,
                    s.depthCaptured, s.draws, s.indices, s.presentIntervalMs, s.gpuMs,
                    s.reflectionMs, s.opaqueMs, s.historyMs);
            if (samples_.size() == capacity) std::fputs("water_profile_capacity_reached\n", file);
        }
        *this = {};
    }

private:
    void writeHistory(std::FILE* file) const {
        constexpr const char* names[]{"height", "mist", "fallback", "budget", "inactive"};
        std::fprintf(file, "history_profile,submitted,width,height,mode,present_interval_ms,gpu_ms,history_ms\n");
        for (const auto& s : samples_)
            std::fprintf(file, "history_profile,%llu,%u,%u,%s,%.6f,%.6f,%.6f\n",
                static_cast<unsigned long long>(s.id), s.width, s.height, names[static_cast<unsigned>(s.mode)],
                s.presentIntervalMs, s.gpuMs, s.historyMs);
        // Keep the eight-column history profile compatible with captured
        // baselines. Backlogged submissions can be joined by their ID.
        if (std::any_of(samples_.begin(), samples_.end(), [](const Sample& s){ return s.historyBytes != 0; })) {
            std::fputs("history_contact,submitted,quality,history_bytes,history_ms\n", file);
            for (const auto& s : samples_)
                std::fprintf(file, "history_contact,%llu,%u,%llu,%.6f\n",
                             static_cast<unsigned long long>(s.id), s.contacts,
                             static_cast<unsigned long long>(s.historyBytes), s.historyMs);
        }
        if (std::any_of(samples_.begin(), samples_.end(), [](const Sample& s){ return s.pose.residentBytes != 0; })) {
            std::fputs("history_pose,submitted,draws,indices,copy_bytes,resident_bytes\n", file);
            for (const auto& s : samples_)
                std::fprintf(file, "history_pose,%llu,%u,%llu,%llu,%llu\n",
                             static_cast<unsigned long long>(s.id), s.pose.draws,
                             static_cast<unsigned long long>(s.pose.indices),
                             static_cast<unsigned long long>(s.pose.copiedBytes),
                             static_cast<unsigned long long>(s.pose.residentBytes));
        }
        for (const auto& s : samples_) {
            if (s.uploadBacklog)
                std::fprintf(file, "history_upload_backlog,%llu\n", static_cast<unsigned long long>(s.id));
        }
        if (samples_.size() == capacity) std::fputs("history_profile_capacity_reached\n", file);
    }

    static constexpr std::size_t capacity = 32768;
    Pose currentPose_{};
    unsigned currentContacts_{};
    std::uint64_t historyBytes_{};
    bool history_{}, water_{}, depthRequested_{}, depthCaptured_{}, uploadBacklog_{};
    bool terrain_{}, terrainLayers_{};
    bool hdr_{};
    Hdr currentHdr_{};
    bool lighting_{};
    Lighting currentLighting_{};
    bool geometry_{};
    bool shadows_{};
    bool irradiance_{};
    Shadow currentShadow_{};
    std::vector<Shadow> shadowRows_;
    Geometry currentGeometry_{};
    std::vector<Geometry> geometryRows_;
    std::uint32_t paths_{};
    std::uint32_t draws_{}, indices_{};
    Mode mode_ = Mode::Inactive;
    Clock::time_point last_{};
    std::vector<Sample> samples_;
};

} // namespace novacore::render::detail
