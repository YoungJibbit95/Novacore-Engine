#pragma once
#include "novacore/assets/GltfDocument.hpp"

namespace novacore::assets::detail::gltf {

// Source payload owns file bytes; offsets survive moves. GLB BIN views remain
// borrowed for one import call; external and URI buffers own their bytes.
struct GltfPayload final {
    struct Chunk final {
        std::size_t offset = 0;
        std::size_t size = 0;
    };

    std::filesystem::path path;
    GltfContainerKind container = GltfContainerKind::Text;
    std::uint32_t glbVersion = 0;
    std::uint64_t declaredLengthBytes = 0;
    // Offsets survive a move of the file string, even for short text files.
    std::string fileBytes;
    Chunk jsonChunk;
    Chunk binaryChunk;
    std::string joinedBinary;

    [[nodiscard]] std::string_view json() const {
        return std::string_view(fileBytes).substr(jsonChunk.offset, jsonChunk.size);
    }
    [[nodiscard]] std::string_view binary() const {
        return joinedBinary.empty() ? std::string_view(fileBytes).substr(binaryChunk.offset, binaryChunk.size)
                                    : std::string_view(joinedBinary);
    }
};

struct GltfBuffer final {
    std::string owned; // External and data-URI buffers.
    std::string_view borrowed; // Optional view into the call's GltfPayload.

    [[nodiscard]] std::string_view bytes() const { return borrowed.empty() ? std::string_view(owned) : borrowed; }
};

using GltfBuffers = std::vector<GltfBuffer>;


[[nodiscard]] GltfSceneInfoLoadResult parseDocument(std::string_view json, core::ConfigDocument& outDocument);
[[nodiscard]] GltfSceneInfoLoadResult fillSceneInfoFromPayload(const GltfPayload&, const core::ConfigDocument&, GltfSceneInfo&);
[[nodiscard]] GltfSceneInfoLoadResult loadPayload(const std::filesystem::path&, GltfPayload&);
[[nodiscard]] bool percentDecode(std::string_view encoded, std::string& decoded, std::string& error);
[[nodiscard]] bool loadBufferUri(const std::filesystem::path& documentPath, std::string_view uri,
    std::string& outBytes, std::string& error);
[[nodiscard]] bool loadBuffers(const GltfPayload&, const core::ConfigDocument&, GltfBuffers&, std::vector<std::string>& errors);
} // namespace novacore::assets::detail::gltf
