#include "GltfSource.hpp"
#include "GltfReadUtils.hpp"
#include "novacore/io/FileSystem.hpp"

#include <array>
#include <utility>

namespace novacore::assets::detail::gltf {
namespace {
constexpr std::uint32_t kGlbMagic = 0x46546C67U;
constexpr std::uint32_t kGlbJsonChunk = 0x4E4F534AU;
constexpr std::uint32_t kGlbBinaryChunk = 0x004E4942U;

[[nodiscard]] std::string lowercaseExtension(const std::filesystem::path& path) {
    auto extension = path.extension().string();
    std::ranges::transform(extension, extension.begin(), [](unsigned char value) {
        return static_cast<char>(std::tolower(value));
    });
    return extension;
}

} // namespace

[[nodiscard]] GltfSceneInfoLoadResult parseDocument(
    std::string_view json,
    core::ConfigDocument& outDocument) {
    const auto parseResult = core::parseJsonConfig(json, outDocument);
    if (parseResult.ok()) {
        return {};
    }

    GltfSceneInfoLoadResult result;
    for (const auto& error : parseResult.errors) {
        result.errors.push_back(error.message + " at offset " + std::to_string(error.offset));
    }
    return result;
}

[[nodiscard]] static GltfSceneInfoLoadResult fillSceneInfoFromDocument(
    const core::ConfigDocument& document,
    GltfSceneInfo& info) {
    const auto version = document.stringOr("asset.version", "");
    if (version.empty()) {
        return GltfSceneInfoLoadResult{{"glTF document is missing asset.version"}};
    }

    info.meshCount = countArrayEntries(document, "meshes");
    info.nodeCount = countArrayEntries(document, "nodes");
    info.materialCount = countArrayEntries(document, "materials");
    info.accessorCount = countArrayEntries(document, "accessors");
    info.bufferViewCount = countArrayEntries(document, "bufferViews");
    info.bufferCount = countArrayEntries(document, "buffers");
    info.imageCount = countArrayEntries(document, "images");
    info.animationCount = countArrayEntries(document, "animations");
    info.skinCount = countArrayEntries(document, "skins");

    if (info.meshCount == 0 && info.nodeCount == 0) {
        return GltfSceneInfoLoadResult{{"glTF document has no meshes or nodes"}};
    }

    return {};
}

[[nodiscard]] GltfSceneInfoLoadResult fillSceneInfoFromPayload(
    const GltfPayload& payload,
    const core::ConfigDocument& document,
    GltfSceneInfo& outInfo) {
    GltfSceneInfo info{};
    info.path = payload.path;
    info.container = payload.container;
    info.glbVersion = payload.glbVersion;
    info.declaredLengthBytes = payload.declaredLengthBytes;
    info.jsonBytes = payload.jsonChunk.size;
    info.binaryBytes = payload.binary().size();

    const auto result = fillSceneInfoFromDocument(document, info);
    if (!result.ok()) {
        return result;
    }

    outInfo = std::move(info);
    return {};
}

[[nodiscard]] static GltfSceneInfoLoadResult parsePayloadFromGlb(
    const std::filesystem::path& path,
    std::string fileBytes,
    GltfPayload& outPayload) {
    const std::string_view bytes = fileBytes;
    if (bytes.size() < 20) {
        return GltfSceneInfoLoadResult{{"GLB file is too small: " + path.string()}};
    }

    const std::uint32_t magic = readU32(bytes, 0);
    const std::uint32_t version = readU32(bytes, 4);
    const std::uint32_t declaredLength = readU32(bytes, 8);
    if (magic != kGlbMagic) {
        return GltfSceneInfoLoadResult{{"GLB file has invalid magic: " + path.string()}};
    }
    if (version != 2) {
        return GltfSceneInfoLoadResult{{"Only GLB version 2 is supported: " + path.string()}};
    }
    if (declaredLength > bytes.size()) {
        return GltfSceneInfoLoadResult{{"GLB declared length exceeds file size: " + path.string()}};
    }

    GltfPayload payload{};
    payload.path = path;
    payload.container = GltfContainerKind::BinaryGlb;
    payload.glbVersion = version;
    payload.declaredLengthBytes = declaredLength;

    std::size_t offset = 12;
    while (offset + 8 <= declaredLength) {
        const std::uint32_t chunkLength = readU32(bytes, offset);
        const std::uint32_t chunkType = readU32(bytes, offset + 4);
        offset += 8;

        if (offset + chunkLength > declaredLength) {
            return GltfSceneInfoLoadResult{{"GLB chunk exceeds declared file length: " + path.string()}};
        }

        if (chunkType == kGlbJsonChunk) {
            payload.jsonChunk = {offset, chunkLength};
        } else if (chunkType == kGlbBinaryChunk && chunkLength > 0) {
            if (payload.binaryChunk.size == 0) {
                payload.binaryChunk = {offset, chunkLength};
            } else {
                // Preserve concatenation for files the importer already accepted with multiple BIN chunks.
                if (payload.joinedBinary.empty()) {
                    payload.joinedBinary.assign(bytes.substr(payload.binaryChunk.offset, payload.binaryChunk.size));
                }
                payload.joinedBinary.append(bytes.substr(offset, chunkLength));
            }
        }

        offset += chunkLength;
    }

    if (payload.jsonChunk.size == 0) {
        return GltfSceneInfoLoadResult{{"GLB file is missing JSON chunk: " + path.string()}};
    }

    payload.fileBytes = std::move(fileBytes);
    outPayload = std::move(payload);
    return {};
}

[[nodiscard]] GltfSceneInfoLoadResult loadPayload(
    const std::filesystem::path& path,
    GltfPayload& outPayload) {
    auto file = io::readTextFile(path);
    if (!file.has_value()) {
        return GltfSceneInfoLoadResult{{"Could not read glTF file: " + path.string()}};
    }

    const auto extension = lowercaseExtension(path);
    if (extension == ".glb") {
        return parsePayloadFromGlb(path, std::move(file->text), outPayload);
    }
    if (extension == ".gltf") {
        GltfPayload payload{};
        payload.path = path;
        payload.container = GltfContainerKind::Text;
        payload.jsonChunk.size = file->text.size();
        payload.fileBytes = std::move(file->text);
        outPayload = std::move(payload);
        return {};
    }

    return GltfSceneInfoLoadResult{{"Unsupported glTF file extension: " + path.string()}};
}

[[nodiscard]] static int hexDigit(char value) {
    if (value >= '0' && value <= '9') {
        return value - '0';
    }
    if (value >= 'a' && value <= 'f') {
        return 10 + value - 'a';
    }
    if (value >= 'A' && value <= 'F') {
        return 10 + value - 'A';
    }
    return -1;
}

[[nodiscard]] bool percentDecode(
    std::string_view encoded,
    std::string& decoded,
    std::string& error) {
    decoded.clear();
    decoded.reserve(encoded.size());
    for (std::size_t index = 0; index < encoded.size(); ++index) {
        if (encoded[index] != '%') {
            decoded.push_back(encoded[index]);
            continue;
        }
        if (index + 2 >= encoded.size()) {
            error = "URI contains an incomplete percent escape";
            return false;
        }
        const int high = hexDigit(encoded[index + 1]);
        const int low = hexDigit(encoded[index + 2]);
        if (high < 0 || low < 0) {
            error = "URI contains an invalid percent escape";
            return false;
        }
        decoded.push_back(static_cast<char>((high << 4) | low));
        index += 2;
    }
    return true;
}

[[nodiscard]] static int base64Digit(char value) {
    if (value >= 'A' && value <= 'Z') {
        return value - 'A';
    }
    if (value >= 'a' && value <= 'z') {
        return 26 + value - 'a';
    }
    if (value >= '0' && value <= '9') {
        return 52 + value - '0';
    }
    if (value == '+') {
        return 62;
    }
    if (value == '/') {
        return 63;
    }
    return -1;
}

[[nodiscard]] static bool decodeBase64(
    std::string_view encoded,
    std::string& decoded,
    std::string& error) {
    decoded.clear();
    std::array<int, 4> quartet{};
    std::size_t quartetSize = 0;
    bool reachedPadding = false;

    for (const char value : encoded) {
        if (std::isspace(static_cast<unsigned char>(value))) {
            continue;
        }
        if (reachedPadding) {
            error = "base64 data has bytes after padding";
            return false;
        }
        quartet[quartetSize++] = value == '=' ? -2 : base64Digit(value);
        if (quartet[quartetSize - 1] == -1) {
            error = "base64 data contains an invalid character";
            return false;
        }
        if (quartetSize != 4) {
            continue;
        }

        if (quartet[0] < 0 || quartet[1] < 0 || (quartet[2] == -2 && quartet[3] != -2)) {
            error = "base64 data has invalid padding";
            return false;
        }
        decoded.push_back(static_cast<char>((quartet[0] << 2) | (quartet[1] >> 4)));
        if (quartet[2] == -2) {
            reachedPadding = true;
        } else {
            decoded.push_back(static_cast<char>(((quartet[1] & 0x0F) << 4) | (quartet[2] >> 2)));
            if (quartet[3] == -2) {
                reachedPadding = true;
            } else {
                decoded.push_back(static_cast<char>(((quartet[2] & 0x03) << 6) | quartet[3]));
            }
        }
        quartetSize = 0;
    }

    if (quartetSize == 1) {
        error = "base64 data has an invalid trailing group";
        return false;
    }
    if (quartetSize >= 2) {
        decoded.push_back(static_cast<char>((quartet[0] << 2) | (quartet[1] >> 4)));
        if (quartetSize == 3) {
            decoded.push_back(static_cast<char>(((quartet[1] & 0x0F) << 4) | (quartet[2] >> 2)));
        }
    }
    return true;
}

[[nodiscard]] bool loadBufferUri(
    const std::filesystem::path& documentPath,
    std::string_view uri,
    std::string& outBytes,
    std::string& error) {
    if (uri.starts_with("data:")) {
        const auto comma = uri.find(',');
        if (comma == std::string_view::npos) {
            error = "data URI is missing its comma separator";
            return false;
        }
        const auto metadata = uri.substr(5, comma - 5);
        const auto data = uri.substr(comma + 1);
        if (metadata.ends_with(";base64")) {
            return decodeBase64(data, outBytes, error);
        }
        return percentDecode(data, outBytes, error);
    }

    if (uri.find("://") != std::string_view::npos) {
        error = "remote buffer URIs are unsupported";
        return false;
    }

    std::string decodedUri;
    if (!percentDecode(uri, decodedUri, error)) {
        return false;
    }
    const auto bufferPath = (documentPath.parent_path() / std::filesystem::path(decodedUri)).lexically_normal();
    auto file = io::readTextFile(bufferPath);
    if (!file.has_value()) {
        error = "could not read external buffer '" + bufferPath.string() + "'";
        return false;
    }
    outBytes = std::move(file->text);
    return true;
}

[[nodiscard]] bool loadBuffers(
    const GltfPayload& payload,
    const core::ConfigDocument& document,
    GltfBuffers& outBuffers,
    std::vector<std::string>& errors) {
    const auto bufferIndices = collectArrayIndices(document, "buffers");
    if (bufferIndices.empty()) {
        outBuffers.clear();
        return true;
    }

    outBuffers.clear();
    outBuffers.resize(*std::ranges::max_element(bufferIndices) + 1U);
    for (const auto bufferIndex : bufferIndices) {
        const std::string prefix = "buffers." + std::to_string(bufferIndex);
        const auto declaredLength = sizeValue(document, prefix + ".byteLength");
        if (!declaredLength.has_value()) {
            errors.push_back("buffer " + std::to_string(bufferIndex) + " is missing byteLength");
            continue;
        }

        const auto uri = document.stringValue(prefix + ".uri");
        if (!uri.has_value()) {
            if (payload.container != GltfContainerKind::BinaryGlb || bufferIndex != 0) {
                errors.push_back("buffer " + std::to_string(bufferIndex) + " has no URI or GLB BIN chunk");
                continue;
            }
            outBuffers[bufferIndex].borrowed = payload.binary();
        } else {
            std::string error;
            if (!loadBufferUri(payload.path, *uri, outBuffers[bufferIndex].owned, error)) {
                errors.push_back("buffer " + std::to_string(bufferIndex) + ": " + error);
                continue;
            }
        }

        const auto length = outBuffers[bufferIndex].bytes().size();
        if (length < *declaredLength) {
            errors.push_back(
                "buffer " + std::to_string(bufferIndex) + " contains " +
                std::to_string(length) + " bytes but declares " +
                std::to_string(*declaredLength));
        }
    }
    return errors.empty();
}


} // namespace novacore::assets::detail::gltf
