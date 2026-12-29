#pragma once
#include "document/WalkLibrary.hpp"
#include <limits>

namespace novacore::editor {
inline int walkLibraryContracts(const std::filesystem::path& temp) {
    namespace fs=std::filesystem;
    using route::Library;
    using route::Route;
    const auto root=temp/"walk-project";
    fs::create_directory(root);
    const auto studio=root/"configs/studio";
    const auto folder=studio/"routes/town.a";
    const auto file=folder/"Arcade.route.json";
    const auto profile=studio/"walk-profile.json";
    const Library a{root,"town.a"},b{root,"town.b"};
    std::vector<std::string> names{"previous"};
    route::Profile p;
    p.radius=.33F;
    if (!a.list(names).empty()||!names.empty()||!a.profile(p).empty()||p.radius!=.33F||
        !Library{{},""}.profile(p).empty()||fs::exists(root/"configs")) return 1080;
    const Route axis{"Arcade",{{-1.2345678F,0,9},{0,.23456781F,7.3F},{4,3.8F,-6}}};
    Route flank{"Caf\xc3\xa9 side",{{0,1.25F,0},{.4F,.5F,2}}};
    for (const auto& bad:{"","..","../outside","sub\\route","C:temp","CON","Lpt1","path."," a","x##y","\xff"}) {
        Route candidate{bad,axis.points};
        if (a.save(candidate,true).empty()||a.load(bad,candidate).empty()||a.remove(bad).empty()) return 1081;
    }
    for (const auto& bad:{"","..","../outside","a/b","C:\\temp","aux.ini","town."})
        if (Library(root,bad).save(axis,true).empty()) return 1082;
    if (fs::exists(studio)||!a.save(flank,false).empty()||!a.save(axis,false).empty()) return 1083;
    const Library reopened{root,"town.a"};
    Route out;
    const auto matches=[&](const Route& expected) {
        return out.name==expected.name&&std::ranges::equal(out.points,expected.points,[](auto x,auto y){
            return x.x==y.x&&x.y==y.y&&x.z==y.z;
        });
    };
    if (!reopened.list(names).empty()||names!=std::vector{axis.name,flank.name}||
        !reopened.load(flank.name,out).empty()||!matches(flank)||
        !reopened.load(axis.name,out).empty()||!matches(axis)) return 1084;
    if (!b.list(names).empty()||!names.empty()||b.load(axis.name,out).empty()||!matches(axis)) return 1085;
    Route changed{axis.name,flank.points};
    if (!b.save(changed,false).empty()||a.save(changed,false).empty()||
        !a.load(axis.name,out).empty()||!matches(axis)) return 1086;
    const auto staged=folder/"Arcade.route.json.tmp";
    std::ofstream(staged)<<"held";
    if (a.save(changed,true).empty()||fs::file_size(staged)!=4) return 1087;
    fs::remove(staged);
    for (const float invalid:{std::numeric_limits<float>::quiet_NaN(),std::numeric_limits<float>::infinity(),
                              world::kWorldCoordinateLimit+1}) {
        Route corrupt=axis;
        corrupt.points[1].y=invalid;
        if (a.save(corrupt,true).empty()) return 1088;
    }
    Route invalidCount=axis;
    invalidCount.points.resize(1);
    if (a.save(invalidCount,true).empty()) return 1089;
    invalidCount.points.resize(route::maxPoints+1);
    if (a.save(invalidCount,true).empty()||!a.load(axis.name,out).empty()||!matches(axis)) return 1090;
    if (!a.save(changed,true).empty()||!a.load(axis.name,out).empty()||!matches(changed)||
        !a.remove(axis.name).empty()||a.remove(axis.name).empty()||!b.load(axis.name,out).empty()||
        !matches(changed)||!a.list(names).empty()||names!=std::vector{flank.name}) return 1091;

    // Misfiled, malformed or foreign content must survive overwrite and removal attempts.
    fs::copy_file(studio/"routes/town.b/Arcade.route.json",file);
    if (a.load(axis.name,out).empty()||a.save(axis,true).empty()||a.remove(axis.name).empty()) return 1092;
    for (const auto& data:{"{}",R"({"studioRoute":1,"world":"town.a","name":"Other","points":[[1,2,3],[4,5,6]]})",
            R"({"studioRoute":1,"world":"town.a","name":"Arcade","points":[[1,2,3],[4,5,"6"]]})",
            R"({"studioRoute":1,"world":"town.a","name":"Arcade","points":[[1,2,3],[4,5,06]]})",
            R"({"studioRoute":1,"world":"town.a","name":"Arcade","points":[[1,2,3],[4,5,6]]} extra)"}) {
        std::ofstream(file,std::ios::binary)<<data;
        if (a.load(axis.name,out).empty()||!matches(changed)||a.save(axis,true).empty()||
            a.remove(axis.name).empty()||fs::file_size(file)!=std::string_view(data).size()) return 1093;
    }
    if (!a.load(flank.name,out).empty()||!matches(flank)) return 1094;
    fs::remove(file);
    std::error_code ec;
    const auto outside=temp/"external.route.json";
    std::ofstream(outside)<<route::storage::encode(axis,"town.a");
    fs::create_hard_link(outside,file,ec);
    if (!ec&&(a.load(axis.name,out).empty()||a.save(axis,true).empty()||a.remove(axis.name).empty())) return 1095;
    fs::create_directory(temp/"outside-routes");
    fs::create_directory_symlink(fs::absolute(temp/"outside-routes"),studio/"routes/alias",ec);
    if (!ec&&Library(root,"alias").save(axis,false).empty()) return 1096;

    std::ofstream(profile)<<R"({"step":0.26,"snapDown":0.3,"radius":0.34,"crouching":1.1,"standing":1.76})";
    if (!reopened.profile(p).empty()||p.radius!=.34F||p.standing!=1.76F||p.crouching!=1.1F||
        p.step!=.26F||p.snapDown!=.3F) return 1097;
    for (const auto& data:{"",R"({"radius":0.4})",
            R"({"radius":0.4,"standing":1.8,"crouching":0.7,"step":0.4,"snapDown":0.3})",
            R"({"radius":"0.4","standing":1.8,"crouching":1.3,"step":0.4,"snapDown":0.3})",
            R"({"radius":0.4,"standing":1.8,"crouching":1.3,"step":0.4,"step":0.3})",
            R"({"radius":0.4,"standing":1.8,"crouching":1.3,"step":-0.1,"snapDown":0.3})"}) {
        std::ofstream(profile)<<data;
        if (a.profile(p).empty()||p.radius!=.34F||p.step!=.26F) return 1098;
    }
    return 0;
}
} // namespace novacore::editor
