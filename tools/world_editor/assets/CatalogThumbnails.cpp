#include "assets/CatalogThumbnails.hpp"
#include <algorithm>
#include <fstream>

namespace novacore::editor {
CatalogThumbnails CatalogThumbnails::load(const std::filesystem::path& path) {
    constexpr unsigned tile=40,maxTiles=1024;
    struct Tile { std::string id; std::array<unsigned char,tile*tile*3> rgb; };
    std::ifstream input(path,std::ios::binary);
    char magic[6]{};
    if (!input.read(magic,sizeof(magic))||std::string_view(magic,6)!="NCTH1\n") return {};
    std::vector<Tile> tiles;
    while (input.peek()!=std::char_traits<char>::eof()) {
        auto& next=tiles.emplace_back();
        char name[256]{};
        if (tiles.size()>maxTiles||!input.getline(name,sizeof(name))||!name[0]||
            !input.read(reinterpret_cast<char*>(next.rgb.data()),next.rgb.size())) return {};
        next.id=name;
    }
    if (tiles.empty()) return {};
    const auto count=static_cast<unsigned>(tiles.size());
    const unsigned cols=std::min(count,32U);
    auto atlas=std::make_shared<render::UiTexture>();
    atlas->width=cols*tile;
    atlas->height=((count+cols-1)/cols)*tile;
    atlas->rgba.resize(atlas->width*atlas->height*4);
    CatalogThumbnails result;
    for (unsigned index=0;index<count;++index) {
        const auto& item=tiles[index];
        const unsigned x=index%cols*tile,y=index/cols*tile;
        const std::array uv{(x+0.5F)/atlas->width,(y+0.5F)/atlas->height,
                            (x+tile-0.5F)/atlas->width,(y+tile-0.5F)/atlas->height};
        if (!result.uv.emplace(item.id,uv).second) return {};
        for (unsigned row=0;row<tile;++row) for (unsigned col=0;col<tile;++col) {
            const auto rgb=(row*tile+col)*3;
            const auto rgba=((y+row)*atlas->width+x+col)*4;
            std::copy_n(&item.rgb[rgb],3,&atlas->rgba[rgba]);
            atlas->rgba[rgba+3]=255;
        }
    }
    result.atlas=std::move(atlas);
    return result;
}
} // namespace novacore::editor
