#pragma once

#include <filesystem>
#include <optional>
#include <string>

namespace novacore::editor {

struct PlaytestPaths final {
    std::filesystem::path executable;
    std::filesystem::path map;
};

// Validate the generic --game EXE / --map FILE contract before the platform
// layer spawns a child. The caller owns the project working directory and
// any game-specific content validation. No shell or game-specific path here.
[[nodiscard]] std::optional<PlaytestPaths> preparePlaytest(
    const std::filesystem::path& executable,
    const std::filesystem::path& savedMap,
    bool dirty,
    std::string& error);

} // namespace novacore::editor
