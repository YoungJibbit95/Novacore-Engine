#pragma once

#include "novacore/render/LocalIrradiance.hpp"

#include <algorithm>
#include <array>
#include <cassert>
#include <cstdint>
#include <span>

// Clang vector swizzles and GLSL built-ins. Execute the real production
// lookup on a borrowed field, including packed byte order and address math.
namespace irradiance_test {
using uint = std::uint32_t;
using vec3 = float __attribute__((ext_vector_type(3)));
using vec4 = float __attribute__((ext_vector_type(4)));
using uvec3 = uint __attribute__((ext_vector_type(3)));
using uvec4 = uint __attribute__((ext_vector_type(4)));
using mask3 = int __attribute__((ext_vector_type(3)));
using std::max;
using std::min;

struct Reads {
    std::span<const std::array<uint, 4>> data;
    unsigned count{};
    uvec4 operator[](uint i) {
        assert(i < data.size() && count < 8);
        ++count;
        const auto& v = data[i];
        return {v[0], v[1], v[2], v[3]};
    }
};
inline struct {
    vec4 origin, spacing;
    uvec4 dimensions;
    Reads probes;
} local_irradiance;

inline vec3 make3(float a) { return a; }
inline vec3 make3(float a, float b, float c) { return {a, b, c}; }
inline vec3 make3(uvec3 v) { return __builtin_convertvector(v, vec3); }
inline uvec3 makeU3(vec3 v) { return __builtin_convertvector(v, uvec3); }
inline vec4 make4(float a) { return a; }
inline vec4 make4(vec3 a, float b) { return {a.x, a.y, a.z, b}; }
inline vec3 min(vec3 a, vec3 b) { return __builtin_elementwise_min(a, b); }
inline vec3 max(vec3 a, vec3 b) { return __builtin_elementwise_max(a, b); }
inline vec3 clamp(vec3 x, vec3 a, vec3 b) { return max(min(x, b), a); }
inline vec3 floor(vec3 v) { return __builtin_elementwise_floor(v); }
using std::abs;
inline float mix(float a, float b, float v) { return a + (b - a) * v; }
inline mask3 greaterThanEqual(vec3 a, vec3 b) { return a >= b; }
inline vec3 mix(vec3 a, vec3 b, mask3 v) { return v ? b : a; }
inline vec3 mix(vec3 a, vec3 b, float v) { return a + (b - a) * v; }
inline float dot(vec3 a, vec3 b) { return a.x*b.x + a.y*b.y + a.z*b.z; }
inline float smoothstep(float a, float b, float x) {
    const float t = std::clamp((x-a)/(b-a), 0.f, 1.f);
    return t*t*(3.f-2.f*t);
}
inline vec4 unpackUnorm4x8(uint v) {
    uvec4 bytes = {v & 255u, v >> 8 & 255u, v >> 16 & 255u, v >> 24};
    return __builtin_convertvector(bytes, vec4) / 255.f;
}

#define vec3(...) make3(__VA_ARGS__)
#define vec4(...) make4(__VA_ARGS__)
#define uvec3(...) makeU3(__VA_ARGS__)
#define LOCAL_IRRADIANCE_CPU_FIXTURE
#include "../../shaders/vulkan/lighting/local_irradiance.glsl"
#undef LOCAL_IRRADIANCE_CPU_FIXTURE
#undef uvec3
#undef vec4
#undef vec3

inline vec3 sample(const novacore::render::LocalIrradianceField& field, vec3 position, vec3 normal) {
    const auto& o = field.origin;
    const auto& s = field.spacing;
    const auto& n = field.dimensions;
    local_irradiance = {{o[0], o[1], o[2], o[3]}, {s[0], s[1], s[2], s[3]},
                        {n[0], n[1], n[2], n[3]}, {field.probes}};
    return localIrradianceFactor(position, normal);
}
} // namespace irradiance_test
