// Clang vector harness for pose_history.frag. The reference scene uses the
// engine cameras at both internal scales and separately supplied rig samples.
#include "render/postprocessing/history/PoseHistory.hpp"
#include <bit>
#include <cassert>
#include <cmath>
#include <cstdio>
#include <fstream>
#include <vector>

#include "pose_vectors.inc"
namespace pose {
using uint = unsigned;
ivec2 index2(vec2 v) { return __builtin_convertvector(v, ivec2); }
using ::index2;
vec2 mix(vec2 a,vec2 b,vec2 t) { return a+(b-a)*t; }
using std::log2;
uint packHalf2x16(vec2 value) {
    // All stamps are normal, exactly representable halves (or zero).
    if (!value.x) return 0;
    uint b = std::bit_cast<uint>(value.x);
    assert(((b>>23)&255u)>112 && ((b>>23)&255u)<143);
    return ((b>>16)&32768u) | ((((b>>23)&255u)-112u)<<10) | ((b>>13)&1023u);
}
vec2 unpackHalf2x16(uint b) {
    return {std::bit_cast<float>(((b&32768u)<<16) | ((((b>>10)&31u)+112)<<23) | ((b&1023u)<<13)),0};
}
uint flags;
vec4 previousClip, gl_FragCoord, result, color, taps[4];
ivec2 extent;
enum Texture {scene,prior};
ivec2 textureSize(Texture,int){return extent;}
unsigned reads=0;
bool discarded=false;
vec4 texelFetch(Texture image,ivec2 p,int) {
    assert(p.x>=0 && p.y>=0 && p.x<extent.x && p.y<extent.y);
    return image==scene ? color : taps[reads++];
}
#include "pose_shader.inc"
using namespace novacore::render;
using namespace novacore::render::detail;
using V = novacore::math::Vec3;
struct Sample { V eye,point; };

vec4 clip(const Mat4& m,V point) {
    vec4 result{};
    for(int i=0;i<4;i++)result[i]=m.at(i,0)*point.x+m.at(i,1)*point.y+m.at(i,2)*point.z+m.at(i,3);
    return result;
}

void receipt() {
    for(unsigned i=0;i<PoseOwnership::capacity;i++){
        unsigned key=PoseOwnership::tag(i);
        for(float z:{.02f,.35f,1.52f,15.f,80.f}){
            const auto code=poseStamp(key,z);
            assert(code<0 && code!=-1.f && poseMatch(code,key,poseBucket(z)));
            assert(!poseMatch(code,key,poseBucket(z*1.1f)) && !poseMatch(code,key%30+1,poseBucket(z)));
            assert(!poseMatch(-1.f,key,poseBucket(z)) && !poseMatch(z,key,poseBucket(z)));
        }
    }
    extent={1920,1080};
    gl_FragCoord={960.5f,540.5f,.5f,1.f/5};
    previousClip={0,0,4.9f,5};
    flags=1u|(1u<<5);
    color={.35f,.35f,.35f,0};
    for(auto& t:taps)t=vec4(vec3(.48f),poseStamp(1,5));
    auto dispatch=[](){reads=0;shade();assert(reads<=4);return result.r;};
    assert(dispatch()>.36f);
    for(auto& t:taps)t.a=poseStamp(2,5);
    assert(dispatch()==color.r);
    for(unsigned i=0;i<4;i++) taps[i].a=poseStamp(1,(i&1)?3.f:7.f);
    assert(dispatch()==color.r);
    for(auto& t:taps)t.a=poseStamp(1,5);
    flags=1;
    assert(dispatch()==color.r && !reads);
    flags=1u|(1u<<5);
    previousClip.w=-5;
    assert(dispatch()==color.r && !reads);
    previousClip={4.f,0,4.9f,5};
    assert(dispatch()==color.r && !reads);
    previousClip={0,0,4.9f,5};
    for(auto& t:taps)t.rgb=vec3(6.f);
    assert(dispatch()==color.r);
    color.a=5.f;
    dispatch();
    assert(discarded && !reads);
    discarded=false;
    color.a=poseStamp(1,5);
    for(unsigned view=1;view<=4;view++){
        flags=1u|(1u<<5)|(1u<<10)|(view<<16);
        dispatch();
        assert(!discarded && result.a==1.f && !any(isnan(result.rgb)));
    }
}

void route(const std::vector<Sample>& track,int width,bool fp) {
    extent={width,width*9/16};
    WorldHistoryCamera last{};
    RenderFrameInfo frame;
    frame.temporalResolve=true;
    vec4 lastClip{},lastColor{};
    unsigned matches=0, measured=0, blocked=0, fast=0;
    double baseline=0, filtered=0;
    for(unsigned i=0;i<track.size();++i) {
        auto& camera=frame.camera3D;
        camera.enabled=true;
        camera.position=track[i].eye;
        if(!fp){camera.position=camera.position+V{-1.52f,-.04f,.235f};camera.yawDegrees=90;camera.pitchDegrees=-4.7f;camera.verticalFovDegrees=40;}
        frame.resetTemporalHistory=i%83==0;
        auto params=historyParams(frame,last,extent.x,extent.y,i);
        last={camera,{params.sampling[0],params.sampling[1]},true};
        auto projection=jitterProjection(cameraViewProjection(fp?viewModelCamera(camera):camera,extent.x,extent.y),last.jitter);
        auto now=clip(projection,track[i].point);
        auto p=(.5f+.5f*now.xy/now.w)*vec2(extent);
        bool in=now.w>0 && now.z>0 && now.z<=now.w && all(p>=0.f) && all(p<vec2(extent));
        if(!in){last.valid=false;continue;}
        gl_FragCoord=vec4(std::floor(p.x)+.5f,std::floor(p.y)+.5f,now.z/now.w,1.f/now.w);
        previousClip=lastClip;
        const bool valid=params.sampling[2]>0;
        const bool covered=valid && i%17u==0;
        const unsigned tag=fp?2:1;
        const auto old=valid?tag:0;
        flags=tag|(old<<5)|((i&7)<<12)|(unsigned(fp)<<11);
        color=vec4(vec3(.4f+(i%2?.025f:-.025f)),fp?-1.f:0.f);
        for(auto& tap:taps)tap=covered?vec4(vec3(.3f),poseStamp(5,previousClip.w)):lastColor;
        reads=0;shade();assert(!discarded && reads<=4);
        if(covered || !valid){
            ++blocked;
            assert(result.r==color.r && (valid || reads==0));
        }else if(!reads)++fast;
        else {
            matches+=result.r!=color.r;
            baseline+=std::pow(color.r-.4f,2);
            filtered+=std::pow(result.r-.4f,2);
            ++measured;
        }
        lastClip=now;
        lastColor=result;
    }
    std::printf("%d %s samples %u accepted %u blocked/reset %u outside/fast %u synthetic RMS %.6f -> %.6f\n",
               width,fp?"fp":"tp",measured,matches,blocked,fast,std::sqrt(baseline/measured),std::sqrt(filtered/measured));
    std::fflush(stdout);
    assert(blocked>0 && matches>0 && filtered < .45*baseline);
}
} // namespace pose

int main(int argc,char** argv){
    pose::receipt();
    std::vector<pose::Sample> track;
    if(argc>1){
        std::ifstream input(argv[1]);
        pose::Sample s;
        while(input >> s.eye.x >> s.eye.y >> s.eye.z >> s.point.x >> s.point.y >> s.point.z)track.push_back(s);
    }else{
        for(int i=0;i<240;i++)
            track.push_back({{.01f*std::sin(.1f*i),1.7f,0},{.1f*std::cos(.035f*i),1.6f,.63f+.02f*std::sin(.3f*i)}});
    }
    assert(!track.empty());
    for(int width:{1536,1920})for(bool fp:{false,true})pose::route(track,width,fp);
}
