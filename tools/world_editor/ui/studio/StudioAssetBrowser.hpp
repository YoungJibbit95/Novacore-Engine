#pragma once
#include "assets/AssetBrowser.hpp"
#include "assets/Meadow.hpp"
#include "document/MeshReplacement.hpp"
#include "document/PaletteLibrary.hpp"
#include <array>
#include <cstdint>
#include <optional>
#include <string>
#include <vector>

namespace novacore::editor {
class AssetPreview;
class WorldMeshResources;
struct EditorSession;
struct StudioPanelState;
struct Rect;
// Record immutable measurements, never a borrowed catalog row or a second
// renderer handle. Switching A/B always opens the real selected asset.
struct CatalogSample {
    std::string id;
    math::Vec3 size{};
    bool blocks{};
    std::uint64_t estimatedBytes{};
};
struct AssetBrowserState {
    struct Palettes {
        palette::Library library;
        struct Row { std::size_t count{}; std::string error; };
        std::vector<Row> rows;
        std::vector<palette::Entry> choices;
        std::array<char,129> name{},search{};
        std::string error,choiceError;
        enum class Edit { None, New, Rename, Add, Replace } edit{};
        int current=0,selected=-1,pending=-1;
        bool active=false,refresh=true,missingOnly=false;
        const palette::Palette* list() const {
            return std::size_t(current)<library.palettes.size()?&library.palettes[current]:nullptr;
        }
        const palette::Entry* entry() const {
            return list()&&std::size_t(selected)<list()->entries.size()?&list()->entries[selected]:nullptr;
        }
    } palettes;
    struct KitLibrary {
        std::array<char,129> name{};
        std::vector<std::string> names;
        std::string selected,error,saveError;
        bool active=false,openRequested=false,refresh=false;
    } kits;
    MeadowSettings meadow;
    MeadowPalette meadowPalette;
    bool meadowSurface=true;
    std::array<char,256> search{};
    std::string objectTag,objectUsed;
    std::string tag,folder,category,selected,inspected;
    AssetCategoryCounts categoryCounts;
    int kind=0;
    std::string queryUsed,tagUsed,folderUsed,categoryUsed;
    int kindUsed=-1;
    std::size_t revisionUsed=0;
    std::vector<std::size_t> matches;
    const AssetBrowser* catalog{};
    std::size_t catalogRevision{};
    CatalogSample reference,candidate;
    std::string previewError;
    bool previewInContent=false;
    bool revealSelected=false;
    bool inMap=false;
    std::uint64_t mapVersionUsed=0;
    bool details=false;
    // Cached IDs only. Never retain object pointers across history edits.
    std::string activeMesh,activeTexture;
    std::uint64_t linkVersion{},linkSelection{};
    bool linksInitialized=false;
    enum class View { Adaptive, Tiles, List };
    View view=View::Adaptive;
    bool resetScroll=false;
    int previousColumns=0;
    std::string replacementTarget,replacementError;
    std::uint64_t selectionUsed{},generationUsed{},editUsed{};
    std::size_t replaceable{};
    MovementImpact movement;
};
bool drawMeadowButton(const AssetBrowser& browser,AssetPreview& preview,WorldMeshResources& resources,
                      EditorSession& editor,AssetBrowserState& state,StudioPanelState& probes);
// Reveal a catalog record without altering the world document or history.
bool revealStudioAsset(const AssetBrowser& browser,AssetBrowserState& state,std::string_view id);
// Only the unobstructed native Content viewport accepts orbit and wheel.
void navigateStudioAssetPreview(AssetPreview& preview,Rect region,bool kitPreview=false);
// True for a successful placement arm or a Content command returning to World.
bool drawStudioAssets(const AssetBrowser& browser,AssetPreview& preview,WorldMeshResources& resources,EditorSession& editor,
                      AssetBrowserState& state,StudioPanelState& probes,bool enabled,
                      std::optional<std::string>& dragAsset,bool catalogWorkspace=false);
} // namespace novacore::editor
