#include "MeshHiZ.hpp"
#include "../../../visibility/CameraCulling.hpp"

#include <algorithm>
#include <bit>
#include <cmath>
#include <limits>

namespace novacore::render::detail {
namespace {

constexpr unsigned width = kMeshHiZWidth, height = kMeshHiZHeight;
constexpr std::array<std::array<unsigned, 4>, 6> faces{{
    {0, 2, 6, 4}, {1, 3, 7, 5}, {0, 1, 5, 4},
    {2, 3, 7, 6}, {0, 1, 3, 2}, {4, 5, 7, 6}}};

struct Vertex { double x, y, farDepth; };
struct Rectangle {
    int left{}, right{}, top{}, bottom{};
    float depth{};
    int area() const { return (right - left) * (bottom - top); }
};

// For one convex face, fit a rectangle about its projected centroid. Every
// edge limits its scale via the rectangle's support along the edge normal.
// Only whole tiles in the eroded rectangle contribute, even at odd resolutions.
Rectangle interior(const std::array<Vertex, 8>& vertices, const std::array<unsigned, 4>& face,
                   double errorX, double errorY) {
    const auto& first = vertices[face[0]];
    double x = 0, y = 0, farDepth = 0;
    double minX = first.x, maxX = first.x, minY = first.y, maxY = first.y;
    for (const auto i : face) {
        const auto& p = vertices[i];
        x += 0.25 * p.x;
        y += 0.25 * p.y;
        minX = std::min(minX, p.x);
        maxX = std::max(maxX, p.x);
        minY = std::min(minY, p.y);
        maxY = std::max(maxY, p.y);
        farDepth = std::max(farDepth, p.farDepth);
    }
    if (maxX - minX < 1 || maxY - minY < 1 || minX >= width || minY >= height || maxX <= 0 || maxY <= 0)
        return {};
    const double rx = (maxX - minX) * 0.5, ry = (maxY - minY) * 0.5;
    double scale = 1, winding = 0;
    for (unsigned edge = 0; edge < 4; ++edge) {
        const auto& a = vertices[face[edge]];
        const auto& b = vertices[face[(edge + 1) % 4]];
        const auto& c = vertices[face[(edge + 2) % 4]];
        const auto ux = b.x - a.x, uy = b.y - a.y, vx = c.x - b.x, vy = c.y - b.y;
        const double turn = ux * vy - uy * vx;
        // All four turns must keep their orientation under vertex projection
        // and subpixel snapping errors. Either triangulation then fills the quad.
        const double turnError = 2 * errorX * (std::abs(uy) + std::abs(vy)) +
            2 * errorY * (std::abs(ux) + std::abs(vx)) + 8 * errorX * errorY;
        if (std::abs(turn) <= turnError || (edge && turn * winding <= 0)) return {};
        winding = turn;
        const double clearance = std::abs(ux * (y - a.y) - uy * (x - a.x));
        const double normalX = std::abs(uy), normalY = std::abs(ux);
        scale = std::min(scale, (clearance - normalX * errorX - normalY * errorY) /
                               (rx * normalX + ry * normalY));
    }
    if (scale <= 0) return {};
    Rectangle result{std::max(0, int(std::ceil(x - rx * scale))), std::min(int(width), int(std::floor(x + rx * scale))),
                     std::max(0, int(std::ceil(y - ry * scale))), std::min(int(height), int(std::floor(y + ry * scale))),
                     float(farDepth)};
    if (result.left >= result.right || result.top >= result.bottom) return {};
    return result;
}

void addBox(MeshHiZPacket& packet, const Mat4& clip, math::Vec3 center, math::Vec3 extent) {
    // Bound useful work independently of the size of the scene. Later boxes
    // can simply remain absent: an uncovered tile always stores the far depth.
    if (!packet.header[1] || !packet.header[2] || packet.header[3] >= kMeshHiZMaxBoxes) return;
    // Enumerate the same eight shader vertices with three precomputed edge
    // increments per clip row. Bound shader roundoff once over the whole box.
    const std::array<double,3> lo{center.x-extent.x, center.y-extent.y, center.z-extent.z};
    const std::array<double,3> hi{center.x+extent.x, center.y+extent.y, center.z+extent.z};
    std::array<std::array<double,8>,4> values;
    std::array<double,4> error;
    for (unsigned row = 0; row < 4; ++row) {
        double base = clip.at(row,3), magnitude = 1 + std::abs(base);
        std::array<double,3> edge;
        for (unsigned j = 0; j < 3; ++j) {
            double coefficient = clip.at(row,j);
            base += coefficient * lo[j];
            edge[j] = coefficient * (hi[j] - lo[j]);
            magnitude += std::abs(coefficient) * std::max(std::abs(lo[j]), std::abs(hi[j]));
        }
        if (!(magnitude <= std::numeric_limits<float>::max())) return;
        error[row] = magnitude * (8.0 * std::numeric_limits<float>::epsilon());
        auto& v = values[row];
        v[0] = base; v[1] = base + edge[0];
        v[2] = base + edge[1]; v[3] = v[1] + edge[1];
        for (unsigned j = 0; j < 4; ++j) v[4+j] = v[j] + edge[2];
    }
    std::array<Vertex, 8> vertices;
    double maxErrorX = 0, maxErrorY = 0;
    for (unsigned i = 0; i < vertices.size(); ++i) {
        const auto w = values[3][i], z = values[2][i];
        const auto wMin = w - error[3];
        if (wMin <= 0 || z <= error[2] || z + error[2] >= wMin) return;
        const auto x = values[0][i] / w, y = values[1][i] / w;
        if (std::abs(x) > 8 || std::abs(y) > 8) return;
        maxErrorX = std::max(maxErrorX, 0.5 * width * (error[0] + std::abs(x) * error[3]) / wMin);
        maxErrorY = std::max(maxErrorY, 0.5 * height * (error[1] + std::abs(y) * error[3]) / wMin);
        vertices[i] = {(x + 1) * (0.5 * width), (y + 1) * (0.5 * height),
                       (z + error[2]) / wMin + 0.000002};
    }
    // One full pixel covers both clipping/rasterizer subpixel rounding and
    // float viewport conversion. Dark or transparent holes are never inferred.
    maxErrorX += double(width) / packet.header[1];
    maxErrorY += double(height) / packet.header[2];
    Rectangle best;
    for (const auto& face : faces) {
        const auto r = interior(vertices, face, maxErrorX, maxErrorY);
        if (r.area() > best.area() || (r.area() == best.area() && r.depth < best.depth)) best = r;
    }
    if (!best.area() || best.depth >= 1) return;
    ++packet.header[3];
    for (int y = best.top; y < best.bottom; ++y) {
        auto* row = packet.depth.data() + y * width;
        for (int x = best.left; x < best.right; ++x) row[x] = std::min(row[x], best.depth);
    }
}

} // namespace

bool isSolidUnitBox(std::span<const math::Vec3> positions, std::span<const std::uint32_t> indices) {
    if (indices.size() != 36) return false;
    // Two triangles cover a face exactly when they omit opposite corners.
    // Vertex duplication for UVs/normals is common and immaterial here.
    std::array<unsigned, 6> omitted{};
    for (unsigned tri = 0; tri < 12; ++tri) {
        unsigned mask = 0;
        for (unsigned j = 0; j < 3; ++j) {
            const auto idx = indices[3 * tri + j];
            if (idx >= positions.size()) return false;
            const auto p = positions[idx];
            if (std::abs(p.x) != 0.5F || std::abs(p.y) != 0.5F || std::abs(p.z) != 0.5F) return false;
            mask |= 1U << ((p.x > 0) | (unsigned(p.y > 0) << 1) | (unsigned(p.z > 0) << 2));
        }
        if (std::popcount(mask) != 3) return false;
        bool onFace = false;
        for (unsigned f = 0; f < faces.size(); ++f) {
            const auto& corners = faces[f];
            const unsigned full = (1U << corners[0]) | (1U << corners[1]) | (1U << corners[2]) | (1U << corners[3]);
            if ((full & mask) != mask) continue;
            const unsigned missing = full ^ mask;
            if (omitted[f] & missing) return false;
            omitted[f] |= missing;
            onFace = true;
            break;
        }
        if (!onFace) return false;
    }
    for (unsigned i = 0; i < faces.size(); ++i) {
        const auto& c = faces[i];
        if (omitted[i] != ((1U << c[0]) | (1U << c[2])) &&
            omitted[i] != ((1U << c[1]) | (1U << c[3]))) return false;
    }
    return true;
}

void beginMeshHiZ(MeshHiZPacket& packet, std::uint32_t viewportWidth, std::uint32_t viewportHeight) {
    packet.header = {0, viewportWidth, viewportHeight, 0};
    std::fill_n(packet.depth.begin(), width * height, 1.0F);
}

void addMeshHiZUnitBox(MeshHiZPacket& packet, const Mat4& clip) {
    addBox(packet, clip, {}, {0.5F, 0.5F, 0.5F});
}

void addMeshHiZWorldBoxes(MeshHiZPacket& packet, const Mat4& viewProjection, std::span<const RenderBox3D> boxes) {
    for (const auto& box : boxes) {
        if (!std::isfinite(box.color[3]) || box.color[3] < 1 || !finiteVec3(box.halfExtents)) continue;
        addBox(packet, viewProjection, box.center, worldBoxCameraBounds(box.center, box.halfExtents).extent);
    }
}

void finishMeshHiZ(MeshHiZPacket& packet) {
    if (!packet.header[3]) return;
    // Keep every level until the slot retires. A partial query can descend
    // one level without rebuilding any coverage or changing the upload.
    // The maximum includes holes (1.0), even for a single missing child.
    unsigned offset = 0;
    for (unsigned w = width, h = height; w > 1; w /= 2, h = std::max(1U, h / 2)) {
        auto* src = packet.depth.data() + offset;
        offset += w * h;
        auto* dst = packet.depth.data() + offset;
        for (unsigned y = 0; y < std::max(1U, h / 2); ++y) {
            const auto* a = src + 2 * y * w;
            const auto* b = a + (h > 1 ? w : 0U);
            for (unsigned x = 0; x < w / 2; ++x)
                dst[y * (w / 2) + x] = std::max({a[2*x], a[2*x+1], b[2*x], b[2*x+1]});
        }
    }
    packet.header[0] = 1;
}

} // namespace novacore::render::detail
