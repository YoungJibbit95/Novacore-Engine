#include "novacore/io/FileSystem.hpp"

#include <fstream>
#include <utility>

namespace novacore::io {

std::optional<TextFile> readTextFile(const std::filesystem::path& path) {
    std::ifstream file(path, std::ios::in | std::ios::binary);
    if (!file) {
        return std::nullopt;
    }

    std::string text;
    file.seekg(0, std::ios::end);
    text.resize(static_cast<std::size_t>(file.tellg()));
    file.seekg(0, std::ios::beg);
    file.read(text.data(), static_cast<std::streamsize>(text.size()));

    return TextFile{path, std::move(text)};
}

FileSnapshot snapshotFile(const std::filesystem::path& path) {
    FileSnapshot snapshot{};
    snapshot.path = path;

    std::error_code error;
    snapshot.exists = std::filesystem::exists(path, error);
    if (error || !snapshot.exists) {
        return snapshot;
    }

    snapshot.sizeBytes = std::filesystem::file_size(path, error);
    if (error) {
        snapshot.sizeBytes = 0;
    }

    snapshot.lastWriteTime = std::filesystem::last_write_time(path, error);
    if (error) {
        snapshot.lastWriteTime = {};
    }

    return snapshot;
}

} // namespace novacore::io
