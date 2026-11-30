#include "../engine/src/render/vulkan/device/VulkanEnumeration.hpp"

#include <cstdlib>
#include <iostream>
#include <string_view>

namespace {
using novacore::render::detail::EnumerationStatus;
using novacore::render::detail::enumerateVulkanItems;
int failures = 0;

void expect(bool value, std::string_view message) {
    if (!value) {
        ++failures;
        std::cerr << "[fail] " << message << '\n';
    }
}

void testCompleteAndShrinkingLists() {
    const auto result = enumerateVulkanItems<int>([](std::uint32_t* count, int* items) {
        if (!items) *count = 3;
        else {
            items[0] = 17;
            items[1] = 42;
            *count = 2;
        }
        return EnumerationStatus::Complete;
    });
    expect(result && *result == std::vector<int>{17, 42}, "shrunken list returns only written items in order");

    int calls = 0;
    const auto empty = enumerateVulkanItems<int>([&](std::uint32_t* count, int*) {
        ++calls;
        *count = 0;
        return EnumerationStatus::Complete;
    });
    expect(empty && empty->empty() && calls == 1, "empty result needs no fill call");
}

void testGrowingAndUnstableLists() {
    int fills = 0;
    const auto grown = enumerateVulkanItems<int>([&](std::uint32_t* count, int* items) {
        if (!items) {
            *count = fills == 0 ? 1 : 2;
            return EnumerationStatus::Complete;
        }
        if (++fills == 1) {
            items[0] = -1;
            return EnumerationStatus::Incomplete;
        }
        items[0] = 7;
        items[1] = 8;
        return EnumerationStatus::Complete;
    });
    expect(grown && *grown == std::vector<int>{7, 8} && fills == 2,
           "VK_INCOMPLETE retries the count/fill pair and discards the partial snapshot");

    fills = 0;
    const auto unstable = enumerateVulkanItems<int>([&](std::uint32_t* count, int* items) {
        if (!items) {
            *count = 1;
            return EnumerationStatus::Complete;
        }
        ++fills;
        return EnumerationStatus::Incomplete;
    });
    expect(!unstable && fills == 4, "continuously changing enumeration fails after bounded retries");
}

void testFailures() {
    int calls = 0;
    const auto countFailure = enumerateVulkanItems<int>([&](std::uint32_t*, int*) {
        ++calls;
        return EnumerationStatus::Failed;
    });
    expect(!countFailure && calls == 1, "count failure does not call fill");

    const auto fillFailure = enumerateVulkanItems<int>([](std::uint32_t* count, int* items) {
        if (!items) {
            *count = 1;
            return EnumerationStatus::Complete;
        }
        items[0] = 99;
        return EnumerationStatus::Failed;
    });
    expect(!fillFailure, "fill failure does not expose written items");

    const auto invalidCount = enumerateVulkanItems<int>([](std::uint32_t* count, int* items) {
        *count = items ? 2 : 1;
        return EnumerationStatus::Complete;
    });
    expect(!invalidCount, "invalid written count is rejected");
}
} // namespace

int main() {
    testCompleteAndShrinkingLists();
    testGrowingAndUnstableLists();
    testFailures();
    if (failures == 0) std::cout << "Vulkan enumeration contracts passed\n";
    return failures == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
