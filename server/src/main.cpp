#include "DedicatedServerApp.hpp"

#include <atomic>
#include <charconv>
#include <csignal>
#include <cstdint>
#include <iostream>
#include <optional>
#include <string_view>

namespace {

std::atomic_flag stopRequested{};

void requestStop(int) {
    stopRequested.test_and_set(std::memory_order_relaxed);
}

bool parseTickLimit(int argc, char** argv, std::optional<std::uint64_t>& limit) {
    if (argc == 1) {
        limit = 120;
        return true;
    }
    if (argc == 2 && std::string_view(argv[1]) == "--forever") {
        limit.reset();
        return true;
    }
    if (argc != 3 || std::string_view(argv[1]) != "--ticks") {
        return false;
    }
    const std::string_view value(argv[2]);
    std::uint64_t count{};
    const auto end = value.data() + value.size();
    const auto [next, error] = std::from_chars(value.data(), end, count);
    if (error != std::errc{} || next != end || count == 0) {
        return false;
    }
    limit = count;
    return true;
}

} // namespace

int main(int argc, char** argv) {
    std::optional<std::uint64_t> tickLimit;
    if (!parseTickLimit(argc, argv, tickLimit)) {
        std::cerr << "Usage: novacore_server [--ticks <positive integer> | --forever]\n";
        return 2;
    }
    if (!tickLimit && (std::signal(SIGINT, requestStop) == SIG_ERR ||
                       std::signal(SIGTERM, requestStop) == SIG_ERR)) {
        std::cerr << "Could not install server stop handlers\n";
        return 1;
    }

    novacore::net::ServerWorld world({});
    novacore::server::DedicatedServerApp server(world, tickLimit, stopRequested);
    novacore::core::ApplicationDesc desc{};
    desc.name = "novacore_server";
    desc.fixedTickHz = world.config().tickHz;
    novacore::core::Application app(desc);
    app.run(server);
    return 0;
}
