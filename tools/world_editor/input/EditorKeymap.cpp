#include "input/EditorKeymap.hpp"

#include <algorithm>
#include <fstream>
#include <utility>

namespace novacore::editor {
namespace {
using A=EditorAction;
using K=platform::InputControlKind;
constexpr std::size_t idx(A a) { return static_cast<std::size_t>(a); }
constexpr EditorChord key(unsigned code,unsigned mods=0) {
    return {{K::KeyboardKey,static_cast<std::uint16_t>(code)},mods};
}
constexpr EditorChord rmb() { return {{K::MouseButton,3},0}; }
constexpr std::array<std::string_view,idx(A::Count)> names{
    "camera","camera_alternate","forward","backward","left","right","up","down","boost","precision","level_flight",
    "add_box","duplicate","delete","undo","redo","redo_alternate","save","save_as","open",
    "reload","focus","help","select_tool","translate_tool","rotate_tool","scale_tool",
    "overview","player_view","save_view","recall_view","previous_view"
};
constexpr std::array<EditorChord,idx(A::Count)> defaults{
    key(32),rmb(),key('W'),key('S'),key('A'),key('D'),key('E'),key('Q'),key(keyShift),
    key('C'),key('X'),
    key('B'),key('D',modCtrl),key(keyDelete),key('Z',modCtrl),key('Y',modCtrl),
    key('Z',modCtrl|modShift),key('S',modCtrl),key('S',modCtrl|modShift),key('O',modCtrl),
    key('R',modCtrl),key('F'),key(keyF1),key('Q'),key('W'),key('E'),key('R'),
    key('F',modShift),key('G',modShift),key('1',modCtrl),key('1'),key('B',modShift)
};
unsigned modifiers(const platform::InputSnapshot& keys) {
    unsigned result=0;
    if (keys.isDown(key(keyShift).control)) result|=modShift;
    if (keys.isDown(key(keyCtrl).control)) result|=modCtrl;
    if (keys.isDown(key(keyAlt).control)) result|=modAlt;
    if (keys.isDown(key(keySuper).control)) result|=modSuper;
    return result;
}
std::string_view trim(std::string_view text) {
    const auto first=text.find_first_not_of(" \t\r");
    if (first==std::string_view::npos) return {};
    return text.substr(first,text.find_last_not_of(" \t\r")-first+1);
}
std::optional<EditorChord> parseChord(std::string_view value) {
    unsigned mods=0;
    for (;;) {
        const auto plus=value.find('+');
        if (plus==std::string_view::npos) break;
        const auto part=trim(value.substr(0,plus));
        unsigned bit=0;
        if (part=="Ctrl") bit=modCtrl;
        else if (part=="Shift") bit=modShift;
        else if (part=="Alt") bit=modAlt;
        else return {};
        if (mods&bit) return {};
        mods|=bit;
        value=trim(value.substr(plus+1));
    }
    if (value.size()==1 && ((value[0]>='A'&&value[0]<='Z') ||
                            (value[0]>='0'&&value[0]<='9')))
        return key(static_cast<unsigned>(value[0]),mods);
    if (value=="Space") return key(32,mods);
    if (value=="Delete") return key(keyDelete,mods);
    if (value=="F1") return key(keyF1,mods);
    if (value=="Shift" && !mods) return key(keyShift);
    if (value=="RMB" && !mods) return rmb();
    return {};
}
bool sameControl(const EditorChord& a,const EditorChord& b) {
    return a.control.key()==b.control.key();
}
std::optional<std::string> validate(const std::array<EditorChord,idx(A::Count)>& map) {
    for (std::size_t i=0;i<map.size();++i) {
        const auto& chord=map[i];
        const bool held=i<idx(A::AddBox);
        if (held && chord.modifiers) return std::string(names[i])+": use an unmodified hold key";
        if (chord.control.kind==K::MouseButton && i>idx(A::CameraAlternate))
            return std::string(names[i])+": RMB is reserved for camera activation";
        if (chord.control.kind==K::KeyboardKey && chord.control.code==keyShift && i!=idx(A::Boost))
            return std::string(names[i])+": bare Shift is reserved for camera speed";
        for (std::size_t j=0;j<i;++j) {
            if (!sameControl(chord,map[j])) continue;
            // Held movement keys may also be editing chords in the other
            // context. Camera activators themselves cannot double as commands.
            if (held ||
                j<=idx(A::CameraAlternate) ||
                (j>=idx(A::AddBox) && chord.modifiers==map[j].modifiers))
                return "Conflicting bindings: "+std::string(names[j])+" / "+std::string(names[i]);
        }
    }
    return {};
}
} // namespace

EditorKeymap::EditorKeymap():chords_(defaults) {}
bool EditorKeymap::held(EditorAction action,const platform::InputSnapshot& keys) const {
    if (idx(action)>=idx(A::AddBox)) return false;
    // Shift is a speed modifier, not a different camera control context.
    if (modifiers(keys)&(modCtrl|modAlt|modSuper)) return false;
    return keys.isDown(chords_[idx(action)].control);
}
bool EditorKeymap::cameraTriggerDown(const platform::InputSnapshot& keys) const {
    return keys.isDown(chords_[idx(A::Camera)].control)||keys.isDown(chords_[idx(A::CameraAlternate)].control);
}
bool EditorKeymap::cameraHeld(const platform::InputSnapshot& keys) const {
    return held(A::Camera,keys)||held(A::CameraAlternate,keys);
}
std::optional<EditorAction> EditorKeymap::command(const platform::InputSnapshot& keys) const {
    const auto mods=modifiers(keys);
    for (std::size_t i=idx(A::AddBox);i<chords_.size();++i)
        if (chords_[i].modifiers==mods && keys.wasPressed(chords_[i].control))
            return static_cast<A>(i);
    return {};
}
std::string_view EditorKeymap::name(EditorAction action) {
    return idx(action)<names.size()?names[idx(action)]:std::string_view{};
}
std::string EditorKeymap::label(EditorAction action) const {
    if (idx(action)>=chords_.size()) return {};
    const auto& c=chords_[idx(action)];
    std::string result;
    if (c.modifiers&modCtrl) result+="Ctrl+";
    if (c.modifiers&modShift) result+="Shift+";
    if (c.modifiers&modAlt) result+="Alt+";
    if (c.control.kind==K::MouseButton) return result+"RMB";
    switch (c.control.code) {
    case 32: return result+"Space";
    case keyDelete: return result+"Delete";
    case keyF1: return result+"F1";
    case keyShift: return result+"Shift";
    default: result+=static_cast<char>(c.control.code); return result;
    }
}
std::optional<std::string> EditorKeymap::parse(std::string_view text) {
    if (text.size()>16384) return "Keymap exceeds 16 KiB";
    auto candidate=defaults;
    std::array<bool,idx(A::Count)> seen{};
    unsigned line=0;
    while (!text.empty()) {
        ++line;
        const auto newline=text.find('\n');
        auto row=trim(text.substr(0,newline));
        text=newline==std::string_view::npos?std::string_view{}:text.substr(newline+1);
        if (row.empty()||row.front()=='#') continue;
        const auto eq=row.find('=');
        const auto prefix="Keymap line "+std::to_string(line)+": ";
        if (eq==std::string_view::npos) return prefix+"expected action=key";
        const auto action=trim(row.substr(0,eq));
        const auto it=std::find(names.begin(),names.end(),action);
        if (it==names.end()) return prefix+"unknown action";
        const auto i=static_cast<std::size_t>(it-names.begin());
        if (seen[i]) return prefix+"duplicate action";
        const auto chord=parseChord(trim(row.substr(eq+1)));
        if (!chord) return prefix+"unsupported key/chord";
        candidate[i]=*chord; seen[i]=true;
    }
    if (auto error=validate(candidate)) return error;
    chords_=candidate;
    return {};
}
std::optional<std::string> EditorKeymap::load(const std::filesystem::path& path) {
    std::ifstream file(path,std::ios::binary);
    if (!file) return "Cannot open editor keymap";
    std::array<char,16385> buffer{};
    file.read(buffer.data(),static_cast<std::streamsize>(buffer.size()));
    if (file.bad()||(!file.eof()&&file.fail())) return "Cannot read editor keymap";
    return parse(std::string_view(buffer.data(),static_cast<std::size_t>(file.gcount())));
}

} // namespace novacore::editor
