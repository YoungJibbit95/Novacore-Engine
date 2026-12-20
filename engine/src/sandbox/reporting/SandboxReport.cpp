#include "novacore/sandbox/EngineSandbox.hpp"

#include <iomanip>
#include <sstream>

namespace novacore::sandbox {
namespace {

[[nodiscard]] std::string formatMetricValue(double value) {
    std::ostringstream stream;
    stream << std::fixed << std::setprecision(3) << value;
    return stream.str();
}

[[nodiscard]] std::string escapeJson(std::string_view value) {
    std::ostringstream stream;
    for (const unsigned char character : value) {
        switch (character) {
        case '"':
            stream << "\\\"";
            break;
        case '\\':
            stream << "\\\\";
            break;
        case '\n':
            stream << "\\n";
            break;
        case '\r':
            stream << "\\r";
            break;
        case '\t':
            stream << "\\t";
            break;
        default:
            stream << static_cast<char>(character);
            break;
        }
    }
    return stream.str();
}

} // namespace

int engineSandboxExitCodeValue(EngineSandboxExitCode code) {
    return static_cast<int>(code);
}

std::string formatEngineSandboxText(const EngineSandboxRunResult& result) {
    std::ostringstream stream;
    stream << result.summary << '\n';
    for (const auto& scenario : result.scenarios) {
        stream << '[' << (scenario.passed ? "pass" : "fail") << "] "
               << scenario.summary << '\n';
        for (const auto& value : scenario.metrics) {
            stream << "  metric " << value.name << '=' << formatMetricValue(value.value);
            if (!value.unit.empty()) {
                stream << ' ' << value.unit;
            }
            stream << '\n';
        }
        for (const auto& telemetry : scenario.telemetry) {
            stream << "  event tick=" << telemetry.tick
                   << " channel=" << telemetry.channel
                   << " message=\"" << telemetry.message << "\"\n";
        }
    }
    return stream.str();
}

std::string formatEngineSandboxJson(const EngineSandboxRunResult& result) {
    std::ostringstream stream;
    stream << "{"
           << "\"stable\":" << (result.stable ? "true" : "false") << ","
           << "\"exitCode\":" << engineSandboxExitCodeValue(result.exitCode) << ","
           << "\"summary\":\"" << escapeJson(result.summary) << "\","
           << "\"passedCount\":" << result.passedCount << ","
           << "\"failedCount\":" << result.failedCount << ","
           << "\"scenarios\":[";

    for (std::size_t index = 0; index < result.scenarios.size(); ++index) {
        const auto& scenario = result.scenarios[index];
        if (index > 0U) {
            stream << ",";
        }
        stream << "{"
               << "\"id\":\"" << escapeJson(scenario.id) << "\","
               << "\"name\":\"" << escapeJson(scenario.name) << "\","
               << "\"passed\":" << (scenario.passed ? "true" : "false") << ","
               << "\"simulatedTicks\":" << scenario.simulatedTicks << ","
               << "\"summary\":\"" << escapeJson(scenario.summary) << "\","
               << "\"metrics\":[";
        for (std::size_t metricIndex = 0; metricIndex < scenario.metrics.size(); ++metricIndex) {
            const auto& value = scenario.metrics[metricIndex];
            if (metricIndex > 0U) {
                stream << ",";
            }
            stream << "{"
                   << "\"name\":\"" << escapeJson(value.name) << "\","
                   << "\"value\":" << std::setprecision(8) << value.value << ","
                   << "\"unit\":\"" << escapeJson(value.unit) << "\""
                   << "}";
        }
        stream << "],\"telemetry\":[";
        for (std::size_t eventIndex = 0; eventIndex < scenario.telemetry.size(); ++eventIndex) {
            const auto& telemetry = scenario.telemetry[eventIndex];
            if (eventIndex > 0U) {
                stream << ",";
            }
            stream << "{"
                   << "\"tick\":" << telemetry.tick << ","
                   << "\"channel\":\"" << escapeJson(telemetry.channel) << "\","
                   << "\"message\":\"" << escapeJson(telemetry.message) << "\""
                   << "}";
        }
        stream << "]}";
    }

    stream << "]}";
    return stream.str();
}

} // namespace novacore::sandbox
