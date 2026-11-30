#include "project/PlaytestLaunch.hpp"
#include <system_error>
#include <utility>

namespace novacore::editor {

std::optional<PlaytestPaths> preparePlaytest(
    const std::filesystem::path& executable,
    const std::filesystem::path& savedMap,
    bool dirty,
    std::string& error) {
    error.clear();
    if (executable.empty()) {
        error = "SET --GAME TO THE PROJECT PLAYTEST EXECUTABLE";
        return std::nullopt;
    }
    if (savedMap.empty() || dirty) {
        error = "SAVE THE MAP BEFORE PLAYTEST";
        return std::nullopt;
    }
    std::error_code ec;
    auto exe = std::filesystem::absolute(executable, ec);
    if (ec || !std::filesystem::is_regular_file(exe, ec)) {
        error = "GAME EXECUTABLE NOT FOUND";
        return std::nullopt;
    }
    auto map = std::filesystem::absolute(savedMap, ec);
    if (ec || !std::filesystem::is_regular_file(map, ec)) {
        error = "SAVED MAP NOT FOUND";
        return std::nullopt;
    }
    return PlaytestPaths{std::move(exe), std::move(map)};
}

} // namespace novacore::editor
