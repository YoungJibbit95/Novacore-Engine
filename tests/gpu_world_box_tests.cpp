#include "../engine/src/render/vulkan/passes/world/WorldBoxBatch.hpp"

#include <iostream>
#include <limits>

namespace {
using namespace novacore::render;
using namespace novacore::render::detail;

static_assert(worldBoxGroupCount(0) == 0 && worldBoxGroupCount(31) == 0);
static_assert(worldBoxGroupCount(32) == 1 && worldBoxGroupCount(128) == 1);
static_assert(worldBoxGroupCount(129) == 2 && worldBoxGroupCount(257) == 3);
static_assert(worldBoxGroupCount(8192) == 64 && worldBoxGroupCount(8193) == 0);
static_assert(worldBoxGroupCount(std::numeric_limits<std::size_t>::max()) == 0);

bool packet() {
    RenderBox3D box;
    box.center = {1, -3, 5};
    box.halfExtents = {-1, 0, 0.125F};
    box.color = {1.5F, 0.4F, 0.2F, 0.75F};
    for (bool receives : {false, true}) {
        for (bool casts : {false, true}) {
            box.receivesShadow = receives;
            box.castsShadow = casts;
            box.receivesLocalIrradiance = true;
            const auto instance = worldBoxInstance(box);
            if (instance.centerReceiver != std::array{1.0F, -3.0F, 5.0F, receives ? 1.0F : 0.0F} ||
                instance.extent != std::array{0.001F, 0.001F, 0.125F, casts ? 0.0F : 1.0F} ||
                instance.color != box.color) return false;
            box.receivesLocalIrradiance = false;
            const auto camera = worldBoxInstance(box);
            if (camera.centerReceiver != instance.centerReceiver || camera.color != instance.color ||
                camera.extent[3] != instance.extent[3] + 2.F) return false;
        }
    }
    return true;
}

bool planes() {
    auto clip = identity();
    clip.at(0, 3) = -2.0F;
    clip.at(2, 2) = 0.25F;
    const auto data = worldBoxCullConstants(clip, 257, true);
    if (data.count != 257 || data.cull != 1 || data.coefficientScale != std::array{1.0F, 1.0F, 0.25F, 2.0F} ||
        data.planes[0] != std::array{1.0F, 0.0F, 0.0F, -1.0F} ||
        data.planes[1] != std::array{-1.0F, 0.0F, 0.0F, 3.0F} ||
        data.planes[4] != std::array{0.0F, 0.0F, 0.25F, 0.0F} ||
        data.planes[5] != std::array{0.0F, 0.0F, -0.25F, 1.0F}) return false;
    if (worldBoxCullConstants(clip, 128, false).cull != 0) return false;
    clip.at(2, 0) = std::numeric_limits<float>::quiet_NaN();
    const auto invalid = worldBoxCullConstants(clip, 128, true);
    return invalid.cull == 0 && invalid.count == 128;
}
} // namespace

int main() {
    if (!packet()) return 1;
    if (!planes()) return 2;
    std::cout << "GPU world box batch boundaries, instance packing and frustum constants passed\n";
}
