#include "ui/studio/StudioDrawData.hpp"
#include "imgui.h"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <utility>

namespace novacore::editor {
namespace {
std::uint8_t premultiply(unsigned c,unsigned a) {
    return static_cast<std::uint8_t>((c*a+127U)/255U);
}
std::array<std::uint8_t,4> color(ImU32 c) {
    const unsigned a=(c>>IM_COL32_A_SHIFT)&255U;
    return {premultiply((c>>IM_COL32_R_SHIFT)&255U,a),
            premultiply((c>>IM_COL32_G_SHIFT)&255U,a),
            premultiply((c>>IM_COL32_B_SHIFT)&255U,a),static_cast<std::uint8_t>(a)};
}
bool finite(ImVec4 v) {
    return std::isfinite(v.x)&&std::isfinite(v.y)&&std::isfinite(v.z)&&std::isfinite(v.w);
}
}
std::shared_ptr<const render::UiTexture> createStudioFontAtlas(ImFontAtlas& fonts) {
    unsigned char* pixels=nullptr;
    int width=0,height=0;
    fonts.GetTexDataAsRGBA32(&pixels,&width,&height);
    if (!pixels||width<=0||height<=0||width>4096||height>4096) return {};
    auto texture=std::make_shared<render::UiTexture>();
    texture->width=static_cast<std::uint32_t>(width);
    texture->height=static_cast<std::uint32_t>(height);
    texture->rgba.assign(pixels,pixels+static_cast<std::size_t>(width)*height*4);
    for (std::size_t i=0;i<texture->rgba.size();i+=4)
        for (std::size_t j=0;j<3;++j) texture->rgba[i+j]=premultiply(texture->rgba[i+j],texture->rgba[i+3]);
    fonts.SetTexID(studioFontTextureId);
    return texture;
}
bool convertStudioDrawData(const ImDrawData& input,
    const std::shared_ptr<const render::UiTexture>& font,render::UiDrawData& output,std::string& error,
    const std::shared_ptr<const render::UiTexture>& thumbnails) {
    const auto fail=[&](const char* reason){error=reason; return false;};
    if (!input.Valid||!font||!font->valid()||input.TotalVtxCount<0||
        input.TotalIdxCount<0||input.TotalVtxCount>1000000||input.TotalIdxCount>3000000||
        input.CmdListsCount<0||input.CmdListsCount>10000||
        !std::isfinite(input.DisplayPos.x)||!std::isfinite(input.DisplayPos.y)||
        !std::isfinite(input.DisplaySize.x)||!std::isfinite(input.DisplaySize.y)||
        input.DisplaySize.x<=0||input.DisplaySize.y<=0) return fail("Invalid Studio draw input");
    render::UiDrawData candidate;
    candidate.width=input.DisplaySize.x; candidate.height=input.DisplaySize.y;
    candidate.vertices.reserve(static_cast<std::size_t>(input.TotalVtxCount));
    candidate.indices.reserve(static_cast<std::size_t>(input.TotalIdxCount));
    for (int listIndex=0;listIndex<input.CmdListsCount;++listIndex) {
        const auto* list=input.CmdLists[listIndex];
        if (!list||list->VtxBuffer.Size<0||list->IdxBuffer.Size<0||
            static_cast<std::size_t>(list->VtxBuffer.Size)>1000000-candidate.vertices.size())
            return fail("Studio vertex limit");
        const auto base=static_cast<std::uint32_t>(candidate.vertices.size());
        for (const auto& v:list->VtxBuffer)
            candidate.vertices.push_back({{v.pos.x-input.DisplayPos.x,v.pos.y-input.DisplayPos.y},
                {v.uv.x,v.uv.y},color(v.col)});
        for (const auto& cmd:list->CmdBuffer) {
            if (cmd.UserCallback) return fail("Unsupported Studio draw callback");
            if (!cmd.ElemCount) continue;
            const auto& texture=cmd.GetTexID()==studioThumbnailTextureId?thumbnails:font;
            if ((cmd.GetTexID()!=studioFontTextureId&&cmd.GetTexID()!=studioThumbnailTextureId)||!texture||!texture->valid())
                return fail("Unknown Studio texture ID");
            if (!finite(cmd.ClipRect)||cmd.IdxOffset>static_cast<unsigned>(list->IdxBuffer.Size)||
                cmd.ElemCount>static_cast<unsigned>(list->IdxBuffer.Size)-cmd.IdxOffset||
                cmd.ElemCount%3U||cmd.ElemCount>3000000-candidate.indices.size()||
                candidate.commands.size()>=10000) return fail("Invalid Studio draw range");
            const float x=std::clamp(cmd.ClipRect.x-input.DisplayPos.x,0.0F,candidate.width);
            const float y=std::clamp(cmd.ClipRect.y-input.DisplayPos.y,0.0F,candidate.height);
            const float right=std::clamp(cmd.ClipRect.z-input.DisplayPos.x,0.0F,candidate.width);
            const float bottom=std::clamp(cmd.ClipRect.w-input.DisplayPos.y,0.0F,candidate.height);
            if (right<=x||bottom<=y) continue;
            const auto first=static_cast<std::uint32_t>(candidate.indices.size());
            for (unsigned i=0;i<cmd.ElemCount;++i) {
                const auto local=static_cast<std::uint64_t>(cmd.VtxOffset)+list->IdxBuffer[cmd.IdxOffset+i];
                if (local>=static_cast<std::uint64_t>(list->VtxBuffer.Size)) return fail("Studio index outside draw list");
                candidate.indices.push_back(base+static_cast<std::uint32_t>(local));
            }
            candidate.commands.push_back({first,cmd.ElemCount,{x,y,right-x,bottom-y},texture});
        }
    }
    if (!candidate.valid()) return fail("Invalid converted Studio geometry");
    output=std::move(candidate);
    error.clear();
    return true;
}
} // namespace novacore::editor
