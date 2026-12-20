#include "../engine/src/render/vulkan/presentation/PresentationPolicy.hpp"

#include <cstdlib>
#include <iostream>

namespace {
using namespace novacore::render::detail;
int failures = 0;
void expect(bool ok, const char* message) {
    if (!ok) {
        std::cerr << message << '\n';
        ++failures;
    }
}

void checkModes() {
    for (const auto* request : {"", "auto", "mailbox", "invalid"}) {
        const auto normal = choosePresentation(request, true, true, 2, 0);
        expect(normal.mode == VK_PRESENT_MODE_MAILBOX_KHR && normal.images == 3,
               "default policy changed or selected tearing");
    }
    expect(choosePresentation("immediate", true, true, 2, 0).mode == VK_PRESENT_MODE_IMMEDIATE_KHR,
           "explicit immediate ignored");
    expect(choosePresentation("immediate", true, false, 2, 0).mode == VK_PRESENT_MODE_MAILBOX_KHR,
           "unavailable immediate must try mailbox");
    expect(choosePresentation("immediate", false, false, 2, 0).mode == VK_PRESENT_MODE_FIFO_KHR,
           "unavailable immediate and mailbox must fall back to FIFO");
    const auto extra = choosePresentation("mailbox4", true, true, 2, 0);
    expect(extra.mode == VK_PRESENT_MODE_MAILBOX_KHR && extra.images == 4 && extra.normalImages == 3,
           "unbounded surface should allow the fourth image");
    const auto fifo = choosePresentation("mailbox4", false, true, 2, 0);
    expect(fifo.mode == VK_PRESENT_MODE_FIFO_KHR && fifo.images == 3,
           "missing mailbox must keep normal FIFO count without tearing");
    expect(choosePresentation("mailbox4", true, true, 2, 3).images == 3 &&
           choosePresentation("mailbox4", true, true, 2, 2).images == 2 &&
           choosePresentation("mailbox4", true, true, 4, 0).images == 5 &&
           choosePresentation("mailbox4", true, true, 1, 0).images == 2,
           "image count limits or one-image growth bound exceeded");
}

void checkRetries() {
    VkSwapchainCreateInfoKHR info{};
    info.minImageCount = 4;
    info.flags = 1;
    for (auto terminal : {VK_SUCCESS, VK_ERROR_DEVICE_LOST, VK_ERROR_SURFACE_LOST_KHR,
                          VK_ERROR_NATIVE_WINDOW_IN_USE_KHR}) {
        expect(retrySwapchain(terminal, info, 3) == SwapchainRetry::Stop &&
               info.minImageCount == 4 && info.flags == 1, "unexpected retry after terminal result");
    }
    expect(retrySwapchain(VK_ERROR_OUT_OF_DEVICE_MEMORY, info, 3) == SwapchainRetry::NormalImages &&
           info.minImageCount == 3 && info.flags == 1, "memory fallback lost timing or retained fourth image");
    expect(retrySwapchain(VK_ERROR_INITIALIZATION_FAILED, info, 3) == SwapchainRetry::WithoutTiming &&
           !info.flags, "timing fallback failed");
    expect(retrySwapchain(VK_ERROR_OUT_OF_HOST_MEMORY, info, 3) == SwapchainRetry::Stop,
           "retry sequence must terminate");
}

void checkStalls() {
    PresentStalls stalls;
    unsigned polls = 0;
    auto poll = [&] { ++polls; return VK_NOT_READY; };
    expect(!stalls.beforePresent(true, poll) && !polls, "entry tracing must default to off");
    stalls.observe(1, 0.1, 0, poll);
    expect(!polls && !stalls.count, "normal presents must not query a fence");
    stalls.observe(2, 6.06, 3, poll);
    expect(polls == 1 && stalls.stored == 1 && stalls.samples[0].submitted == 2 &&
           stalls.samples[0].image == 3 && stalls.samples[0].fence == VK_NOT_READY,
           "stall must sample the graphics fence exactly once");
    for (unsigned i = 3; i <= 102; ++i) stalls.observe(i, 7.0, 0, poll);
    stalls.traceEntry = true;
    expect(!stalls.beforePresent(false, poll) && polls == 101, "skip entry queries when timings are off");
    const auto pending = stalls.beforePresent(true, poll);
    expect(pending == VK_NOT_READY && polls == 102, "one entry poll per measured present");
    stalls.observe(103, 322.1, 1, [] { return VK_SUCCESS; }, pending);
    expect(stalls.count == 102 && stalls.stored == stalls.samples.size() &&
           std::ranges::any_of(stalls.samples, [](const auto& s) {
               return s.submitted == 103 && s.ms == 322.1 && s.before == VK_NOT_READY &&
                      s.fence == VK_SUCCESS;
           }), "bounded stall history must preserve later worst cases");
    expect(std::ranges::count_if(stalls.samples, [](const auto& s) { return s.before.has_value(); }) == 1,
           "entry status must belong only to its own submission");
    expect(stalls.beforePresent(true, [] { return VK_ERROR_DEVICE_LOST; }) == VK_ERROR_DEVICE_LOST,
           "propagate device loss at entry");
}
} // namespace

int main() {
    checkModes();
    checkRetries();
    checkStalls();
    return failures ? EXIT_FAILURE : EXIT_SUCCESS;
}
