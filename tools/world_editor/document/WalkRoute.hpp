#pragma once
#include "novacore/math/Types.hpp"
#include "novacore/physics/CharacterController.hpp"
#include <cstddef>
#include <string>
#include <vector>

namespace novacore::editor::route {
using math::Vec3;
struct Profile {
    float radius=.4F,standing=1.8F,crouching=1.35F,step=.4F,snapDown=.35F;
};
struct Route {
    std::string name;
    std::vector<Vec3> points; // ordered foot contacts, in world metres
};
inline constexpr std::size_t maxPoints=256;
enum class Kind { Walk, Crouch, Step, Fall, Blocked };
struct Sample {
    Vec3 feet{};
    Kind kind=Kind::Walk;
    std::string object;
    std::size_t segment{}; // zero based, from points[segment] to points[segment+1]
};
struct Report {
    std::vector<Sample> samples;
    std::string firstBlocker,error;
    float distance{};
};
struct Obstacle {
    std::string id;
    Vec3 center{},half{};
    float yawDegrees{};
    physics::SurfaceKind kind=physics::SurfaceKind::Cover;
};
} // namespace novacore::editor::route
