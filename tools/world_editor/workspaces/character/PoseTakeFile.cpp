#include "workspaces/character/PoseTake.hpp"
#include <algorithm>
#include <array>
#include <fstream>
#include <iomanip>
#include <limits>
#include <locale>
#include <sstream>
#include <system_error>
#include <utility>

namespace novacore::editor {
namespace {
namespace fs=std::filesystem;
constexpr std::size_t byteLimit=4*1024*1024;
bool validName(std::string_view name) {
    return !name.empty() && name.size()<=48 && std::ranges::all_of(name,[](char c) {
        return (c>='a'&&c<='z') || (c>='A'&&c<='Z') || (c>='0'&&c<='9') || c=='_' || c=='-';
    });
}
bool localDirectory(const fs::path& path) {
    std::error_code ec;
    if (!fs::is_directory(fs::symlink_status(path,ec)) || ec) return false;
    const auto actual=fs::canonical(path,ec);
    return !ec && actual==path;
}
fs::path library(const fs::path& project,bool create) {
    if (project.empty()) return {};
    std::error_code ec;
    auto root=fs::canonical(project,ec);
    if (ec || !fs::is_directory(root,ec)) return {};
    const auto clips=root/"StudioClips";
    if (create) fs::create_directory(clips,ec);
    if (ec || !localDirectory(clips)) return {};
    return clips;
}
void writeTransform(std::ostream& out,const animation::Transform& v) {
    const auto t=v.translation;
    const auto q=v.rotation;
    const auto s=v.scale;
    out<<t.x<<' '<<t.y<<' '<<t.z<<' '<<q.x<<' '<<q.y<<' '<<q.z<<' '<<q.w<<' '
       <<s.x<<' '<<s.y<<' '<<s.z<<'\n';
}
bool readTransform(std::istream& in,animation::Transform& v) {
    auto& t=v.translation;
    auto& q=v.rotation;
    auto& s=v.scale;
    return bool(in>>t.x>>t.y>>t.z>>q.x>>q.y>>q.z>>q.w>>s.x>>s.y>>s.z);
}
bool equal(const animation::Transform& a,const animation::Transform& b) {
    const auto p=a.rotation,q=b.rotation;
    const auto t=a.translation,u=b.translation;
    const auto s=a.scale,v=b.scale;
    return t.x==u.x && t.y==u.y && t.z==u.z && s.x==v.x && s.y==v.y && s.z==v.z &&
           p.x==q.x && p.y==q.y && p.z==q.z && p.w==q.w;
}
} // namespace

bool PoseTake::saveNew(const fs::path& project,std::string_view character,std::string_view name) {
    if (!validName(name)) return fail("Use 1-48 letters, digits, underscores or hyphens.");
    if (!data_.revision || character.empty() || character.size()>1024) return fail("No character take to save.");
    std::ostringstream bytes;
    bytes.imbue(std::locale::classic());
    bytes<<std::setprecision(std::numeric_limits<float>::max_digits10);
    bytes<<"NOVA_TAKE "<<(sourceClip_<0?1:2)<<' '<<fps<<' '<<std::quoted(std::string(character))<<' '<<rig_.joints.size()<<'\n';
    for (const auto& joint:rig_.joints) {
        bytes<<std::quoted(joint.name)<<' '<<joint.parent<<' ';
        writeTransform(bytes,joint.bindLocal);
        if (!bytes || bytes.view().size()>byteLimit) return fail("Rig data exceeds 4 MiB.");
    }
    if (sourceClip_>=0)
        bytes<<sourceClip_<<' '<<sourceTime_<<' '<<std::quoted(clips_[sourceClip_].name)<<'\n';
    bytes<<last()<<' '<<(step()?1:0)<<' '<<data_.keys.size()<<'\n';
    for (const auto& key:data_.keys) {
        bytes<<key.joint<<' '<<key.frame<<' ';
        writeTransform(bytes,key.local);
    }
    bytes<<"END\n";
    if (!bytes || bytes.view().size()>byteLimit) return fail("Take exceeds 4 MiB.");

    const auto root=library(project,true);
    if (root.empty()) return fail("Cannot open a local StudioClips folder in this project.");
    const auto folder=root/("take-"+std::string(name));
    std::error_code ec;
    // Reserve a new version exclusively. Neither imported assets nor previous
    // versions are overwrite targets. Readers only see the final filename.
    if (!fs::create_directory(folder,ec))
        return fail(ec?"Cannot create take directory.":"Name in use. Save with a new name.");
    if (!localDirectory(folder)) return fail("Take directory resolves outside the library.");
    const auto staging=folder/"writing.tmp";
    const auto path=folder/"motion.nct";
    // create_directory above owns the reservation, including on MinGW
    // runtimes without wide-path ios::noreplace support.
    std::ofstream out(staging,std::ios::binary);
    if (!out) {
        fs::remove(folder,ec);
        return fail("Cannot open a new take file.");
    }
    const auto data=bytes.view();
    out.write(data.data(),static_cast<std::streamsize>(data.size()));
    out.close();
    if (out) fs::rename(staging,path,ec);
    if (!out || ec) {
        fs::remove(staging,ec);
        fs::remove(folder,ec);
        return fail("Write failed. The take remains in memory.");
    }
    saved_=data_.revision;
    message_="Saved StudioClips/take-"+std::string(name)+"/motion.nct";
    return true;
}

bool PoseTake::load(const fs::path& project,std::string_view character,std::string_view name) {
    if (dirty()) return fail("Save or discard this take first.");
    if (!validName(name) || character.empty()) return fail("Enter a take name and select a character.");
    const auto root=library(project,false);
    if (root.empty()) return fail("No local StudioClips folder in this project.");
    const auto folder=root/("take-"+std::string(name));
    const auto path=folder/"motion.nct";
    std::error_code ec;
    if (!localDirectory(folder) || !fs::is_regular_file(fs::symlink_status(path,ec)) || ec)
        return fail("No regular motion.nct at that take.");
    std::ifstream file(path,std::ios::binary);
    if (!file) return fail("Cannot read take.");
    std::string bytes;
    std::array<char,16384> chunk{};
    while (file) {
        file.read(chunk.data(),static_cast<std::streamsize>(chunk.size()));
        const auto count=static_cast<std::size_t>(file.gcount());
        if (count>byteLimit-bytes.size()) return fail("Take exceeds 4 MiB.");
        bytes.append(chunk.data(),count);
    }
    if (file.bad() || !file.eof()) return fail("Read failed.");
    std::istringstream input(std::move(bytes));
    input.imbue(std::locale::classic());
    std::string tag,id;
    int version{},rate{};
    std::size_t joints{};
    if (!(input>>tag>>version>>rate>>std::quoted(id)>>joints) || tag!="NOVA_TAKE" || (version!=1 && version!=2) || rate!=fps)
        return fail("Unsupported take version or frame rate.");
    if (id!=character || joints!=rig_.joints.size()) return fail("This take belongs to another rig.");
    for (const auto& joint:rig_.joints) {
        std::string bone;
        int parent{};
        animation::Transform bind;
        if (!(input>>std::quoted(bone)>>parent) || !readTransform(input,bind) ||
            joint.name!=bone || joint.parent!=parent || !equal(bind,joint.bindLocal))
            return fail("Joint order, names, parents or bind transforms differ.");
    }
    int clip=-1;
    float time=0;
    if (version==2) {
        std::string source;
        if (!(input>>clip>>time>>std::quoted(source)) || clip<0 ||
            static_cast<std::size_t>(clip)>=clips_.size() || clips_[clip].name!=source)
            return fail("The original animation clip is missing or changed.");
    }
    State candidate;
    std::size_t count{};
    int mode{};
    if (!(input>>candidate.last>>mode>>count) || (mode!=0 && mode!=1) || !count || count>maxKeys)
        return fail("Invalid length, interpolation or key count.");
    candidate.step=mode==1;
    candidate.keys.resize(count);
    for (auto& k:candidate.keys)
        if (!(input>>k.joint>>k.frame) || !readTransform(input,k.local)) return fail("Invalid or truncated key.");
    if (!(input>>tag) || tag!="END" || !(input>>std::ws).eof()) return fail("Unexpected trailing or incomplete data.");
    if (!initialize(std::move(candidate),clip,time)) return false;
    saved_=data_.revision;
    message_="Loaded "+std::string(name);
    return true;
}
} // namespace novacore::editor
