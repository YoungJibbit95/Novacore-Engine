#pragma once

#if defined(VK_EXT_present_timing) && defined(VK_KHR_present_id2) && defined(VK_KHR_surface_maintenance1)
#define NOVACORE_VULKAN_HAS_PRESENT_TIMING 1

#include <algorithm>
#include <array>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <vector>

namespace novacore::render::detail {

class VulkanPresentTiming final {
public:
    struct Request final {
        VkPresentId2KHR id{};
        VkPresentTimingsInfoEXT batch{};
        VkPresentTimingInfoEXT item{};
        std::uint64_t submission = 0;
    };

    template<class HasExtension>
    void addInstanceExtensions(std::vector<const char*>& extensions, HasExtension hasExtension) {
        const auto* value = std::getenv("NOVACORE_CAPTURE_PRESENT_TIMING");
        requested_ = value && std::strcmp(value, "1") == 0;
        if (!requested_ || !hasExtension(VK_KHR_GET_SURFACE_CAPABILITIES_2_EXTENSION_NAME)) return;
        const char* maintenance = hasExtension(VK_KHR_SURFACE_MAINTENANCE_1_EXTENSION_NAME)
            ? VK_KHR_SURFACE_MAINTENANCE_1_EXTENSION_NAME : VK_EXT_SURFACE_MAINTENANCE_1_EXTENSION_NAME;
        if (!hasExtension(maintenance)) return;
        for (const char* name : {VK_KHR_GET_SURFACE_CAPABILITIES_2_EXTENSION_NAME, maintenance}) {
            if (std::ranges::none_of(extensions, [name](const char* existing) { return std::strcmp(existing, name) == 0; })) {
                extensions.push_back(name);
            }
        }
        instanceReady_ = true;
    }

    bool prepareDevice(VkPhysicalDevice physical) {
        if (!instanceReady_) return false;
        std::uint32_t count = 0;
        if (vkEnumerateDeviceExtensionProperties(physical, nullptr, &count, nullptr) != VK_SUCCESS) return false;
        std::vector<VkExtensionProperties> extensions(count);
        if (vkEnumerateDeviceExtensionProperties(physical, nullptr, &count, extensions.data()) != VK_SUCCESS) return false;
        if (std::ranges::any_of(deviceExtensions, [&](const char* name) {
                return std::ranges::none_of(extensions, [name](const auto& ext) {
                    return std::strcmp(ext.extensionName, name) == 0;
                });
            })) return false;
        idFeature_.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PRESENT_ID_2_FEATURES_KHR;
        timingFeature_.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_PRESENT_TIMING_FEATURES_EXT;
        timingFeature_.pNext = &idFeature_;
        VkPhysicalDeviceFeatures2 features{};
        features.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_FEATURES_2;
        features.pNext = &timingFeature_;
        vkGetPhysicalDeviceFeatures2(physical, &features);
        deviceEnabled_ = timingFeature_.presentTiming && idFeature_.presentId2;
        timingFeature_.presentAtAbsoluteTime = VK_FALSE;
        timingFeature_.presentAtRelativeTime = VK_FALSE;
        return deviceEnabled_;
    }

    static constexpr std::array<const char*, 3> deviceExtensions{
        VK_KHR_PRESENT_ID_2_EXTENSION_NAME, VK_KHR_CALIBRATED_TIMESTAMPS_EXTENSION_NAME,
        VK_EXT_PRESENT_TIMING_EXTENSION_NAME,
    };

    [[nodiscard]] const void* enabledFeatures() const { return &timingFeature_; }
    [[nodiscard]] bool requested() const { return requested_; }
    void disableDevice() { deviceEnabled_ = false; }

    [[nodiscard]] VkSwapchainCreateFlagsKHR swapchainFlags(VkInstance instance, VkPhysicalDevice physical,
                                                          VkSurfaceKHR surface, VkPresentModeKHR mode) const {
        if (!deviceEnabled_) return 0;
        const auto query = reinterpret_cast<PFN_vkGetPhysicalDeviceSurfaceCapabilities2KHR>(
            vkGetInstanceProcAddr(instance, "vkGetPhysicalDeviceSurfaceCapabilities2KHR"));
        if (!query) return 0;
        VkSurfacePresentModeKHR modeInfo{};
        modeInfo.sType = VK_STRUCTURE_TYPE_SURFACE_PRESENT_MODE_KHR;
        modeInfo.presentMode = mode;
        VkPhysicalDeviceSurfaceInfo2KHR info{};
        info.sType = VK_STRUCTURE_TYPE_PHYSICAL_DEVICE_SURFACE_INFO_2_KHR;
        info.pNext = &modeInfo;
        info.surface = surface;
        VkSurfaceCapabilitiesPresentId2KHR idCaps{};
        idCaps.sType = VK_STRUCTURE_TYPE_SURFACE_CAPABILITIES_PRESENT_ID_2_KHR;
        VkPresentTimingSurfaceCapabilitiesEXT timingCaps{};
        timingCaps.sType = VK_STRUCTURE_TYPE_PRESENT_TIMING_SURFACE_CAPABILITIES_EXT;
        timingCaps.pNext = &idCaps;
        VkSurfaceCapabilities2KHR surfaceCaps{};
        surfaceCaps.sType = VK_STRUCTURE_TYPE_SURFACE_CAPABILITIES_2_KHR;
        surfaceCaps.pNext = &timingCaps;
        if (query(physical, &info, &surfaceCaps) != VK_SUCCESS || !idCaps.presentId2Supported ||
            !timingCaps.presentTimingSupported || !(timingCaps.presentStageQueries & stage_)) return 0;
        return VK_SWAPCHAIN_CREATE_PRESENT_ID_2_BIT_KHR | VK_SWAPCHAIN_CREATE_PRESENT_TIMING_BIT_EXT;
    }

    void beginSwapchain(VkDevice device, VkSwapchainKHR swapchain, VkSwapchainCreateFlagsKHR flags) {
        if (!requested_) return;
        ++swapchainEpoch_;
        active_ = false;
        if (!flags) return;
        domains_ = reinterpret_cast<PFN_vkGetSwapchainTimeDomainPropertiesEXT>(
            vkGetDeviceProcAddr(device, "vkGetSwapchainTimeDomainPropertiesEXT"));
        past_ = reinterpret_cast<PFN_vkGetPastPresentationTimingEXT>(
            vkGetDeviceProcAddr(device, "vkGetPastPresentationTimingEXT"));
        const auto setQueue = reinterpret_cast<PFN_vkSetSwapchainPresentTimingQueueSizeEXT>(
            vkGetDeviceProcAddr(device, "vkSetSwapchainPresentTimingQueueSizeEXT"));
        active_ = domains_ && past_ && setQueue && selectDomain(device, swapchain) &&
            setQueue(device, swapchain, queueSize_) == VK_SUCCESS;
        armedSwapchains_ += active_;
        if (active_ && records_.empty()) records_.reserve(8192);
    }

    void prepare(VkDevice device, VkSwapchainKHR swapchain, std::uint64_t submitted, VkPresentInfoKHR& present,
                 Request& request) {
        if (submitted > maxRecords_) return;
        // Poll without waiting before submitting more work. Never ask the driver
        // to reserve the final queue slot, because saturation would fail present.
        if (active_ && outstanding_ && ((submitted % 8) == 0 || outstanding_ >= queueSize_ - 8)) {
            (void)poll(device, swapchain);
        }
        records_.push_back({.submitted = submitted, .swapchainEpoch = swapchainEpoch_});
        request.submission = submitted;
        if (!active_ || outstanding_ >= queueSize_ - 1) return;

        request.item.sType = VK_STRUCTURE_TYPE_PRESENT_TIMING_INFO_EXT;
        request.item.timeDomainId = domainId_;
        request.item.presentStageQueries = stage_;
        request.batch.sType = VK_STRUCTURE_TYPE_PRESENT_TIMINGS_INFO_EXT;
        request.batch.pNext = present.pNext;
        request.batch.swapchainCount = 1;
        request.batch.pTimingInfos = &request.item;
        request.id.sType = VK_STRUCTURE_TYPE_PRESENT_ID_2_KHR;
        request.id.pNext = &request.batch;
        request.id.swapchainCount = 1;
        request.id.pPresentIds = &request.submission;
        present.pNext = &request.id;

        records_.back().status = Status::Unknown;
        records_.back().domainEpoch = domainEpoch_;
        records_.back().pending = true;
        ++outstanding_;
    }

    void finish(const Request& request, VkResult result) {
        if (!request.submission || result == VK_SUCCESS || result == VK_SUBOPTIMAL_KHR) return;
        auto& record = records_.back();
        if (record.pending) --outstanding_;
        record.pending = false;
        record.status = Status::PresentFailed;
    }

    void endSwapchain(VkDevice device, VkSwapchainKHR swapchain) {
        while (active_ && outstanding_ && poll(device, swapchain)) {}
        active_ = false;
        outstanding_ = 0;
    }

    void write(std::uint64_t submitted) {
        if (!requested_) return;
        std::cout << "PRESENT_TIMING submitted=" << submitted << " captured_rows=" << records_.size()
                  << " armed_swapchains=" << armedSwapchains_ << " query_errors=" << queryErrors_ << '\n';
        std::cout << "present_timing,submitted,swapchain_epoch,status,stage,time_domain,time_domain_id,time_ns,domain_epoch\n";
        for (const auto& record : records_) {
            const char* status = "not_requested";
            switch (record.status) {
                case Status::Unknown: status = "unknown"; break;
                case Status::FirstPixelOut: status = "first_pixel_out"; break;
                case Status::PresentFailed: status = "present_failed"; break;
                case Status::NotRequested: break;
            }
            std::cout << "present_timing," << record.submitted << ',' << record.swapchainEpoch << ',' << status
                      << ",first_pixel_out," << record.domain << ',' << record.domainId << ','
                      << record.time << ',' << record.domainEpoch << '\n';
        }
        std::cout.flush();
        if (!std::cout) std::fputs("NovaCore present timing output failed\n", stderr);
        *this = {};
    }

private:
    enum class Status { NotRequested, Unknown, FirstPixelOut, PresentFailed };

    struct Record final {
        std::uint64_t submitted = 0;
        std::uint64_t domainId = 0;
        std::uint64_t domainEpoch = 0;
        std::uint64_t time = 0;
        std::uint32_t swapchainEpoch = 0;
        std::int32_t domain = 0;
        Status status = Status::NotRequested;
        bool pending = false;
    };

    bool selectDomain(VkDevice device, VkSwapchainKHR swapchain) {
        VkSwapchainTimeDomainPropertiesEXT properties{};
        properties.sType = VK_STRUCTURE_TYPE_SWAPCHAIN_TIME_DOMAIN_PROPERTIES_EXT;
        std::uint64_t epoch = 0;
        if (domains_(device, swapchain, &properties, &epoch) != VK_SUCCESS || !properties.timeDomainCount) return false;
        std::vector<VkTimeDomainKHR> domains(properties.timeDomainCount);
        std::vector<std::uint64_t> ids(properties.timeDomainCount);
        properties.pTimeDomains = domains.data();
        properties.pTimeDomainIds = ids.data();
        if (domains_(device, swapchain, &properties, &epoch) != VK_SUCCESS) return false;
        for (const auto desired : {VK_TIME_DOMAIN_QUERY_PERFORMANCE_COUNTER_KHR, VK_TIME_DOMAIN_CLOCK_MONOTONIC_KHR,
                VK_TIME_DOMAIN_CLOCK_MONOTONIC_RAW_KHR, VK_TIME_DOMAIN_SWAPCHAIN_LOCAL_EXT,
                VK_TIME_DOMAIN_PRESENT_STAGE_LOCAL_EXT}) {
            for (std::uint32_t i = 0; i < properties.timeDomainCount; ++i) {
                if (domains[i] == desired) {
                    domainId_ = ids[i];
                    domainEpoch_ = epoch;
                    return true;
                }
            }
        }
        return false;
    }

    bool poll(VkDevice device, VkSwapchainKHR swapchain) {
        constexpr std::size_t batchSize = 32;
        std::array<VkPresentStageTimeEXT, batchSize> stages{};
        std::array<VkPastPresentationTimingEXT, batchSize> results{};
        for (std::size_t i = 0; i < results.size(); ++i) {
            results[i].sType = VK_STRUCTURE_TYPE_PAST_PRESENTATION_TIMING_EXT;
            results[i].presentStageCount = 1;
            results[i].pPresentStages = &stages[i];
        }
        VkPastPresentationTimingInfoEXT request{};
        request.sType = VK_STRUCTURE_TYPE_PAST_PRESENTATION_TIMING_INFO_EXT;
        request.swapchain = swapchain;
        request.flags = VK_PAST_PRESENTATION_TIMING_ALLOW_OUT_OF_ORDER_RESULTS_BIT_EXT;
        VkPastPresentationTimingPropertiesEXT output{};
        output.sType = VK_STRUCTURE_TYPE_PAST_PRESENTATION_TIMING_PROPERTIES_EXT;
        output.presentationTimingCount = static_cast<std::uint32_t>(results.size());
        output.pPresentationTimings = results.data();
        const auto status = past_(device, &request, &output);
        if (status != VK_SUCCESS && status != VK_INCOMPLETE) {
            ++queryErrors_;
            active_ = false;
            return false;
        }
        for (std::uint32_t i = 0; i < output.presentationTimingCount; ++i) {
            const auto& result = results[i];
            if (!result.reportComplete || result.presentId == 0 || result.presentId > records_.size()) continue;
            auto& record = records_[result.presentId - 1];
            if (record.swapchainEpoch != swapchainEpoch_ || !record.pending) continue;
            record.pending = false;
            --outstanding_;
            const bool stableEpoch = record.domainEpoch == output.timeDomainsCounter;
            record.domain = result.timeDomain;
            record.domainId = result.timeDomainId;
            record.domainEpoch = output.timeDomainsCounter;
            // A single readback can drain presents from either side of a
            // domain-list change. The query only supplies a batch generation.
            if (stableEpoch && result.presentStageCount && stages[i].stage == stage_ && stages[i].time) {
                record.time = stages[i].time;
                record.status = Status::FirstPixelOut;
            }
        }
        // The list can change while a window moves between displays. Old completed
        // values retain their actual reported domain and list generation.
        if (output.timeDomainsCounter != domainEpoch_ && !selectDomain(device, swapchain)) active_ = false;
        return output.presentationTimingCount != 0;
    }

    static constexpr auto stage_ = VK_PRESENT_STAGE_IMAGE_FIRST_PIXEL_OUT_BIT_EXT;
    static constexpr std::uint32_t queueSize_ = 256;
    static constexpr std::uint64_t maxRecords_ = 65'536;
    bool requested_ = false;
    bool instanceReady_ = false;
    bool deviceEnabled_ = false;
    bool active_ = false;
    std::uint32_t swapchainEpoch_ = 0;
    std::uint32_t armedSwapchains_ = 0;
    std::uint32_t outstanding_ = 0;
    std::uint32_t queryErrors_ = 0;
    std::uint64_t domainId_ = 0;
    std::uint64_t domainEpoch_ = 0;
    VkPhysicalDevicePresentId2FeaturesKHR idFeature_{};
    VkPhysicalDevicePresentTimingFeaturesEXT timingFeature_{};
    PFN_vkGetSwapchainTimeDomainPropertiesEXT domains_ = nullptr;
    PFN_vkGetPastPresentationTimingEXT past_ = nullptr;
    std::vector<Record> records_;
};

} // namespace novacore::render::detail
#endif
