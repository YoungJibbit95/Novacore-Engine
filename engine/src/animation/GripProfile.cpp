#include "novacore/animation/GripProfile.hpp"
#include "novacore/core/ConfigDocument.hpp"

#include <algorithm>
#include <array>
#include <charconv>
#include <chrono>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <limits>
#include <locale>

namespace novacore::animation {
namespace {
bool valid(const GripProfile& p) {
    for (const auto* name : {&p.characterAsset, &p.weaponAsset, &p.handJoint, &p.weaponSocket, &p.clip}) {
        if (name->size() > 1024 ||
            std::any_of(name->begin(), name->end(), [](unsigned char c) { return c < 32; }))
            return false;
    }
    return !p.characterAsset.empty() && !p.weaponAsset.empty() && !p.handJoint.empty() &&
           !p.weaponSocket.empty() && isFinite(p.translation) && isFinite(p.rotationDegrees);
}

bool readVector(const core::ConfigDocument& doc, const std::string& key, math::Vec3& v) {
    std::array<float, 3> components{};
    for (std::size_t i = 0; i < components.size(); ++i) {
        const auto text = doc.stringValue(key + "." + std::to_string(i));
        if (!text)
            return false;
        const auto end = text->data() + text->size();
        const auto result = std::from_chars(text->data(), end, components[i]);
        if (result.ec != std::errc{} || result.ptr != end)
            return false;
    }
    v = {components[0], components[1], components[2]};
    return isFinite(v) && !doc.contains(key + ".3");
}

float dot(math::Vec3 a, math::Vec3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
math::Vec3 cross(math::Vec3 a, math::Vec3 b) {
    return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
}

std::optional<Mat4> rigid(const Mat4& source) {
    if (!std::all_of(source.values.begin(), source.values.end(), [](float v) { return std::isfinite(v); }))
        return std::nullopt;
    const auto column = [&](int i) { return math::Vec3{source.at(0, i), source.at(1, i), source.at(2, i)}; };
    auto x = column(0), y = column(1);
    const float lx = math::length(x);
    if (!(lx > 1e-8F))
        return std::nullopt;
    x = x * (1.0F / lx);
    y = y - x * dot(x, y);
    const float ly = math::length(y);
    if (!(ly > 1e-8F))
        return std::nullopt;
    y = y * (1.0F / ly);
    const auto z = cross(x, y);
    if (!(dot(z, column(2)) > 1e-8F))
        return std::nullopt;
    Mat4 result;
    std::size_t i = 0;
    for (const auto axis : {x, y, z, matrixTranslation(source)}) {
        result.at(0, i) = axis.x;
        result.at(1, i) = axis.y;
        result.at(2, i) = axis.z;
        ++i;
    }
    return result;
}
} // namespace

std::optional<std::string> loadGripProfile(const std::filesystem::path& path, GripProfile& out) {
    std::array<char, 16385> bytes;
    std::ifstream file(path, std::ios::binary);
    if (!file)
        return "Cannot open grip profile";
    file.read(bytes.data(), static_cast<std::streamsize>(bytes.size()));
    if (!file.eof() || file.bad())
        return "Unreadable or oversized grip profile";
    core::ConfigDocument doc;
    if (!core::parseJsonConfig({bytes.data(), static_cast<std::size_t>(file.gcount())}, doc).ok() ||
        doc.intOr("version", 0) != 1)
        return "Invalid grip profile or unsupported version";
    GripProfile p{doc.stringOr("characterAsset", {}), doc.stringOr("weaponAsset", {}),
                  doc.stringOr("handJoint", {}), doc.stringOr("weaponSocket", {}), doc.stringOr("clip", {})};
    if (!readVector(doc, "translation", p.translation) ||
        !readVector(doc, "rotationDegrees", p.rotationDegrees) || !valid(p))
        return "Invalid grip profile fields";
    out = std::move(p);
    return {};
}

std::optional<std::string> saveGripProfile(const std::filesystem::path& path, const GripProfile& p) {
    if (!valid(p))
        return "Invalid grip profile fields";
    std::error_code ec;
    const auto stamp = std::chrono::steady_clock::now().time_since_epoch().count();
    const auto staging = path.parent_path() / (".grip-save-" + std::to_string(stamp));
    if (!std::filesystem::create_directory(staging, ec))
        return "Cannot create grip staging directory";
    const auto temp = staging / "grip.json";
    std::ofstream file(temp, std::ios::binary);
    file.imbue(std::locale::classic());
    file << std::setprecision(std::numeric_limits<float>::max_digits10);
    const auto vector = [&](math::Vec3 v) { file << '[' << v.x << ", " << v.y << ", " << v.z << ']'; };
    file << "{\n  \"version\": 1,\n  \"characterAsset\": " << std::quoted(p.characterAsset)
         << ",\n  \"weaponAsset\": " << std::quoted(p.weaponAsset)
         << ",\n  \"handJoint\": " << std::quoted(p.handJoint)
         << ",\n  \"weaponSocket\": " << std::quoted(p.weaponSocket)
         << ",\n  \"clip\": " << std::quoted(p.clip) << ",\n  \"translation\": ";
    vector(p.translation);
    file << ",\n  \"rotationDegrees\": ";
    vector(p.rotationDegrees);
    file << "\n}\n";
    file.close();
    if (file)
        std::filesystem::rename(temp, path, ec);
    const bool saved = file && !ec;
    std::filesystem::remove(temp, ec);
    std::filesystem::remove(staging, ec);
    if (!saved)
        return "Could not replace grip profile";
    return {};
}

Mat4 gripCorrection(const GripProfile& p) {
    constexpr float halfRadians = 0.008726646259971648F;
    const auto r = p.rotationDegrees * halfRadians;
    const math::Quat x{std::sin(r.x), 0, 0, std::cos(r.x)}, y{0, std::sin(r.y), 0, std::cos(r.y)},
        z{0, 0, std::sin(r.z), std::cos(r.z)};
    return matrixFromTransform({p.translation, multiply(multiply(y, x), z)});
}

std::optional<Mat4> gripAttachmentPose(const Mat4& handAnchor, const Mat4& weaponMarker,
                                       const GripProfile& p) {
    const auto hand = rigid(handAnchor), marker = rigid(weaponMarker);
    if (!hand || !marker || !isFinite(p.translation) || !isFinite(p.rotationDegrees))
        return {};
    Mat4 inverse;
    for (std::size_t i = 0; i < 3; ++i)
        for (std::size_t j = 0; j < 3; ++j)
            inverse.at(i, j) = marker->at(j, i);
    const auto t = transformDirection(inverse, matrixTranslation(*marker)) * -1.0F;
    inverse.at(0, 3) = t.x;
    inverse.at(1, 3) = t.y;
    inverse.at(2, 3) = t.z;
    return multiply(multiply(*hand, gripCorrection(p)), inverse);
}
} // namespace novacore::animation
