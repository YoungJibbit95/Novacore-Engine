#pragma once
#include "novacore/math/Types.hpp"
#include <array>
#include <cstdint>
#include <optional>
#include <string>
#include <string_view>

namespace novacore::render { class Renderer; }
namespace novacore::editor {
struct EditorSession;
struct StudioOptions;
struct StudioPanelState;
class AssetBrowser;
enum class Workspace;

// One local snapshot per dialog. No paths, file contents, logs or credentials.
struct AgentContext {
    std::string project,map,selection,diagnostics;
    std::string objectId,request;
    std::uint64_t generation{},revision{},selectionVersion{};
    math::Vec3 origin{};
};
struct AgentOptions {
    bool project=false,map=false,selection=false,diagnostics=false;
};
struct AgentDialog {
    AgentContext context;
    AgentOptions include;
    std::array<char,1024> task{};
    std::string copied,reply,message;
    bool confirm=false;
};

AgentContext captureAgentContext(EditorSession& editor,const AssetBrowser* browser,
    Workspace workspace,const StudioOptions& options,const render::Renderer& renderer,
    std::string_view selectedAsset,bool allowMove);
std::string agentBrief(const AgentContext& context,AgentOptions include,std::string_view task);
std::optional<math::Vec3> reviewAgentMove(const EditorSession& editor,const AgentContext& context,
    std::string_view reply);
bool applyAgentMove(EditorSession& editor,const AgentContext& context,std::string_view reply);

void drawAgentDialog(AgentDialog& dialog,bool open,EditorSession& editor,const AssetBrowser* browser,
    Workspace workspace,const StudioOptions& options,const render::Renderer& renderer,
    std::string_view selectedAsset,StudioPanelState& panels,bool enabled,bool allowMove);
} // namespace novacore::editor
