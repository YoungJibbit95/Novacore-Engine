#pragma once

#include "GltfSource.hpp"

#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

namespace novacore::assets::detail::gltf {

struct BufferViewDesc final {
    std::size_t bufferIndex = 0;
    std::size_t byteOffset = 0;
    std::size_t byteLength = 0;
    std::size_t byteStride = 0;
};

struct AccessorDesc final {
    std::size_t bufferViewIndex = 0;
    std::size_t byteOffset = 0;
    int componentType = 0;
    std::size_t count = 0;
    std::string type;
    bool normalized = false;
};

[[nodiscard]] std::optional<BufferViewDesc> readBufferView(
    const core::ConfigDocument& document,
    std::size_t index,
    std::vector<std::string>& errors);

[[nodiscard]] std::optional<AccessorDesc> readAccessor(
    const core::ConfigDocument& document,
    std::size_t index,
    std::vector<std::string>& errors);

bool readFloatVectors(
    const core::ConfigDocument& document,
    const GltfBuffers& buffers,
    std::size_t accessorIndex,
    std::string_view requiredType,
    std::vector<math::Vec3>& outValues,
    std::vector<std::string>& errors,
    std::string_view label);

bool readTexcoords(const core::ConfigDocument& document, const GltfBuffers& buffers, std::size_t accessorIndex,
                   std::vector<math::Vec2>& outValues, std::vector<std::string>& errors,
                   std::string_view label = "TEXCOORD_0");

bool readIndices(
    const core::ConfigDocument& document,
    const GltfBuffers& buffers,
    std::size_t accessorIndex,
    std::vector<std::uint32_t>& outIndices,
    std::vector<std::string>& errors);

bool readFloatComponents(
    const core::ConfigDocument& document,
    const GltfBuffers& buffers,
    std::size_t accessorIndex,
    std::string_view requiredType,
    std::vector<std::array<float, 4>>& outValues,
    std::vector<std::string>& errors,
    std::string_view label);

bool readMatrices(
    const core::ConfigDocument& document,
    const GltfBuffers& buffers,
    std::size_t accessorIndex,
    std::vector<GltfMatrix4>& outMatrices,
    std::vector<std::string>& errors,
    std::string_view label);

bool readJoints(
    const core::ConfigDocument& document,
    const GltfBuffers& buffers,
    std::size_t accessorIndex,
    std::vector<std::array<std::uint16_t, 4>>& outJoints,
    std::vector<std::string>& errors);

bool readWeights(
    const core::ConfigDocument& document,
    const GltfBuffers& buffers,
    std::size_t accessorIndex,
    std::vector<std::array<float, 4>>& outWeights,
    std::vector<std::string>& errors);

} // namespace novacore::assets::detail::gltf
