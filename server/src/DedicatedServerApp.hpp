#pragma once

#include "novacore/core/Application.hpp"
#include "novacore/core/Log.hpp"
#include "novacore/net/Server.hpp"

#include <atomic>
#include <cstdint>
#include <optional>
#include <string>

namespace novacore::server {

class DedicatedServerApp final : public core::IApplicationDelegate {
public:
    DedicatedServerApp(net::ServerWorld& world, std::optional<std::uint64_t> tickLimit,
                       const std::atomic_flag& stopRequested)
        : world_(world), tickLimit_(tickLimit), stopRequested_(stopRequested) {}

    void onStartup() override {
        core::logInfo("server", "Dedicated server startup");
    }

    void onShutdown() override {
        core::logInfo("server", "Dedicated server shutdown ticks=" + std::to_string(world_.tickCount()));
    }

    void onFixedTick(const core::FrameContext& context) override {
        // Application polls shouldQuit between batches. A late wake can cross the budget.
        if (!shouldQuit()) {
            world_.tick(context);
        }
    }

    void onFrame(const core::FrameContext&) override {}

    [[nodiscard]] bool isHeadless() const override { return true; }

    [[nodiscard]] bool shouldQuit() const override {
        return (tickLimit_ && world_.tickCount() >= *tickLimit_) ||
               stopRequested_.test(std::memory_order_relaxed);
    }

private:
    net::ServerWorld& world_;
    std::optional<std::uint64_t> tickLimit_;
    const std::atomic_flag& stopRequested_;
};

} // namespace novacore::server
