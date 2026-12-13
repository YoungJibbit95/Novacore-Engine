#include "DedicatedServerApp.hpp"

#include "novacore/core/FixedStep.hpp"
#include "novacore/core/Time.hpp"

#include <atomic>
#include <chrono>
#include <cstdint>
#include <iostream>

using namespace std::chrono_literals;

namespace {

// Feed the same fixed-step callbacks as Application::run. A late wake can have
// more callbacks pending than the number of world ticks left in the smoke run.
class SimulatedClock {
public:
    void wakeAt(std::chrono::milliseconds now, novacore::server::DedicatedServerApp& server) {
        accumulator_.advance(novacore::core::Seconds(now - previous_).count());
        previous_ = now;
        novacore::core::FrameContext context{};
        context.fixedDeltaSeconds = accumulator_.fixedDeltaSeconds();
        while (accumulator_.shouldStep()) {
            context.tickIndex = accumulator_.consumedSteps();
            server.onFixedTick(context);
            accumulator_.consumeStep();
        }
    }

    [[nodiscard]] std::uint64_t dispatched() const { return accumulator_.consumedSteps(); }

private:
    std::chrono::milliseconds previous_{};
    novacore::core::FixedStepAccumulator accumulator_{{60.0, 0.25}};
};

bool boundedRun() {
    novacore::net::ServerWorld world({});
    std::atomic_flag stop{};
    novacore::server::DedicatedServerApp server(world, 3, stop);
    SimulatedClock clock;
    clock.wakeAt(10ms, server);
    if (!server.isHeadless() || server.shouldQuit() || world.tickCount() != 0) {
        return false;
    }
    clock.wakeAt(20ms, server);
    if (server.shouldQuit() || world.tickCount() != 1) {
        return false;
    }
    clock.wakeAt(220ms, server);
    return clock.dispatched() > 3 && world.tickCount() == 3 && server.shouldQuit();
}

bool foreverRun() {
    novacore::net::ServerWorld world({});
    std::atomic_flag stop{};
    novacore::server::DedicatedServerApp server(world, std::nullopt, stop);
    SimulatedClock clock;
    for (auto now = 100ms; now <= 2200ms; now += 100ms) {
        clock.wakeAt(now, server);
    }
    const auto ticksBeforeStop = world.tickCount();
    if (server.shouldQuit() || ticksBeforeStop <= 120 || ticksBeforeStop != clock.dispatched()) {
        return false;
    }
    stop.test_and_set();
    clock.wakeAt(2300ms, server);
    return server.shouldQuit() && world.tickCount() == ticksBeforeStop;
}

} // namespace

int main() {
    if (!boundedRun() || !foreverRun()) {
        std::cerr << "Dedicated server tick budget or stop contract failed\n";
        return 1;
    }
}
