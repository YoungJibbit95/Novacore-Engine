#include "novacore/core/FixedStep.hpp"
#include "novacore/net/Protocol.hpp"
#include "novacore/physics/PhysicsSystem.hpp"

#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace {

using Clock = std::chrono::steady_clock;

struct WorkloadResult final {
    std::uint64_t completedOperations = 0;
    std::uint64_t checksum = 0;
};

struct BenchmarkResult final {
    std::string name;
    std::uint64_t iterations = 0;
    double elapsedMilliseconds = 0.0;
    double nanosecondsPerOperation = 0.0;
    double gateNanosecondsPerOperation = 0.0;
    std::uint64_t checksum = 0;
    bool workloadComplete = false;
    bool passed = false;
};

[[nodiscard]] std::uint64_t mixChecksum(std::uint64_t seed, std::uint64_t value) {
    constexpr std::uint64_t goldenRatio = 0x9E3779B97F4A7C15ULL;
    seed ^= value + goldenRatio + (seed << 6U) + (seed >> 2U);
    return seed;
}

template <typename Workload>
[[nodiscard]] BenchmarkResult measure(
    std::string name,
    std::uint64_t iterations,
    double gateNanosecondsPerOperation,
    Workload&& workload) {
    const auto started = Clock::now();
    const WorkloadResult workloadResult = workload(iterations);
    const auto finished = Clock::now();
    const auto elapsedNanoseconds = std::chrono::duration<double, std::nano>(finished - started).count();
    const auto elapsedMilliseconds = elapsedNanoseconds / 1'000'000.0;
    const auto nanosecondsPerOperation = iterations == 0U
        ? 0.0
        : elapsedNanoseconds / static_cast<double>(iterations);
    const bool complete = workloadResult.completedOperations == iterations;
    const bool finiteTiming = std::isfinite(nanosecondsPerOperation) && nanosecondsPerOperation >= 0.0;

    return BenchmarkResult{
        std::move(name),
        iterations,
        elapsedMilliseconds,
        nanosecondsPerOperation,
        gateNanosecondsPerOperation,
        workloadResult.checksum,
        complete,
        complete && finiteTiming && nanosecondsPerOperation <= gateNanosecondsPerOperation,
    };
}

[[nodiscard]] BenchmarkResult benchmarkFixedStep() {
    constexpr std::uint64_t iterations = 500'000U;
    constexpr double conservativeGateNanoseconds = 10'000.0;

    return measure("fixed_step_advance", iterations, conservativeGateNanoseconds,
        [](std::uint64_t operationCount) {
            novacore::core::FixedStepAccumulator accumulator({60.0, 0.25});
            std::uint64_t checksum = 0U;
            for (std::uint64_t index = 0; index < operationCount; ++index) {
                accumulator.advance(1.0 / 120.0);
                while (accumulator.shouldStep()) {
                    accumulator.consumeStep();
                    checksum = mixChecksum(checksum, accumulator.consumedSteps());
                }
            }
            checksum = mixChecksum(checksum, accumulator.consumedSteps());
            checksum = mixChecksum(checksum, static_cast<std::uint64_t>(accumulator.alpha() * 1'000'000.0));
            return WorkloadResult{operationCount, checksum};
        });
}

[[nodiscard]] BenchmarkResult benchmarkPacketCodec() {
    constexpr std::uint64_t iterations = 20'000U;
    constexpr double conservativeGateNanoseconds = 500'000.0;

    return measure("packet_envelope_roundtrip_256b", iterations, conservativeGateNanoseconds,
        [](std::uint64_t operationCount) {
            std::vector<std::uint8_t> payload(256U);
            for (std::size_t index = 0; index < payload.size(); ++index) {
                payload[index] = static_cast<std::uint8_t>((index * 37U) & 0xFFU);
            }

            std::uint64_t checksum = 0U;
            std::uint64_t completed = 0U;
            for (std::uint64_t index = 0; index < operationCount; ++index) {
                novacore::net::PacketHeader header{};
                header.type = novacore::net::PacketType::Snapshot;
                header.flags = novacore::net::PacketFlags::HasAcknowledgement;
                header.sequence = {static_cast<std::uint32_t>(index)};
                header.acknowledgement = {static_cast<std::uint32_t>(index > 0U ? index - 1U : 0U)};
                header.acknowledgementBits = 0xA5A5A5A5U;
                header.simulationTick = {index};

                const auto encoded = novacore::net::encodePacket(header, payload);
                if (!encoded.has_value()) {
                    break;
                }
                const auto decoded = novacore::net::decodePacket(*encoded);
                if (!decoded || decoded.packet->payload.size() != payload.size()) {
                    break;
                }

                checksum = mixChecksum(checksum, decoded.packet->header.sequence.value);
                checksum = mixChecksum(checksum, decoded.packet->payload.front());
                checksum = mixChecksum(checksum, decoded.packet->payload.back());
                ++completed;
            }
            return WorkloadResult{completed, checksum};
        });
}

[[nodiscard]] BenchmarkResult benchmarkCharacterMotor() {
    constexpr std::uint64_t iterations = 10'000U;
    constexpr double conservativeGateNanoseconds = 1'000'000.0;

    return measure("kcc_fixed_tick", iterations, conservativeGateNanoseconds,
        [](std::uint64_t operationCount) {
            novacore::physics::PhysicsWorld world;
            world.setBounds({14.0F, 8.0F, 14.0F});
            for (auto collider : novacore::physics::makeDefaultPhysicsSandboxColliders()) {
                world.addStaticCollider(std::move(collider));
            }

            novacore::physics::CharacterMotorConfig config{};
            novacore::physics::CharacterMotorState state{};
            novacore::physics::CharacterMotorInput input{};
            input.move = {0.35F, 0.0F, 1.0F};
            input.forward = {0.0F, 0.0F, 1.0F};
            input.sprintHeld = true;

            std::uint64_t checksum = 0U;
            std::uint64_t completed = 0U;
            for (std::uint64_t index = 0; index < operationCount; ++index) {
                if ((index % 240U) == 0U) {
                    state = {};
                    state.position = {0.0F, 0.0F, -3.5F};
                    state.capsuleHeight = config.standingHeight;
                }
                input.jumpPressed = (index % 180U) == 60U;
                const auto step = novacore::physics::stepCharacterMotor(
                    world,
                    state,
                    input,
                    config,
                    1.0F / 60.0F);
                state = step.state;
                if (!std::isfinite(state.position.x) ||
                    !std::isfinite(state.position.y) ||
                    !std::isfinite(state.position.z)) {
                    break;
                }
                checksum = mixChecksum(checksum, step.telemetry.stateHash);
                checksum = mixChecksum(checksum, step.telemetry.contactHash);
                ++completed;
            }
            return WorkloadResult{completed, checksum};
        });
}

void printJson(const std::vector<BenchmarkResult>& results, bool enforceGates, bool passed) {
    std::cout << std::fixed << std::setprecision(3);
    std::cout << "{\"schemaVersion\":1,\"suite\":\"novacore_performance\",\"gatesEnforced\":"
              << (enforceGates ? "true" : "false")
              << ",\"passed\":" << (passed ? "true" : "false")
              << ",\"benchmarks\":[";
    for (std::size_t index = 0; index < results.size(); ++index) {
        const auto& result = results[index];
        if (index > 0U) {
            std::cout << ',';
        }
        std::cout << "{\"name\":\"" << result.name
                  << "\",\"iterations\":" << result.iterations
                  << ",\"elapsedMs\":" << result.elapsedMilliseconds
                  << ",\"nsPerOperation\":" << result.nanosecondsPerOperation
                  << ",\"gateNsPerOperation\":" << result.gateNanosecondsPerOperation
                  << ",\"checksum\":" << result.checksum
                  << ",\"workloadComplete\":" << (result.workloadComplete ? "true" : "false")
                  << ",\"passed\":" << (result.passed ? "true" : "false")
                  << '}';
    }
    std::cout << "]}\n";
}

void printText(const std::vector<BenchmarkResult>& results, bool enforceGates, bool passed) {
    std::cout << std::fixed << std::setprecision(3);
    std::cout << "NovaCore performance benchmarks gates="
              << (enforceGates ? "enforced" : "observed")
              << " status=" << (passed ? "pass" : "fail") << '\n';
    for (const auto& result : results) {
        std::cout << result.name
                  << " iterations=" << result.iterations
                  << " elapsed_ms=" << result.elapsedMilliseconds
                  << " ns_per_op=" << result.nanosecondsPerOperation
                  << " gate_ns_per_op=" << result.gateNanosecondsPerOperation
                  << " checksum=" << result.checksum
                  << " status=" << (result.passed ? "pass" : "fail") << '\n';
    }
}

} // namespace

int main(int argc, char** argv) {
    bool json = false;
    bool enforceGates = false;
    for (int index = 1; index < argc; ++index) {
        const std::string_view argument(argv[index]);
        if (argument == "--json") {
            json = true;
        } else if (argument == "--enforce-gates") {
            enforceGates = true;
        } else if (argument == "--help") {
            std::cout << "Usage: novacore_performance_benchmarks [--json] [--enforce-gates]\n";
            return EXIT_SUCCESS;
        } else {
            std::cerr << "Unknown argument: " << argument << '\n';
            return 2;
        }
    }

    std::vector<BenchmarkResult> results;
    results.reserve(3U);
    results.push_back(benchmarkFixedStep());
    results.push_back(benchmarkPacketCodec());
    results.push_back(benchmarkCharacterMotor());

    bool passed = true;
    for (const auto& result : results) {
        passed = passed && result.passed;
    }

    if (json) {
        printJson(results, enforceGates, passed);
    } else {
        printText(results, enforceGates, passed);
    }
    return enforceGates && !passed ? EXIT_FAILURE : EXIT_SUCCESS;
}
