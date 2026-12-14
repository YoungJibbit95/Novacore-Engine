#include "../engine/src/render/vulkan/device/VulkanDeviceCreation.hpp"

#include <cstdlib>
#include <initializer_list>
#include <iostream>

// Local tokens only. These tests never load a driver.
struct VkDevice_T {};
struct VkPhysicalDevice_T {};

namespace {
struct Attempt {
    VkResult result;
    bool timing = false;
    bool nullOutput = false;
};

int failures = 0;

void check(const char* name, std::initializer_list<Attempt> script, bool expectLossRetry) {
    VkPhysicalDevice_T gpu;
    VkDevice_T device, poison;
    const VkDeviceCreateInfo required{}, withTiming{};
    const auto* next = script.begin();
    int retries = 0;
    auto expect = [&](bool ok, const char* message) {
        if (!ok) {
            std::cerr << name << ": " << message << '\n';
            ++failures;
        }
    };
    const auto creation = novacore::render::detail::createStartupDevice(
        &gpu, required, next->timing ? &withTiming : nullptr,
        [&](VkPhysicalDevice physical, const VkDeviceCreateInfo* info,
            const VkAllocationCallbacks* allocator, VkDevice* output) {
            if (next == script.end()) {
                std::cerr << name << ": unexpected attempt\n";
                std::exit(EXIT_FAILURE);
            }
            expect(next - script.begin() == retries, "expected one notification before each retry");
            const auto& attempt = *next++;
            expect(physical == &gpu && allocator == nullptr, "device or allocator changed");
            expect(info == (attempt.timing ? &withTiming : &required), "wrong configuration");
            expect(*output == VK_NULL_HANDLE, "stale handle supplied to driver");
            if (!attempt.nullOutput) *output = attempt.result == VK_SUCCESS ? &device : &poison;
            return attempt.result;
        },
        [&](VkResult reason) {
            ++retries;
            expect(next != script.begin() && next != script.end() && (next - 1)->result == reason,
                   "unexpected retry notification");
        });

    const auto& last = *(script.end() - 1);
    const auto result = last.nullOutput ? VK_ERROR_INITIALIZATION_FAILED : last.result;
    expect(next == script.end(), "missing attempt");
    expect(creation.result == result, "wrong final result");
    expect(creation.device == (result == VK_SUCCESS ? &device : nullptr), "wrong published handle");
    expect(creation.retriedLoss == expectLossRetry, "wrong loss recovery status");
    expect(creation.presentTiming == (result == VK_SUCCESS && last.timing), "wrong timing status");
}
} // namespace

int main() {
    constexpr auto lost = VK_ERROR_DEVICE_LOST;
    constexpr auto missing = VK_ERROR_EXTENSION_NOT_PRESENT;
    check("ordinary startup", {{VK_SUCCESS}}, false);
    check("transient loss", {{lost}, {VK_SUCCESS}}, true);
    check("permanent loss", {{lost}, {lost}}, true);
    check("malformed success", {{VK_SUCCESS, false, true}}, false);
    check("required extension missing", {{missing}}, false);
    check("timing survives transient loss", {{lost, true}, {VK_SUCCESS, true}}, true);
    check("persistent loss with timing", {{lost, true}, {lost, true}}, true);
    check("timing feature unavailable", {{VK_ERROR_FEATURE_NOT_PRESENT, true}, {VK_SUCCESS}}, false);
    check("required extension still missing", {{missing, true}, {missing}}, false);
    check("loss after timing fallback", {{missing, true}, {lost}, {VK_SUCCESS}}, true);
    check("fallback preserves loss budget", {{lost, true}, {missing, true}, {lost}}, true);
    check("different failure after loss", {{lost}, {VK_ERROR_OUT_OF_DEVICE_MEMORY}}, true);
    for (const auto failure : {VK_ERROR_OUT_OF_HOST_MEMORY, VK_ERROR_OUT_OF_DEVICE_MEMORY,
                               VK_ERROR_INITIALIZATION_FAILED, VK_ERROR_TOO_MANY_OBJECTS}) {
        check("terminal failure with timing", {{failure, true}}, false);
    }
    return failures == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
