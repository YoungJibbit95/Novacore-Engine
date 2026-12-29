#pragma once
#include "document/WalkProbe.hpp"

#include <limits>

namespace novacore::editor {
inline int walkProbeContracts() {
    using namespace route;
    constexpr Profile player{.42F,1.8F,1.33F,.42F,.35F};
    const Obstacle base{"base",{0,-.5F,0},{16,.5F,4}};
    const Route axis{"axis",{{-13,0,0},{-3,0,0},{13,0,0}}};
    const auto count=[](const Report& r,Kind k) {
        return std::ranges::count(r.samples,k,&Sample::kind);
    };
    const auto reached=[](const Report& r,Vec3 end) {
        return r.error.empty()&&r.firstBlocker.empty()&&!r.samples.empty()&&
            r.samples.back().kind!=Kind::Fall&&math::length(r.samples.back().feet-end)<.001F;
    };
    const Obstacle pier{"pier",{0,1.5F,0},{.22F,1.5F,.22F}};
    auto result=probe(axis,player,{base,{"neighbor",{0,1,.69F},{.2F,1,.2F}}});
    if (!reached(result,axis.points.back())||result.distance!=26.F||
        count(result,Kind::Walk)!=static_cast<std::ptrdiff_t>(result.samples.size())) return 1301;
    result=probe(axis,player,{base,{"later",{7,1,0},{.2F,1,.2F}},pier});
    if (result.firstBlocker!="pier"||result.samples.empty()||result.samples.back().segment!=1||
        result.samples.back().kind!=Kind::Blocked||std::abs(result.samples.back().feet.x+.643F)>.003F) return 1302;
    result=probe({"inside",{{0,0,0},{3,0,0}}},player,{base,pier});
    if (result.firstBlocker!="pier"||result.samples.size()!=1||result.samples.front().feet.x!=0.F) return 1303;
    const Obstacle left{"left",{0,1,-.60F},{1,1,.20F}},right{"right",{0,1,.60F},{1,1,.20F}};
    result=probe({"pinched",{{0,0,0},{3,0,0}}},player,{base,right,left});
    if (result.firstBlocker!="left"||result.samples.size()!=1) return 1316;

    Obstacle lintel{"lintel",{0,1.6F,0},{1,.1F,2}};
    result=probe(axis,player,{base,lintel});
    if (!reached(result,axis.points.back())||count(result,Kind::Crouch)<15||result.samples.back().kind!=Kind::Walk)
        return 1304;
    result=probe({"inside",{{0,0,0},{3,0,0}}},player,{base,lintel});
    if (!reached(result,{3,0,0})||result.samples.front().kind!=Kind::Crouch) return 1305;
    result=probe(axis,player,{base,lintel,pier});
    if (result.firstBlocker!="pier"||!count(result,Kind::Crouch)) return 1306;
    lintel.center.y=1.42F;
    if (probe(axis,player,{base,lintel}).firstBlocker!="lintel") return 1307;

    const Obstacle roof{"upper",{0,3,0},{8,.15F,3}};
    const std::vector<Obstacle> stairs{base,roof,{"low",{.5F,.15F,0},{.5F,.15F,1}},
        {"high",{2.5F,.30F,0},{1.5F,.30F,1}}};
    Route climb{"stairs",{{-2,0,0},{2,.60F,0}}};
    result=probe(climb,player,stairs);
    if (!reached(result,climb.points.back())||count(result,Kind::Step)!=2) return 1308;
    std::ranges::reverse(climb.points);
    result=probe(climb,player,stairs);
    if (!reached(result,climb.points.back())||count(result,Kind::Step)!=2) return 1309;
    result=probe({"upper",{{-2,3.15F,0},{2,3.15F,0}}},player,stairs);
    if (!reached(result,{2,3.15F,0})||count(result,Kind::Step)) return 1310;
    result=probe({"wrong floor",{{-2,0,0},{-1,3.15F,0},{2,3.15F,0}}},player,stairs);
    if (result.error.empty()||result.samples.empty()||result.samples.back().feet.y!=0.F||
        result.samples.back().segment!=0||!result.firstBlocker.empty()) return 1311;
    result=probe(axis,player,{{"bank",{-7,-.5F,0},{7,.5F,2}},{"far",{8,-.5F,0},{6,.5F,2}}});
    if (result.samples.empty()||result.samples.back().kind!=Kind::Fall||!result.firstBlocker.empty()||
        result.samples.back().feet.x>=1.F) return 1312;
    // Reachable going up, but too far to follow without falling on the return.
    Obstacle curb{"curb",{1,.2F,0},{1,.2F,2}};
    Route rise{"curb",{{-1,0,0},{1,.40F,0}}};
    if (!reached(probe(rise,player,{base,curb}),rise.points.back())) return 1317;
    std::ranges::reverse(rise.points);
    result=probe(rise,player,{base,curb});
    if (result.samples.empty()||result.samples.back().kind!=Kind::Fall) return 1318;
    std::ranges::reverse(rise.points);
    curb.center.y=curb.half.y=.22F;
    if (probe(rise,player,{base,curb}).firstBlocker!="curb") return 1319;
    curb.center.y=curb.half.y=.1F;
    curb.kind=physics::SurfaceKind::Wall;
    if (probe(rise,player,{base,curb}).firstBlocker!="curb") return 1320;
    Obstacle proxy{"proxy",{0,1,1.2F},{1.2F,1,.1F},90.F,physics::SurfaceKind::Wall};
    if (probe(axis,player,{base,proxy}).firstBlocker!="proxy") return 1313;
    proxy.yawDegrees=0.F;
    if (!reached(probe(axis,player,{base,proxy}),axis.points.back())) return 1314;
    if (probe({"bad",{{},{std::numeric_limits<float>::infinity(),0,0}}},player,{base}).error.empty()||
        probe({"long",{{},{1000000,0,0}}},player,{base}).error.empty()) return 1315;
    return 0;
}
} // namespace novacore::editor
