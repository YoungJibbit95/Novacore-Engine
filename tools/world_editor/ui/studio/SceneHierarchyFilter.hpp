#pragma once

#include "document/EditorSession.hpp"
#include <algorithm>
#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

namespace novacore::editor {
enum class SceneKind { All, Mesh, Box, Textured, BlockingBox, System };

class SceneHierarchyFilter {
public:
    bool update(const world::WorldDocument& document,std::uint64_t generation,std::uint64_t revision,
                std::string_view query,SceneKind kind=SceneKind::All,const EditorSession* selected=nullptr) {
        const auto version=selected?selected->selectionVersion():0;
        const bool changed=document_!=&document||generation_!=generation||revision_!=revision||
            keys_.size()!=document.objects.size();
        if (!changed&&query_==query&&kind_==kind&&selection_==selected&&version_==version) return false;
        if (changed) {
            document_=&document;
            generation_=generation;
            revision_=revision;
            keys_.resize(document.objects.size());
            for (std::size_t i=0;i<keys_.size();++i) keys_[i].assign(document.objects[i]);
        }
        selection_=selected;
        version_=version;
        query_=query;
        kind_=kind;
        matches_.clear();
        matches_.reserve(keys_.size());
        const auto text=folded(query);
        std::vector<std::string_view> terms;
        const std::string_view words=text;
        constexpr std::string_view spaces=" \t\r\n";
        for (auto begin=words.find_first_not_of(spaces);begin!=words.npos;) {
            const auto end=words.find_first_of(spaces,begin);
            terms.push_back(words.substr(begin,end-begin));
            begin=words.find_first_not_of(spaces,end);
        }
        for (std::size_t i=0;i<keys_.size();++i) {
            const auto& object=document.objects[i];
            if (selected&&!selected->selectionRank(object.id)) continue;
            if (!accepts(kind,object)) continue;
            if (std::ranges::all_of(terms,[&](std::string_view term) {
                const bool exclude=term.size()>1&&term.front()=='-';
                if (exclude) term.remove_prefix(1);
                return keys_[i].matches(term)!=exclude;
            })) matches_.push_back(i);
        }
        return true;
    }

    [[nodiscard]] std::size_t size(const world::WorldDocument&) const { return matches_.size(); }
    [[nodiscard]] std::size_t index(std::size_t row) const { return matches_[row]; }
    [[nodiscard]] std::span<const std::size_t> rows() const { return matches_; }
private:
    static bool accepts(SceneKind kind,const WorldObject& o) {
        const auto* box=std::get_if<world::WorldBox>(&o.data);
        switch (kind) {
            case SceneKind::Mesh:return std::holds_alternative<world::WorldMeshInstance>(o.data);
            case SceneKind::Box:return box!=nullptr;
            case SceneKind::Textured:return !o.textureAssetId.empty();
            case SceneKind::BlockingBox:return box&&box->blocksMovement;
            case SceneKind::System:return !groupGeometry(o);
            case SceneKind::All:return true;
        }
        return false;
    }
    static std::string folded(std::string_view value) {
        std::string text(value);
        for (auto& ch:text) if (ch>='A'&&ch<='Z') ch=static_cast<char>(ch-'A'+'a');
        return text;
    }
    struct Key {
        std::string id,name,asset,texture;
        void assign(const WorldObject& o) {
            id=folded(o.id);
            name=folded(o.name);
            texture=folded(o.textureAssetId);
            asset.clear();
            if (const auto* mesh=std::get_if<world::WorldMeshInstance>(&o.data)) asset=folded(mesh->assetId);
            else if (const auto* ref=std::get_if<world::WorldAssetReference>(&o.data)) asset=folded(ref->assetId);
        }
        [[nodiscard]] bool matches(std::string_view term) const {
            if (term.starts_with("id:")) return id.contains(term.substr(3));
            if (term.starts_with("name:")) return name.contains(term.substr(5));
            if (term.starts_with("asset:")) return !asset.empty()&&asset.contains(term.substr(6));
            if (term.starts_with("tex:")) return !texture.empty()&&texture.contains(term.substr(4));
            return name.contains(term)||id.contains(term)||asset.contains(term)||texture.contains(term);
        }
    };
    const world::WorldDocument* document_{};
    const EditorSession* selection_{};
    std::uint64_t generation_{},revision_{},version_{};
    SceneKind kind_=SceneKind::All;
    std::string query_;
    std::vector<Key> keys_;
    std::vector<std::size_t> matches_;
};
} // namespace novacore::editor
