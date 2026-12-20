#include "novacore/io/FileSystem.hpp"

namespace novacore::io {

namespace {

std::string normalizedPathKey(const std::filesystem::path& path) {
    return path.lexically_normal().generic_string();
}

} // namespace

void FileChangeTracker::track(const std::filesystem::path& path) {
    snapshots_.insert_or_assign(normalizedPathKey(path), snapshotFile(path));
}

void FileChangeTracker::untrack(const std::filesystem::path& path) {
    snapshots_.erase(normalizedPathKey(path));
}

bool FileChangeTracker::isTracked(const std::filesystem::path& path) const {
    return snapshots_.contains(normalizedPathKey(path));
}

std::vector<FileChange> FileChangeTracker::pollChanges() {
    std::vector<FileChange> changes;

    for (auto& [_, previous] : snapshots_) {
        auto current = snapshotFile(previous.path);
        const bool changed = previous.exists != current.exists ||
            previous.sizeBytes != current.sizeBytes ||
            previous.lastWriteTime != current.lastWriteTime;

        if (changed) {
            changes.push_back(FileChange{
                previous.path,
                previous.exists,
                current.exists,
                true,
            });
            previous = current;
        }
    }

    return changes;
}

std::size_t FileChangeTracker::trackedCount() const {
    return snapshots_.size();
}

} // namespace novacore::io
