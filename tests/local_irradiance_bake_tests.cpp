#include "novacore/render/LocalIrradianceBake.hpp"

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <limits>
#include <string_view>

namespace {
using namespace novacore::render;
using Packed = std::array<std::uint32_t, 4>;

void check(bool ok, std::string_view message) {
    if (!ok) {
        std::cerr << "local irradiance: " << message << '\n';
        std::exit(EXIT_FAILURE);
    }
}

Packed probe(const LocalIrradianceField& f, float x = 0.F, float z = 0.F, unsigned level = 1) {
    const auto ix = std::lround((x - f.origin[0]) / f.spacing[0]);
    const auto iz = std::lround((z - f.origin[2]) / f.spacing[2]);
    check(ix >= 0 && iz >= 0 && static_cast<unsigned>(ix) < f.dimensions[0] &&
          static_cast<unsigned>(iz) < f.dimensions[2] && level < f.dimensions[1], "test coordinate in grid");
    return f.probes.at(static_cast<unsigned>(ix) + f.dimensions[0] *
                       (level + f.dimensions[1] * static_cast<unsigned>(iz)));
}

unsigned lane(std::uint32_t word, unsigned channel = 0) {
    return (word >> (8 * channel)) & 255U;
}

constexpr IrradianceBox ground{{0, -0.25F, 0}, {14, 0.25F, 14}, {0.5F, 0.5F, 0.5F}};

void skyAndShelter() {
    std::vector<IrradianceBox> boxes{ground};
    const auto open = bakeLocalIrradiance(boxes);
    check(open && validLocalIrradiance(*open), "valid field");
    const auto outdoor = probe(*open);
    check(outdoor[0] == 0xffffffffU && lane(outdoor[1]) == 255, "unobstructed sky");
    check(lane(outdoor[1], 1) == 0 && lane(outdoor[1], 2) == 255 && lane(outdoor[1], 3) == 106,
          "ground restricts negative Y at 1.875 metres");
    check(lane(outdoor[3]) > 0 && lane(outdoor[3], 3) == 255, "floor reflects into air");
    boxes.push_back({{0, 3.2F, 0}, {4, 0.2F, 4}, {0.4F, 0.4F, 0.4F}});
    const auto covered = bakeLocalIrradiance(boxes);
    const auto gallery = probe(*covered);
    check(lane(gallery[1]) == 0 && lane(gallery[1], 2) == 64, "canopy limits sky and overhead clearance");
    check(lane(gallery[0]) > 0 && lane(gallery[0]) < 255, "lateral light under canopy");
    auto balcony = boxes;
    balcony.back().halfExtents.z = 3.F;
    const auto underEaves = probe(*bakeLocalIrradiance(balcony));
    check(lane(underEaves[1]) > 0 && lane(underEaves[1]) < 32, "shallow sky enters below the eaves");
    check(lane(probe(*covered, 0, 0, 3)[1]) == 255, "above canopy sees sky");
    check(probe(*open) == outdoor, "publishing a new world leaves old data immutable");
    boxes.push_back({{1.5F, 1.5F, 0}, {0.05F, 1.5F, 4}, {1, 0, 0}});
    const auto wall = bakeLocalIrradiance(boxes);
    const auto flank = probe(*wall);
    check(lane(flank[0]) < lane(flank[0], 1), "side wall suppresses incident light only toward that wall");
    check(lane(flank[2]) == 164 && lane(flank[2], 1) == 255, "signed X clearance");
    check(probe(*wall, 1.5F) == Packed{}, "probe inside a thin solid is invalid");
    boxes.push_back({{-1.5F, 1.5F, 0}, {0.05F, 1.5F, 4}, {1, 0, 0}});
    boxes.push_back({{0, 1.5F, 1.5F}, {4, 1.5F, 0.05F}, {0, 1, 0}});
    boxes.push_back({{0, 1.5F, -1.5F}, {4, 1.5F, 0.05F}, {0, 1, 0}});
    const auto sealed = probe(*bakeLocalIrradiance(boxes));
    check(sealed[0] == 0 && (sealed[1] & 65535U) == 0 && sealed[3] == 0xff000000U,
          "no sky or reflected energy in sealed room");
    boxes[1].center.x = 8.F;
    const auto courtyard = probe(*bakeLocalIrradiance(boxes));
    check(lane(courtyard[1]) > 0 && lane(courtyard[1]) < 255 && lane(courtyard[0]) < 128,
          "moving roof exposes courtyard to overhead light without reopening its sides");
}

void colorBarrier() {
    constexpr float nan = std::numeric_limits<float>::quiet_NaN();
    for (float yaw : {0.F, 45.F, 90.F}) {
        std::vector<IrradianceBox> boxes{
            ground, {{0, 3, 0}, {0.01F, 3, 12}, {}, yaw},
            {{1.5F, 3, -1.5F}, {0.35F, 3, 0.35F}, {1, 0, 0}}};
        const auto red = bakeLocalIrradiance(boxes);
        boxes.back().albedo = {0, nan, 2};
        const auto blue = bakeLocalIrradiance(boxes);
        check(probe(*red, -1.5F, 1.5F) == probe(*blue, -1.5F, 1.5F), "opaque partition blocks color");
        const auto sameSide = probe(*red, 2.25F, -1.5F);
        check(lane(sameSide[3]) > lane(sameSide[3], 2), "visible red surface contributes");
        check(lane(probe(*blue, 2.25F, -1.5F)[3], 2) > lane(sameSide[3], 2), "edited albedo rebakes");
        const auto diagonal = probe(*red, -0.75F, 0.75F);
        if (yaw == 45.F)
            check(lane(diagonal[2]) == 168 && lane(diagonal[2], 3) == 168, "rotated OBB, not its AABB");
    }

    std::vector<IrradianceBox> boxes{ground, {{1, 2, 0}, {0.1F, 2, 4}, {1, 0, 0}}};
    const auto visible = probe(*bakeLocalIrradiance(boxes));
    boxes.push_back({{0.5F, 2, 0}, {0.01F, 2, 4}, {}});
    const auto blocked = probe(*bakeLocalIrradiance(boxes));
    check(lane(visible[3]) > lane(visible[3], 2) && lane(blocked[3]) == lane(blocked[3], 2),
          "nearest hit blocks a colored surface even when the blocker is last");
    std::reverse(boxes.begin(), boxes.end());
    check(probe(*bakeLocalIrradiance(boxes)) == blocked, "first-hit depth independent of object order");
    boxes.push_back(boxes.front());
    boxes.back().albedo = {0, 0, 1};
    std::reverse(boxes.begin(), boxes.end());
    check(probe(*bakeLocalIrradiance(boxes)) == blocked, "coplanar blocker cannot gain color by reordering");

    for (float yaw : {15.F, 30.F, 45.F, 60.F, 75.F}) {
        const float angle = yaw * std::numbers::pi_v<float> / 180.F;
        boxes = {ground, {{0.175F, 3, 0}, {0.01F, 3, 12}, {}, yaw},
                 {{0.175F + std::cos(angle) * 1.3F, 3, -std::sin(angle) * 1.3F},
                  {0.1F, 3, 11}, {1, 0, 0}, yaw}};
        const auto occluded = probe(*bakeLocalIrradiance(boxes));
        boxes.erase(boxes.begin() + 1);
        const auto unoccluded = probe(*bakeLocalIrradiance(boxes));
        check(lane(occluded[3]) == lane(occluded[3], 2) && lane(unoccluded[3]) > lane(unoccluded[3], 2),
              "rotated thin partition blocks color and removing it restores the bounce");
    }
}

void limits() {
    check(!bakeLocalIrradiance({}), "no data disables the field");
    const std::array scene{ground};
    std::stop_source stop;
    check(bakeLocalIrradiance(scene, stop.get_token()) != nullptr, "active job bakes normally");
    stop.request_stop();
    check(!bakeLocalIrradiance(scene, stop.get_token()), "cancelled job does not publish a field");
    const std::array<IrradianceBox, 2> invalid{{{}, {{0, 0, 0}, {1, 1, 1}, {}, INFINITY}}};
    check(!bakeLocalIrradiance(invalid), "malformed geometry is skipped");
    for (const float halfWidth : {150.F, 20000.F}) {
        const std::array<IrradianceBox, 2> boxes{{
            {{0, -2.25F, 0}, {halfWidth, 0.25F, 114}, {}},
            {{1.5F, 1, 0}, {0.2F, 1, 2}, {}}}};
        const auto field = bakeLocalIrradiance(boxes);
        check(field && validLocalIrradiance(*field) && field->probes.size() <= kLocalIrradianceMaxProbes,
              "field remains bounded");
        check(field->origin[1] < -1.F && field->origin[1] + field->spacing[1] * 7.F > 8.F,
              "sunken floor and building band");
        check(lane(probe(*field, 0, 0, 2)[2]) < 255, "near wall in large field");
    }
}
} // namespace

int main() {
    skyAndShelter();
    colorBarrier();
    limits();
    std::cout << "local irradiance bake tests passed\n";
}
