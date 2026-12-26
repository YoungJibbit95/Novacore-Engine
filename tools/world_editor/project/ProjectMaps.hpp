#pragma once

#include <filesystem>
#include <string>
#include <vector>

namespace novacore::editor {
struct ProjectMapEntry {
    std::filesystem::path path;
    std::string relativeName;
    std::string worldId;
    std::size_t objects{};
    std::string readOnlyReason;
};

// A snapshot for display only. Opening and saving recheck the file independently.
struct ProjectMapList {
    std::vector<ProjectMapEntry> entries;
    std::string warning;
};

[[nodiscard]] ProjectMapList listProjectMaps(const std::filesystem::path& projectRoot);
} // namespace novacore::editor
