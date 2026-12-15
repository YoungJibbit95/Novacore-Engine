#pragma once

#include "novacore/world/WorldDocument.hpp"
#include <algorithm>
#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

namespace novacore::editor {
class SceneHierarchyFilter {
public:
    bool update(const world::WorldDocument& document,std::uint64_t generation,std::uint64_t revision,
                std::string_view query) {
        if (generation_==generation && revision_==revision && query_==query) return false;
        generation_=generation;
        revision_=revision;
        query_=query;
        matches_.clear();
        const auto text=folded(query);
        std::vector<std::string_view> terms;
        const std::string_view words=text;
        constexpr std::string_view spaces=" \t\r\n";
        for (auto begin=words.find_first_not_of(spaces);begin!=words.npos;) {
            const auto end=words.find_first_of(spaces,begin);
            terms.push_back(words.substr(begin,end-begin));
            begin=words.find_first_not_of(spaces,end);
        }
        filtered_=!terms.empty();
        if (filtered_) {
            for (std::size_t i=0;i<document.objects.size();++i) {
                const auto& object=document.objects[i];
                const auto name=folded(object.name),id=folded(object.id);
                if (std::ranges::all_of(terms,[&](std::string_view term) {
                    return name.contains(term) || id.contains(term);
                })) matches_.push_back(i);
            }
        }
        return true;
    }

    [[nodiscard]] std::size_t size(const world::WorldDocument& document) const {
        return filtered_?matches_.size():document.objects.size();
    }
    [[nodiscard]] std::size_t index(std::size_t row) const { return filtered_?matches_[row]:row; }
private:
    static std::string folded(std::string_view value) {
        std::string text(value);
        for (auto& ch:text) if (ch>='A' && ch<='Z') ch=static_cast<char>(ch-'A'+'a');
        return text;
    }
    std::uint64_t generation_=~std::uint64_t{},revision_=~std::uint64_t{};
    std::string query_;
    std::vector<std::size_t> matches_;
    bool filtered_=false;
};
}
