#pragma once

#include "novacore/math/Types.hpp"

#include <array>
#include <cmath>
#include <cstddef>

namespace novacore::render::detail {

[[nodiscard]] inline float renderDegreesToRadians(float degrees) {
    constexpr float kPi = 3.14159265358979323846F;
    return degrees * (kPi / 180.0F);
}

[[nodiscard]] inline novacore::math::Vec3 normalizedRenderDirection(novacore::math::Vec3 value) {
    const float lengthSquared = value.lengthSquared();
    if (lengthSquared <= 0.000001F) {
        return novacore::math::Vec3{0.0F, 0.0F, 1.0F};
    }
    const float invLength = 1.0F / std::sqrt(lengthSquared);
    return novacore::math::Vec3{value.x * invLength, value.y * invLength, value.z * invLength};
}

struct Mat4 final {
    std::array<float, 16> value{};

    [[nodiscard]] float& at(std::size_t row, std::size_t column) { return value[column * 4U + row]; }
    [[nodiscard]] float at(std::size_t row, std::size_t column) const { return value[column * 4U + row]; }
};

[[nodiscard]] inline Mat4 identity() {
    Mat4 result{};
    for (std::size_t i = 0; i < 4; ++i) {
        result.at(i, i) = 1.0F;
    }
    return result;
}

[[nodiscard]] inline Mat4 multiply(const Mat4& lhs, const Mat4& rhs) {
    Mat4 result{};
    for (std::size_t row = 0; row < 4; ++row) {
        for (std::size_t column = 0; column < 4; ++column) {
            for (std::size_t k = 0; k < 4; ++k) {
                result.at(row, column) += lhs.at(row, k) * rhs.at(k, column);
            }
        }
    }
    return result;
}

[[nodiscard]] constexpr float dotVec3(math::Vec3 a, math::Vec3 b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

[[nodiscard]] constexpr math::Vec3 crossVec3(math::Vec3 a, math::Vec3 b) {
    return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
}

[[nodiscard]] inline bool finiteVec3(math::Vec3 value) {
    return std::isfinite(value.x) && std::isfinite(value.y) && std::isfinite(value.z);
}

[[nodiscard]] inline math::Vec3 transformAffinePoint(const Mat4& matrix, math::Vec3 point) {
    return {
        matrix.at(0, 0) * point.x + matrix.at(0, 1) * point.y + matrix.at(0, 2) * point.z + matrix.at(0, 3),
        matrix.at(1, 0) * point.x + matrix.at(1, 1) * point.y + matrix.at(1, 2) * point.z + matrix.at(1, 3),
        matrix.at(2, 0) * point.x + matrix.at(2, 1) * point.y + matrix.at(2, 2) * point.z + matrix.at(2, 3),
    };
}

} // namespace novacore::render::detail
