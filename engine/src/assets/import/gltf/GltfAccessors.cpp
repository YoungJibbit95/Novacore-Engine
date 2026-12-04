#include "GltfAccessors.hpp"

#include "GltfReadUtils.hpp"

#include <cmath>

namespace novacore::assets::detail::gltf {

namespace {

constexpr int kGltfComponentByte = 5120;
constexpr int kGltfComponentUnsignedByte = 5121;
constexpr int kGltfComponentShort = 5122;
constexpr int kGltfComponentUnsignedShort = 5123;
constexpr int kGltfComponentUnsignedInt = 5125;
constexpr int kGltfComponentFloat = 5126;

[[nodiscard]] std::size_t componentByteSize(int componentType) {
    switch (componentType) {
    case kGltfComponentByte:
    case kGltfComponentUnsignedByte:
        return 1;
    case kGltfComponentShort:
    case kGltfComponentUnsignedShort:
        return 2;
    case kGltfComponentUnsignedInt:
    case kGltfComponentFloat:
        return 4;
    default:
        return 0;
    }
}

[[nodiscard]] std::size_t componentCountForType(std::string_view type) {
    if (type == "SCALAR") {
        return 1;
    }
    if (type == "VEC2") {
        return 2;
    }
    if (type == "VEC3") {
        return 3;
    }
    if (type == "VEC4") {
        return 4;
    }
    if (type == "MAT4") {
        return 16;
    }
    return 0;
}

[[nodiscard]] std::optional<std::size_t> accessorElementOffset(
    const AccessorDesc& accessor,
    const BufferViewDesc& view,
    std::size_t elementIndex,
    std::size_t componentCount,
    std::size_t componentSize,
    std::size_t binarySize,
    std::vector<std::string>& errors,
    std::string_view label) {
    const std::size_t packedStride = componentCount * componentSize;
    const std::size_t stride = view.byteStride == 0 ? packedStride : view.byteStride;
    if (stride < packedStride) {
        errors.push_back(std::string(label) + " has byteStride smaller than packed accessor size");
        return std::nullopt;
    }

    const std::size_t offset = view.byteOffset + accessor.byteOffset + (elementIndex * stride);
    if (offset + packedStride > binarySize) {
        errors.push_back(std::string(label) + " reads past binary buffer");
        return std::nullopt;
    }
    if ((offset - view.byteOffset) + packedStride > view.byteLength) {
        errors.push_back(std::string(label) + " reads past bufferView byteLength");
        return std::nullopt;
    }

    return offset;
}

} // namespace

[[nodiscard]] std::optional<BufferViewDesc> readBufferView(
    const core::ConfigDocument& document,
    std::size_t index,
    std::vector<std::string>& errors) {
    const std::string prefix = "bufferViews." + std::to_string(index);
    const auto buffer = sizeValue(document, prefix + ".buffer");
    const auto byteLength = sizeValue(document, prefix + ".byteLength");

    if (!buffer.has_value() || !byteLength.has_value()) {
        errors.push_back("bufferView " + std::to_string(index) + " is missing buffer or byteLength");
        return std::nullopt;
    }

    BufferViewDesc desc{};
    desc.bufferIndex = *buffer;
    desc.byteLength = *byteLength;
    desc.byteOffset = sizeValue(document, prefix + ".byteOffset").value_or(0);
    desc.byteStride = sizeValue(document, prefix + ".byteStride").value_or(0);
    return desc;
}

[[nodiscard]] std::optional<AccessorDesc> readAccessor(
    const core::ConfigDocument& document,
    std::size_t index,
    std::vector<std::string>& errors) {
    const std::string prefix = "accessors." + std::to_string(index);
    const auto bufferView = sizeValue(document, prefix + ".bufferView");
    const auto componentType = document.intValue(prefix + ".componentType");
    const auto count = sizeValue(document, prefix + ".count");
    const auto type = document.stringValue(prefix + ".type");

    if (!bufferView.has_value() || !componentType.has_value() || !count.has_value() || !type.has_value()) {
        errors.push_back("accessor " + std::to_string(index) + " is missing bufferView, componentType, count, or type");
        return std::nullopt;
    }

    AccessorDesc desc{};
    desc.bufferViewIndex = *bufferView;
    desc.byteOffset = sizeValue(document, prefix + ".byteOffset").value_or(0);
    desc.componentType = *componentType;
    desc.count = *count;
    desc.type = *type;
    desc.normalized = document.boolOr(prefix + ".normalized", false);
    return desc;
}

bool readFloatVectors(
    const core::ConfigDocument& document,
    const GltfBuffers& buffers,
    std::size_t accessorIndex,
    std::string_view requiredType,
    std::vector<math::Vec3>& outValues,
    std::vector<std::string>& errors,
    std::string_view label) {
    const auto accessor = readAccessor(document, accessorIndex, errors);
    if (!accessor.has_value()) {
        return false;
    }
    if (accessor->componentType != kGltfComponentFloat || accessor->type != requiredType) {
        errors.push_back(std::string(label) + " must be FLOAT " + std::string(requiredType));
        return false;
    }

    const auto view = readBufferView(document, accessor->bufferViewIndex, errors);
    if (!view.has_value()) {
        return false;
    }
    if (view->bufferIndex >= buffers.size()) {
        errors.push_back(std::string(label) + " references missing buffer " + std::to_string(view->bufferIndex));
        return false;
    }
    const std::string_view binary = buffers[view->bufferIndex].bytes();

    const std::size_t componentCount = componentCountForType(accessor->type);
    const std::size_t componentSize = componentByteSize(accessor->componentType);
    outValues.clear();
    outValues.reserve(accessor->count);

    for (std::size_t index = 0; index < accessor->count; ++index) {
        const auto offset = accessorElementOffset(
            *accessor,
            *view,
            index,
            componentCount,
            componentSize,
            binary.size(),
            errors,
            label);
        if (!offset.has_value()) {
            return false;
        }

        outValues.push_back(math::Vec3{
            readF32(binary, *offset),
            readF32(binary, *offset + 4),
            componentCount >= 3 ? readF32(binary, *offset + 8) : 0.0F,
        });
    }

    return true;
}

bool readTexcoords(const core::ConfigDocument& document, const GltfBuffers& buffers, std::size_t accessorIndex,
                   std::vector<math::Vec2>& outValues, std::vector<std::string>& errors,
                   std::string_view label) {
    const auto accessor = readAccessor(document, accessorIndex, errors);
    if (!accessor.has_value()) {
        return false;
    }
    const bool floating = accessor->componentType == kGltfComponentFloat && !accessor->normalized;
    const bool normalizedInteger = accessor->normalized && (accessor->componentType == kGltfComponentUnsignedByte ||
                                                            accessor->componentType == kGltfComponentUnsignedShort);
    if ((!floating && !normalizedInteger) || accessor->type != "VEC2") {
        errors.push_back(std::string(label) +
                         " accessor must be FLOAT or normalized UNSIGNED_BYTE/UNSIGNED_SHORT VEC2");
        return false;
    }

    const auto view = readBufferView(document, accessor->bufferViewIndex, errors);
    if (!view.has_value()) {
        return false;
    }
    if (view->bufferIndex >= buffers.size()) {
        errors.push_back(std::string(label) + " accessor references missing buffer " +
                         std::to_string(view->bufferIndex));
        return false;
    }
    const std::string_view binary = buffers[view->bufferIndex].bytes();

    const std::size_t componentCount = componentCountForType(accessor->type);
    const std::size_t componentSize = componentByteSize(accessor->componentType);
    outValues.clear();
    outValues.reserve(accessor->count);

    for (std::size_t index = 0; index < accessor->count; ++index) {
        const auto offset =
            accessorElementOffset(*accessor, *view, index, componentCount, componentSize, binary.size(), errors, label);
        if (!offset.has_value()) {
            return false;
        }

        const auto readComponent = [&](std::size_t component) {
            const auto at = *offset + component * componentSize;
            if (floating) {
                return readF32(binary, at);
            }
            return accessor->componentType == kGltfComponentUnsignedByte
                       ? static_cast<float>(static_cast<std::uint8_t>(binary[at])) / 255.0F
                       : static_cast<float>(readU16(binary, at)) / 65535.0F;
        };
        const math::Vec2 uv{readComponent(0), readComponent(1)};
        if (!std::isfinite(uv.x) || !std::isfinite(uv.y)) {
            errors.push_back(std::string(label) + " contains a non-finite coordinate");
            return false;
        }
        outValues.push_back(uv);
    }

    return true;
}

bool readIndices(
    const core::ConfigDocument& document,
    const GltfBuffers& buffers,
    std::size_t accessorIndex,
    std::vector<std::uint32_t>& outIndices,
    std::vector<std::string>& errors) {
    const auto accessor = readAccessor(document, accessorIndex, errors);
    if (!accessor.has_value()) {
        return false;
    }
    if (accessor->type != "SCALAR") {
        errors.push_back("index accessor must be SCALAR");
        return false;
    }

    const auto componentSize = componentByteSize(accessor->componentType);
    if (componentSize == 0 ||
        (accessor->componentType != kGltfComponentUnsignedByte &&
         accessor->componentType != kGltfComponentUnsignedShort &&
         accessor->componentType != kGltfComponentUnsignedInt)) {
        errors.push_back("index accessor must use unsigned byte, unsigned short, or unsigned int components");
        return false;
    }

    const auto view = readBufferView(document, accessor->bufferViewIndex, errors);
    if (!view.has_value()) {
        return false;
    }
    if (view->bufferIndex >= buffers.size()) {
        errors.push_back("index accessor references missing buffer " + std::to_string(view->bufferIndex));
        return false;
    }
    const std::string_view binary = buffers[view->bufferIndex].bytes();

    outIndices.clear();
    outIndices.reserve(accessor->count);
    for (std::size_t index = 0; index < accessor->count; ++index) {
        const auto offset = accessorElementOffset(
            *accessor,
            *view,
            index,
            1,
            componentSize,
            binary.size(),
            errors,
            "index accessor");
        if (!offset.has_value()) {
            return false;
        }

        if (accessor->componentType == kGltfComponentUnsignedByte) {
            outIndices.push_back(static_cast<unsigned char>(binary[*offset]));
        } else if (accessor->componentType == kGltfComponentUnsignedShort) {
            outIndices.push_back(readU16(binary, *offset));
        } else {
            outIndices.push_back(readU32(binary, *offset));
        }
    }

    return true;
}

bool readFloatComponents(
    const core::ConfigDocument& document,
    const GltfBuffers& buffers,
    std::size_t accessorIndex,
    std::string_view requiredType,
    std::vector<std::array<float, 4>>& outValues,
    std::vector<std::string>& errors,
    std::string_view label) {
    const auto accessor = readAccessor(document, accessorIndex, errors);
    if (!accessor.has_value()) {
        return false;
    }
    if (accessor->componentType != kGltfComponentFloat || accessor->type != requiredType) {
        errors.push_back(std::string(label) + " must be FLOAT " + std::string(requiredType));
        return false;
    }
    const auto view = readBufferView(document, accessor->bufferViewIndex, errors);
    if (!view.has_value()) {
        return false;
    }
    if (view->bufferIndex >= buffers.size()) {
        errors.push_back(std::string(label) + " references missing buffer " + std::to_string(view->bufferIndex));
        return false;
    }

    const std::size_t componentCount = componentCountForType(requiredType);
    const std::string_view binary = buffers[view->bufferIndex].bytes();
    outValues.clear();
    outValues.reserve(accessor->count);
    for (std::size_t elementIndex = 0; elementIndex < accessor->count; ++elementIndex) {
        const auto offset = accessorElementOffset(
            *accessor,
            *view,
            elementIndex,
            componentCount,
            sizeof(float),
            binary.size(),
            errors,
            label);
        if (!offset.has_value()) {
            return false;
        }
        std::array<float, 4> value{};
        for (std::size_t component = 0; component < componentCount; ++component) {
            value[component] = readF32(binary, *offset + (component * sizeof(float)));
            if (!std::isfinite(value[component])) {
                errors.push_back(std::string(label) + " contains a non-finite value");
                return false;
            }
        }
        outValues.push_back(value);
    }
    return true;
}

bool readMatrices(
    const core::ConfigDocument& document,
    const GltfBuffers& buffers,
    std::size_t accessorIndex,
    std::vector<GltfMatrix4>& outMatrices,
    std::vector<std::string>& errors,
    std::string_view label) {
    const auto accessor = readAccessor(document, accessorIndex, errors);
    if (!accessor.has_value()) {
        return false;
    }
    if (accessor->componentType != kGltfComponentFloat || accessor->type != "MAT4") {
        errors.push_back(std::string(label) + " must be FLOAT MAT4");
        return false;
    }
    const auto view = readBufferView(document, accessor->bufferViewIndex, errors);
    if (!view.has_value()) {
        return false;
    }
    if (view->bufferIndex >= buffers.size()) {
        errors.push_back(std::string(label) + " references missing buffer " + std::to_string(view->bufferIndex));
        return false;
    }

    const std::string_view binary = buffers[view->bufferIndex].bytes();
    outMatrices.clear();
    outMatrices.reserve(accessor->count);
    for (std::size_t elementIndex = 0; elementIndex < accessor->count; ++elementIndex) {
        const auto offset = accessorElementOffset(
            *accessor,
            *view,
            elementIndex,
            16,
            sizeof(float),
            binary.size(),
            errors,
            label);
        if (!offset.has_value()) {
            return false;
        }
        GltfMatrix4 matrix{};
        for (std::size_t component = 0; component < 16; ++component) {
            matrix.values[component] = readF32(binary, *offset + (component * sizeof(float)));
            if (!std::isfinite(matrix.values[component])) {
                errors.push_back(std::string(label) + " contains a non-finite value");
                return false;
            }
        }
        outMatrices.push_back(matrix);
    }
    return true;
}

bool readJoints(
    const core::ConfigDocument& document,
    const GltfBuffers& buffers,
    std::size_t accessorIndex,
    std::vector<std::array<std::uint16_t, 4>>& outJoints,
    std::vector<std::string>& errors) {
    const auto accessor = readAccessor(document, accessorIndex, errors);
    if (!accessor.has_value()) {
        return false;
    }
    if (accessor->type != "VEC4" ||
        (accessor->componentType != kGltfComponentUnsignedByte &&
         accessor->componentType != kGltfComponentUnsignedShort)) {
        errors.push_back("JOINTS_0 accessor must be UNSIGNED_BYTE or UNSIGNED_SHORT VEC4");
        return false;
    }
    if (accessor->normalized) {
        errors.push_back("JOINTS_0 accessor must not be normalized");
        return false;
    }
    const auto view = readBufferView(document, accessor->bufferViewIndex, errors);
    if (!view.has_value()) {
        return false;
    }
    if (view->bufferIndex >= buffers.size()) {
        errors.push_back("JOINTS_0 accessor references missing buffer " + std::to_string(view->bufferIndex));
        return false;
    }

    const std::string_view binary = buffers[view->bufferIndex].bytes();
    const auto componentSize = componentByteSize(accessor->componentType);
    outJoints.clear();
    outJoints.reserve(accessor->count);
    for (std::size_t elementIndex = 0; elementIndex < accessor->count; ++elementIndex) {
        const auto offset = accessorElementOffset(
            *accessor,
            *view,
            elementIndex,
            4,
            componentSize,
            binary.size(),
            errors,
            "JOINTS_0 accessor");
        if (!offset.has_value()) {
            return false;
        }
        std::array<std::uint16_t, 4> value{};
        for (std::size_t component = 0; component < 4; ++component) {
            value[component] = accessor->componentType == kGltfComponentUnsignedByte
                ? static_cast<unsigned char>(binary[*offset + component])
                : readU16(binary, *offset + (component * sizeof(std::uint16_t)));
        }
        outJoints.push_back(value);
    }
    return true;
}

bool readWeights(
    const core::ConfigDocument& document,
    const GltfBuffers& buffers,
    std::size_t accessorIndex,
    std::vector<std::array<float, 4>>& outWeights,
    std::vector<std::string>& errors) {
    const auto accessor = readAccessor(document, accessorIndex, errors);
    if (!accessor.has_value()) {
        return false;
    }
    if (accessor->type != "VEC4" ||
        (accessor->componentType != kGltfComponentFloat &&
         accessor->componentType != kGltfComponentUnsignedByte &&
         accessor->componentType != kGltfComponentUnsignedShort)) {
        errors.push_back("WEIGHTS_0 accessor must be FLOAT, normalized UNSIGNED_BYTE, or normalized UNSIGNED_SHORT VEC4");
        return false;
    }
    if (accessor->componentType != kGltfComponentFloat && !accessor->normalized) {
        errors.push_back("integer WEIGHTS_0 accessor must be normalized");
        return false;
    }
    const auto view = readBufferView(document, accessor->bufferViewIndex, errors);
    if (!view.has_value()) {
        return false;
    }
    if (view->bufferIndex >= buffers.size()) {
        errors.push_back("WEIGHTS_0 accessor references missing buffer " + std::to_string(view->bufferIndex));
        return false;
    }

    const std::string_view binary = buffers[view->bufferIndex].bytes();
    const auto componentSize = componentByteSize(accessor->componentType);
    const float divisor = accessor->componentType == kGltfComponentUnsignedByte ? 255.0F : 65535.0F;
    outWeights.clear();
    outWeights.reserve(accessor->count);
    for (std::size_t elementIndex = 0; elementIndex < accessor->count; ++elementIndex) {
        const auto offset = accessorElementOffset(
            *accessor,
            *view,
            elementIndex,
            4,
            componentSize,
            binary.size(),
            errors,
            "WEIGHTS_0 accessor");
        if (!offset.has_value()) {
            return false;
        }

        std::array<float, 4> value{};
        float total = 0.0F;
        for (std::size_t component = 0; component < 4; ++component) {
            if (accessor->componentType == kGltfComponentFloat) {
                value[component] = readF32(binary, *offset + (component * sizeof(float)));
            } else if (accessor->componentType == kGltfComponentUnsignedByte) {
                value[component] = static_cast<unsigned char>(binary[*offset + component]) / divisor;
            } else {
                value[component] = readU16(binary, *offset + (component * sizeof(std::uint16_t))) / divisor;
            }
            if (!std::isfinite(value[component]) || value[component] < 0.0F) {
                errors.push_back("WEIGHTS_0 accessor contains an invalid weight");
                return false;
            }
            total += value[component];
        }
        if (total <= 0.000001F) {
            errors.push_back("WEIGHTS_0 accessor contains a vertex with zero total weight");
            return false;
        }
        for (auto& component : value) {
            component /= total;
        }
        outWeights.push_back(value);
    }
    return true;
}

} // namespace novacore::assets::detail::gltf
