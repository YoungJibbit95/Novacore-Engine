#include "../engine/src/render/postprocessing/resolve/HdrResolvePlan.hpp"
#include <limits>

using namespace novacore::render::detail;

static_assert(sizeof(HdrResolveSettings) == 8);
static_assert(hdrResolveSettings(false, false, false).flags == 0);
static_assert(hdrResolveSettings(false, false, true).flags == 2);
static_assert(hdrResolveSettings(true, true, false).flags == 1);
static_assert(hdrResolveSettings(true, true, true).flags == 3);
static_assert(hdrResolveSettings(true, false, false).encodeSrgb == 1);
static_assert(hdrResolveSettings(false, true, true).encodeSrgb == 0);

int main() {
    if (hdrDimension(1920, 0.75F) != 1440 || hdrDimension(1080, 0.85F) != 918) return 1;
    if (hdrDimension(1, 0.5F) != 1 || hdrDimension(0, 0.5F) != 0) return 2;
    if (hdrDimension(1919, -1.0F) != 960 || hdrDimension(1919, 2.0F) != 1919) return 3;
    if (hdrDimension(1080, std::numeric_limits<float>::quiet_NaN()) != 1080) return 4;
    if (hdrDimension(1080, -std::numeric_limits<float>::infinity()) != 1080) return 5;
    constexpr auto max = std::numeric_limits<std::uint32_t>::max();
    if (hdrDimension(max, 1.0F) != max || hdrDimension(max, 0.5F) != 2147483648U) return 6;
    return 0;
}
