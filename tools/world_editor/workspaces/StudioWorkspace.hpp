#pragma once
#include <array>
#include <optional>
#include <string_view>

namespace novacore::editor {
enum class Workspace { World, Character, Animation, Diagnostics, Content };
struct WorkspaceDescriptor {
    Workspace id;
    std::string_view key,label;
};
inline constexpr std::array supportedWorkspaces{
    WorkspaceDescriptor{Workspace::World,"world","Map & World"},
    WorkspaceDescriptor{Workspace::Character,"character","Character"},
    WorkspaceDescriptor{Workspace::Animation,"animation","Skeleton & Animation"},
    WorkspaceDescriptor{Workspace::Diagnostics,"diagnostics","Engine Diagnostics"},
    WorkspaceDescriptor{Workspace::Content,"content","Content Browser"}
};
inline constexpr std::array plannedWorkspaces{
    "Rigging & Item Attachment",
    "Third Person Presentation","Materials & Lighting",
    "Gameplay Studio","UI & Menu Editor"
};
[[nodiscard]] inline std::string_view workspaceKey(Workspace value) {
    for (const auto& item:supportedWorkspaces) if (item.id==value) return item.key;
    return {};
}
[[nodiscard]] inline std::optional<Workspace> parseWorkspace(std::string_view key) {
    for (const auto& item:supportedWorkspaces) if (item.key==key) return item.id;
    return {};
}
struct WorkspaceState {
    Workspace active=Workspace::World;
    bool initialSelection=true;
    bool firstPersonAvailable=false,firstPerson=false;
    [[nodiscard]] bool select(Workspace next,bool gestureActive) {
        if (gestureActive||next==active||workspaceKey(next).empty()) return false;
        active=next; return true;
    }
};
} // namespace novacore::editor
