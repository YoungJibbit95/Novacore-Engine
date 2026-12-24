#pragma once

#include "novacore/animation/GripProfile.hpp"
#include "novacore/render/Renderer.hpp"

#include <filesystem>
#include <string>
#include <vector>

namespace novacore::editor {
class AssetBrowser;
class CharacterPreview;
struct StudioPanelState;

class CharacterGrip final {
public:
    explicit CharacterGrip(render::Renderer& renderer) : renderer_(renderer) {}
    void discover(const AssetBrowser& browser);
    void prepare(const AssetBrowser& browser, std::string_view character);
    void suspend();
    [[nodiscard]] bool dirty() const { return dirty_; }
    void inspect(const AssetBrowser& browser, CharacterPreview& character, StudioPanelState& probes);
    [[nodiscard]] std::string_view preferredCharacter() const;
    [[nodiscard]] std::optional<render::RenderMesh3D> draw(const CharacterPreview& character) const;
private:
    struct Entry {
        std::filesystem::path path;
        animation::GripProfile saved;
    };
    void select(std::size_t index);
    render::Renderer& renderer_;
    std::vector<Entry> profiles_;
    std::vector<assets::GltfNodeMarker> markers_;
    animation::GripProfile working_;
    render::MeshResourceHandle handle_;
    std::size_t revision_ = 0, selected_ = 0;
    bool firstPerson_ = false;
    bool attempted_ = false, dirty_ = false;
    std::string error_, libraryError_;
};
}
