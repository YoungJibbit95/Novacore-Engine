#include "novacore/render/Renderer.hpp"

#include "vulkan/backend/VulkanBackend.hpp"

#include "novacore/core/Log.hpp"

#if NOVACORE_HAS_SDL3
#include <SDL3/SDL.h>
#endif

#include <algorithm>
#include <array>
#include <cctype>
#include <cstddef>
#include <cstdint>
#include <memory>
#include <optional>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace novacore::render {

namespace {

#if NOVACORE_HAS_SDL3
[[nodiscard]] std::uint8_t colorByte(float value) {
    return static_cast<std::uint8_t>(std::clamp(value, 0.0F, 1.0F) * 255.0F);
}

void setDrawColor(SDL_Renderer* renderer, std::array<float, 4> color) {
    SDL_SetRenderDrawColor(
        renderer,
        colorByte(color[0]),
        colorByte(color[1]),
        colorByte(color[2]),
        colorByte(color[3]));
}

[[nodiscard]] std::array<std::uint8_t, 7> glyphRows(char raw) {
    const char c = static_cast<char>(std::toupper(static_cast<unsigned char>(raw)));
    switch (c) {
    case 'A': return {0x0E, 0x11, 0x11, 0x1F, 0x11, 0x11, 0x11};
    case 'B': return {0x1E, 0x11, 0x11, 0x1E, 0x11, 0x11, 0x1E};
    case 'C': return {0x0E, 0x11, 0x10, 0x10, 0x10, 0x11, 0x0E};
    case 'D': return {0x1E, 0x11, 0x11, 0x11, 0x11, 0x11, 0x1E};
    case 'E': return {0x1F, 0x10, 0x10, 0x1E, 0x10, 0x10, 0x1F};
    case 'F': return {0x1F, 0x10, 0x10, 0x1E, 0x10, 0x10, 0x10};
    case 'G': return {0x0E, 0x11, 0x10, 0x17, 0x11, 0x11, 0x0F};
    case 'H': return {0x11, 0x11, 0x11, 0x1F, 0x11, 0x11, 0x11};
    case 'I': return {0x0E, 0x04, 0x04, 0x04, 0x04, 0x04, 0x0E};
    case 'J': return {0x07, 0x02, 0x02, 0x02, 0x12, 0x12, 0x0C};
    case 'K': return {0x11, 0x12, 0x14, 0x18, 0x14, 0x12, 0x11};
    case 'L': return {0x10, 0x10, 0x10, 0x10, 0x10, 0x10, 0x1F};
    case 'M': return {0x11, 0x1B, 0x15, 0x15, 0x11, 0x11, 0x11};
    case 'N': return {0x11, 0x19, 0x15, 0x13, 0x11, 0x11, 0x11};
    case 'O': return {0x0E, 0x11, 0x11, 0x11, 0x11, 0x11, 0x0E};
    case 'P': return {0x1E, 0x11, 0x11, 0x1E, 0x10, 0x10, 0x10};
    case 'Q': return {0x0E, 0x11, 0x11, 0x11, 0x15, 0x12, 0x0D};
    case 'R': return {0x1E, 0x11, 0x11, 0x1E, 0x14, 0x12, 0x11};
    case 'S': return {0x0F, 0x10, 0x10, 0x0E, 0x01, 0x01, 0x1E};
    case 'T': return {0x1F, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04};
    case 'U': return {0x11, 0x11, 0x11, 0x11, 0x11, 0x11, 0x0E};
    case 'V': return {0x11, 0x11, 0x11, 0x11, 0x11, 0x0A, 0x04};
    case 'W': return {0x11, 0x11, 0x11, 0x15, 0x15, 0x15, 0x0A};
    case 'X': return {0x11, 0x11, 0x0A, 0x04, 0x0A, 0x11, 0x11};
    case 'Y': return {0x11, 0x11, 0x0A, 0x04, 0x04, 0x04, 0x04};
    case 'Z': return {0x1F, 0x01, 0x02, 0x04, 0x08, 0x10, 0x1F};
    case '0': return {0x0E, 0x11, 0x13, 0x15, 0x19, 0x11, 0x0E};
    case '1': return {0x04, 0x0C, 0x04, 0x04, 0x04, 0x04, 0x0E};
    case '2': return {0x0E, 0x11, 0x01, 0x02, 0x04, 0x08, 0x1F};
    case '3': return {0x1E, 0x01, 0x01, 0x0E, 0x01, 0x01, 0x1E};
    case '4': return {0x02, 0x06, 0x0A, 0x12, 0x1F, 0x02, 0x02};
    case '5': return {0x1F, 0x10, 0x10, 0x1E, 0x01, 0x01, 0x1E};
    case '6': return {0x0E, 0x10, 0x10, 0x1E, 0x11, 0x11, 0x0E};
    case '7': return {0x1F, 0x01, 0x02, 0x04, 0x08, 0x08, 0x08};
    case '8': return {0x0E, 0x11, 0x11, 0x0E, 0x11, 0x11, 0x0E};
    case '9': return {0x0E, 0x11, 0x11, 0x0F, 0x01, 0x01, 0x0E};
    case ':': return {0x00, 0x04, 0x04, 0x00, 0x04, 0x04, 0x00};
    case '.': return {0x00, 0x00, 0x00, 0x00, 0x00, 0x0C, 0x0C};
    case '-': return {0x00, 0x00, 0x00, 0x1F, 0x00, 0x00, 0x00};
    case '/': return {0x01, 0x01, 0x02, 0x04, 0x08, 0x10, 0x10};
    case '>': return {0x10, 0x08, 0x04, 0x02, 0x04, 0x08, 0x10};
    case '<': return {0x01, 0x02, 0x04, 0x08, 0x04, 0x02, 0x01};
    default: return {0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00};
    }
}

void fillRect(SDL_Renderer* renderer, float x, float y, float width, float height) {
    const SDL_FRect rect{x, y, width, height};
    SDL_RenderFillRect(renderer, &rect);
}

void drawText(SDL_Renderer* renderer, const DebugText& text) {
    setDrawColor(renderer, text.color);
    float cursorX = text.x;
    const float pixel = std::max(1.0F, text.scale);
    const float step = pixel * 6.0F;

    for (const char c : text.text) {
        if (c == ' ') {
            cursorX += step;
            continue;
        }

        const auto rows = glyphRows(c);
        for (std::size_t row = 0; row < rows.size(); ++row) {
            for (std::uint8_t col = 0; col < 5; ++col) {
                const auto bit = static_cast<std::uint8_t>(1U << (4U - col));
                if ((rows[row] & bit) == 0) {
                    continue;
                }
                fillRect(
                    renderer,
                    cursorX + static_cast<float>(col) * pixel,
                    text.y + static_cast<float>(row) * pixel,
                    pixel,
                    pixel);
            }
        }
        cursorX += step;
    }
}
#endif

struct MeshResourceSlot final {
    MeshResourceHandle handle{};
    std::string assetId;
    std::shared_ptr<const assets::GltfMeshData> meshData;
    MeshResourceUsage usage = MeshResourceUsage::Static;
    bool alive = false;
    std::uint64_t sharedGeometryBytes = 0;
};

std::uint64_t geometryBytes(const assets::GltfMeshData& mesh) {
    std::uint64_t bytes = 0;
    for (const auto& primitive : mesh.primitives) {
        bytes += primitive.positions.size() * sizeof(primitive.positions.front());
        bytes += primitive.normals.size() * sizeof(primitive.normals.front());
        bytes += primitive.texcoords.size() * sizeof(primitive.texcoords.front());
        bytes += primitive.texcoords1.size() * sizeof(primitive.texcoords1.front());
        bytes += primitive.joints.size() * sizeof(primitive.joints.front());
        bytes += primitive.weights.size() * sizeof(primitive.weights.front());
        bytes += primitive.indices.size() * sizeof(primitive.indices.front());
    }
    return bytes;
}

} // namespace

struct MeshResourceRegistry final {
    [[nodiscard]] MeshResourceHandle registerResource(
        std::string assetId,
        const assets::GltfMeshData& meshData,
        MeshResourceUsage usage,
        const std::shared_ptr<const assets::GltfMeshData>& shared = {}) {
        if (assetId.empty() || meshData.primitives.empty()) {
            return {};
        }

        if (const auto existing = find(assetId); existing.isValid()) {
            return existing;
        }

        auto storage = shared ? shared : std::make_shared<assets::GltfMeshData>(meshData);
        const bool reuse = !freeList.empty();
        const auto index = reuse ? freeList.back() : static_cast<std::uint32_t>(slots.size());
        const std::uint32_t next = reuse ? slots[index].handle.generation + 1 : 1;
        const MeshResourceHandle handle{index, next == 0 ? 1U : next};
        const auto sharedBytes = shared && usage == MeshResourceUsage::Static ? geometryBytes(meshData) : 0;
        MeshResourceSlot slot{handle, std::move(assetId), std::move(storage), usage, true, sharedBytes};
        const auto entry = handlesByAssetId.emplace(slot.assetId, handle).first;
        if (reuse) {
            slots[index] = std::move(slot);
            freeList.pop_back();
        } else {
            try {
                slots.push_back(std::move(slot));
            } catch (...) {
                handlesByAssetId.erase(entry);
                throw;
            }
        }
        ++totals.registeredResources;
        totals.dynamicVertexResources += usage == MeshResourceUsage::DynamicVertices;
        totals.totalPrimitives += meshData.primitiveCount();
        totals.totalVertices += meshData.vertexCount();
        totals.totalIndices += meshData.indexCount();
        totals.sharedStaticGeometryBytes += sharedBytes;
        return handle;
    }

    [[nodiscard]] bool canUpdateVertices(
        MeshResourceHandle handle,
        const assets::GltfMeshData& meshData) const {
        const auto* slot = constSlot(handle);
        if (slot == nullptr || slot->usage != MeshResourceUsage::DynamicVertices ||
            slot->meshData == nullptr ||
            slot->meshData->primitives.size() != meshData.primitives.size()) {
            return false;
        }

        for (std::size_t index = 0; index < meshData.primitives.size(); ++index) {
            const auto& current = slot->meshData->primitives[index];
            const auto& updated = meshData.primitives[index];
            if (current.positions.size() != updated.positions.size() ||
                current.indices.size() != updated.indices.size()) {
                return false;
            }
        }
        return true;
    }

    void release(MeshResourceHandle handle) {
        auto* slot = mutableSlot(handle);
        if (slot == nullptr) {
            return;
        }

        freeList.push_back(handle.index);
        --totals.registeredResources;
        totals.dynamicVertexResources -= slot->usage == MeshResourceUsage::DynamicVertices;
        totals.totalPrimitives -= slot->meshData->primitiveCount();
        totals.totalVertices -= slot->meshData->vertexCount();
        totals.totalIndices -= slot->meshData->indexCount();
        totals.sharedStaticGeometryBytes -= slot->sharedGeometryBytes;
        handlesByAssetId.erase(slot->assetId);
        slot->assetId.clear();
        slot->meshData.reset();
        slot->usage = MeshResourceUsage::Static;
        slot->alive = false;
    }

    [[nodiscard]] MeshResourceHandle find(std::string_view assetId) const {
        const auto it = handlesByAssetId.find(std::string(assetId));
        if (it == handlesByAssetId.end()) {
            return {};
        }
        return it->second;
    }

    [[nodiscard]] std::optional<MeshResourceView> view(MeshResourceHandle handle) const {
        const auto* slot = constSlot(handle);
        if (slot == nullptr || slot->meshData == nullptr) {
            return std::nullopt;
        }
        return MeshResourceView{slot->handle, slot->assetId, slot->meshData, slot->usage};
    }

    [[nodiscard]] std::vector<MeshResourceView> views() const {
        std::vector<MeshResourceView> result;
        result.reserve(slots.size());
        for (const auto& slot : slots) {
            if (!slot.alive || slot.meshData == nullptr) {
                continue;
            }
            result.push_back(MeshResourceView{slot.handle, slot.assetId, slot.meshData, slot.usage});
        }
        return result;
    }

    [[nodiscard]] MeshResourceStats stats() const {
        return totals;
    }

private:
    [[nodiscard]] const MeshResourceSlot* constSlot(MeshResourceHandle handle) const {
        if (!handle.isValid() || handle.index >= slots.size()) {
            return nullptr;
        }
        const auto& slot = slots[handle.index];
        if (!slot.alive || slot.handle != handle) {
            return nullptr;
        }
        return &slot;
    }

    [[nodiscard]] MeshResourceSlot* mutableSlot(MeshResourceHandle handle) {
        if (!handle.isValid() || handle.index >= slots.size()) {
            return nullptr;
        }
        auto& slot = slots[handle.index];
        if (!slot.alive || slot.handle != handle) {
            return nullptr;
        }
        return &slot;
    }

    std::vector<MeshResourceSlot> slots;
    MeshResourceStats totals;
    std::vector<std::uint32_t> freeList;
    std::unordered_map<std::string, MeshResourceHandle> handlesByAssetId;
};

RenderMaterialFallbackValidation validateRenderMaterialFallback(RenderMaterialFallback material) {
    constexpr float kMinRimScale = 0.0F;
    constexpr float kMaxRimScale = 3.0F;
    constexpr float kMinSpecularScale = 0.0F;
    constexpr float kMaxSpecularScale = 3.0F;
    constexpr float kMinContrastScale = 0.25F;
    constexpr float kMaxContrastScale = 2.5F;
    constexpr float kMinSaturationScale = 0.0F;
    constexpr float kMaxSaturationScale = 2.5F;

    RenderMaterialFallbackValidation result{};
    result.sanitized.rimScale = std::clamp(material.rimScale, kMinRimScale, kMaxRimScale);
    result.sanitized.specularScale = std::clamp(material.specularScale, kMinSpecularScale, kMaxSpecularScale);
    result.sanitized.contrastScale = std::clamp(material.contrastScale, kMinContrastScale, kMaxContrastScale);
    result.sanitized.saturationScale = std::clamp(material.saturationScale, kMinSaturationScale, kMaxSaturationScale);
    result.rimScaleClamped = result.sanitized.rimScale != material.rimScale;
    result.specularScaleClamped = result.sanitized.specularScale != material.specularScale;
    result.contrastScaleClamped = result.sanitized.contrastScale != material.contrastScale;
    result.saturationScaleClamped = result.sanitized.saturationScale != material.saturationScale;
    return result;
}

RenderMaterialFallback sanitizeRenderMaterialFallback(RenderMaterialFallback material) {
    return validateRenderMaterialFallback(material).sanitized;
}

RenderSwapchainExtentStressResult evaluateRenderSwapchainExtentStress(
    std::uint32_t currentWidth,
    std::uint32_t currentHeight,
    std::uint32_t requestedWidth,
    std::uint32_t requestedHeight) {
    RenderSwapchainExtentStressResult result{};
    result.currentWidth = currentWidth;
    result.currentHeight = currentHeight;
    result.requestedWidth = requestedWidth;
    result.requestedHeight = requestedHeight;
    result.currentValid = currentWidth > 0U && currentHeight > 0U;
    result.requestedValid = requestedWidth > 0U && requestedHeight > 0U;
    result.extentMismatch = result.currentValid &&
        result.requestedValid &&
        (currentWidth != requestedWidth || currentHeight != requestedHeight);
    result.shouldRecreate = result.extentMismatch;
    return result;
}

Renderer::Renderer()
    : meshResources_(std::make_unique<MeshResourceRegistry>()) {}

Renderer::~Renderer() {
    shutdown();
}

bool Renderer::create(platform::Window& window, const RendererCreateInfo& info) {
    clearColor_ = info.clearColor;
    vulkanRuntime_ = probeVulkanRuntime();
    vulkanSummary_ = vulkanRuntimeSummary(vulkanRuntime_);

    if (vulkanRuntime_.usable()) {
        core::logInfo("render", "Vulkan runtime detected: " + vulkanSummary_);
    } else {
        core::logWarning("render", "Vulkan runtime unavailable: " + vulkanSummary_);
        for (const auto& error : vulkanRuntime_.errors) {
            core::logWarning("render", "Vulkan probe: " + error);
        }
    }

#if NOVACORE_HAS_VULKAN && NOVACORE_HAS_SDL3
    if (info.preferVulkan && !window.isHeadless()) {
        vulkanBackend_ = std::make_unique<VulkanBackend>();
        if (vulkanBackend_->create(window, info)) {
            for (const auto& resource : meshResources_->views()) {
                vulkanBackend_->registerMeshResource(resource);
            }
            ready_ = true;
            vulkanCapable_ = true;
            vulkanSummary_ += "\nSelected adapter: " + std::string(vulkanBackend_->deviceName()) +
                "\nActive shading: rasterization\n" + vulkanBackend_->deviceFeatureSummary();
            core::logInfo("render", "Vulkan backend active: " + std::string(vulkanBackend_->deviceName()));
            return true;
        }
        vulkanBackend_.reset();
        if (info.requireVulkan) {
            core::logWarning("render", "Vulkan backend failed and Vulkan is required; SDL debug fallback is disabled");
            ready_ = true;
            vulkanCapable_ = false;
            return true;
        }
        core::logWarning("render", "Vulkan backend failed; falling back to SDL debug/null renderer");
    }
#endif

    if (info.requireVulkan && !window.isHeadless()) {
        core::logWarning("render", "Vulkan backend required but unavailable in this build/runtime; SDL debug fallback is disabled");
        ready_ = true;
        vulkanCapable_ = false;
        return true;
    }

#if NOVACORE_HAS_SDL3
    if (!window.isHeadless()) {
        sdlRenderer_ = SDL_CreateRenderer(static_cast<SDL_Window*>(window.nativeHandle()), nullptr);
        if (sdlRenderer_ != nullptr) {
            ready_ = true;
            vulkanCapable_ = false;
            core::logInfo("render", "SDL debug renderer created");
            return true;
        }
        core::logWarning("render", "SDL debug renderer unavailable: " + std::string(SDL_GetError()));
    }
#endif

    (void)window;

    ready_ = true;
    vulkanCapable_ = false;
    core::logWarning("render", "Using null renderer fallback");
    return true;
}

MeshResourceHandle Renderer::registerMeshResource(
    std::string assetId,
    const assets::GltfMeshData& meshData,
    MeshResourceUsage usage) {
    return queueRegisteredMesh(meshResources_->registerResource(std::move(assetId), meshData, usage));
}

MeshResourceHandle Renderer::registerSharedStaticMesh(
    std::string assetId, const std::shared_ptr<const assets::GltfMeshData>& meshData) {
    return registerSharedMeshResource(std::move(assetId), meshData, MeshResourceUsage::Static);
}

MeshResourceHandle Renderer::registerSharedMeshResource(
    std::string assetId, const std::shared_ptr<const assets::GltfMeshData>& meshData, MeshResourceUsage usage) {
    const auto handle = meshData
        ? meshResources_->registerResource(std::move(assetId), *meshData, usage, meshData)
        : MeshResourceHandle{};
    return queueRegisteredMesh(handle);
}

MeshResourceHandle Renderer::queueRegisteredMesh(MeshResourceHandle handle) {
    if (!handle.isValid()) {
        core::logWarning("render", "Mesh resource registration rejected invalid mesh data");
        return {};
    }

    if (vulkanBackend_ != nullptr && vulkanBackend_->ready()) {
        const auto resource = meshResources_->view(handle);
        if (resource.has_value()) {
            vulkanBackend_->registerMeshResource(*resource);
        }
    }
    return handle;
}

bool Renderer::updateMeshResourceVertices(
    MeshResourceHandle handle,
    const assets::GltfMeshData& meshData) {
    if (!meshResources_->canUpdateVertices(handle, meshData)) {
        core::logWarning("render", "Dynamic mesh vertex update rejected incompatible mesh data");
        return false;
    }

    if (vulkanBackend_ != nullptr && vulkanBackend_->ready()) {
        return vulkanBackend_->updateMeshResourceVertices(handle, meshData);
    }
    return true;
}

void Renderer::releaseMeshResource(MeshResourceHandle handle) {
    if (!handle.isValid()) {
        return;
    }

    if (vulkanBackend_ != nullptr && vulkanBackend_->ready()) {
        vulkanBackend_->releaseMeshResource(handle);
    }
    meshResources_->release(handle);
}

bool Renderer::supportsGpuSkinning() const {
    return vulkanBackend_ != nullptr && vulkanBackend_->supportsGpuSkinning();
}

bool Renderer::updateSkinnedMeshResource(MeshResourceHandle handle, std::size_t skinIndex,
                                         std::span<const animation::Mat4> palette) {
    return vulkanBackend_ != nullptr && vulkanBackend_->updateSkinnedMeshResource(handle, skinIndex, palette);
}

MeshResourceHandle Renderer::findMeshResource(std::string_view assetId) const {
    return meshResources_->find(assetId);
}

std::shared_ptr<const assets::GltfMeshData> Renderer::staticMeshData(MeshResourceHandle handle) const {
    const auto resource = meshResources_->view(handle);
    if (!resource || resource->usage != MeshResourceUsage::Static) return {};
    return resource->meshData;
}

bool Renderer::meshUploadFailed(MeshResourceHandle handle) const {
    return handle.isValid() && vulkanBackend_ && vulkanBackend_->ready() &&
           vulkanBackend_->meshUploadFailed(handle);
}

MeshResourceStats Renderer::meshResourceStats() const {
    auto stats = meshResources_->stats();
    if (vulkanBackend_ != nullptr && vulkanBackend_->ready()) {
        const auto gpuStats = vulkanBackend_->meshResourceStats();
        stats.pendingUploadResources = gpuStats.pendingUploadResources;
        stats.residentResources = gpuStats.residentResources;
        stats.failedResources = gpuStats.failedResources;
        stats.uploadQueueLength = gpuStats.uploadQueueLength;
        stats.deferredDestroyCount = gpuStats.deferredDestroyCount;
        stats.gpuUploadAttemptCount = gpuStats.gpuUploadAttemptCount;
        stats.gpuUploadSuccessCount = gpuStats.gpuUploadSuccessCount;
        stats.gpuUploadFailureCount = gpuStats.gpuUploadFailureCount;
        stats.gpuUploadQueueProcessedCount = gpuStats.gpuUploadQueueProcessedCount;
        stats.gpuUploadRetireCount = gpuStats.gpuUploadRetireCount;
        stats.gpuUploadDestroyedCount = gpuStats.gpuUploadDestroyedCount;
        stats.dynamicVertexUpdateAttemptCount = gpuStats.dynamicVertexUpdateAttemptCount;
        stats.dynamicVertexUpdateSuccessCount = gpuStats.dynamicVertexUpdateSuccessCount;
        stats.dynamicVertexUpdateFailureCount = gpuStats.dynamicVertexUpdateFailureCount;
    }
    return stats;
}

RenderBackendFrameStats Renderer::backendFrameStats() const {
    if (vulkanBackend_ != nullptr) {
        return vulkanBackend_->frameStats();
    }
    return {};
}

void Renderer::beginFrame(const RenderFrameInfo& info) {
    clearColor_ = info.clearColor;

    if (vulkanBackend_ != nullptr && vulkanBackend_->ready()) {
        vulkanBackend_->beginFrame(info);
        return;
    }

#if NOVACORE_HAS_SDL3
    if (sdlRenderer_ != nullptr) {
        auto* renderer = static_cast<SDL_Renderer*>(sdlRenderer_);
        setDrawColor(renderer, clearColor_);
        SDL_RenderClear(renderer);

        for (const auto& rect : info.debugRects) {
            setDrawColor(renderer, rect.color);
            fillRect(renderer, rect.x, rect.y, rect.width, rect.height);
        }

        for (const auto& line : info.debugLines) {
            setDrawColor(renderer, line.color);
            SDL_RenderLine(renderer, line.x0, line.y0, line.x1, line.y1);
        }

        for (const auto& text : info.debugTexts) {
            drawText(renderer, text);
        }
    }
#else
    (void)info;
#endif
}

void Renderer::endFrame() {
    if (vulkanBackend_ != nullptr && vulkanBackend_->ready()) {
        vulkanBackend_->endFrame();
        return;
    }

#if NOVACORE_HAS_SDL3
    if (sdlRenderer_ != nullptr) {
        SDL_RenderPresent(static_cast<SDL_Renderer*>(sdlRenderer_));
    }
#endif
}

void Renderer::shutdown() {
    if (vulkanBackend_ != nullptr) {
        vulkanBackend_->shutdown();
        vulkanBackend_.reset();
    }

#if NOVACORE_HAS_SDL3
    if (sdlRenderer_ != nullptr) {
        SDL_DestroyRenderer(static_cast<SDL_Renderer*>(sdlRenderer_));
        sdlRenderer_ = nullptr;
    }
#endif

    if (ready_) {
        core::logInfo("render", "Renderer shutdown");
    }
    ready_ = false;
    vulkanCapable_ = false;
    vulkanSummary_ = "not probed";
    vulkanRuntime_ = {};
}

std::string_view Renderer::backendName() const {
    if (vulkanBackend_ != nullptr && vulkanBackend_->ready()) {
        return "vulkan-world";
    }
    if (sdlRenderer_ != nullptr) {
        return "sdl-debug";
    }
    return vulkanCapable_ ? "vulkan-unavailable" : "null";
}

std::string_view Renderer::vulkanSummary() const {
    return vulkanSummary_;
}

bool Renderer::vulkanRuntimeAvailable() const {
    return vulkanRuntime_.usable();
}

bool Renderer::isReady() const {
    return ready_;
}

} // namespace novacore::render


