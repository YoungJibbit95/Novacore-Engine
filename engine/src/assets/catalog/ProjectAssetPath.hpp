#pragma once

#include <filesystem>
#include <optional>
#include <string>

namespace novacore::assets::detail {
inline bool inside(const std::filesystem::path& root,const std::filesystem::path& child) {
    auto a=root.begin(),b=child.begin();
    for (;a!=root.end();++a,++b) if (b==child.end()||*a!=*b) return false;
    return b!=child.end();
}
inline std::optional<std::filesystem::path> regularUnderRoot(const std::filesystem::path& root,
    const std::filesystem::path& path,std::uintmax_t limit,std::string& error) {
    std::error_code ec;
    const auto resolved=std::filesystem::canonical(path,ec);
    if (ec||!inside(root,resolved)||!std::filesystem::is_regular_file(resolved,ec)||ec) {
        error="Missing or outside project root: "+path.filename().string(); return {};
    }
    const auto size=std::filesystem::file_size(resolved,ec);
    if (ec||size==0||size>limit) { error="File empty, unreadable or exceeds preview limit"; return {}; }
    return resolved;
}
} // namespace novacore::assets::detail
