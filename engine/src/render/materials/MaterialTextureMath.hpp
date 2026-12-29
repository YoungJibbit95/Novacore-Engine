#pragma once

#include "../camera/CameraMath.hpp"
#include <cassert>
#include <memory>
#include <span>
#include <vector>

namespace novacore::render::detail {

// glTF stores roughness in G and metallic in B. Forward compaction is safe
// because the packed pair never overwrites the next source texel.
inline void packMetallicRoughness(std::vector<std::uint8_t>& rgba) {
    const std::size_t texels = rgba.size() / 4;
    for (std::size_t i = 0; i < texels; ++i) {
        rgba[2 * i] = rgba[4 * i + 1];
        rgba[2 * i + 1] = rgba[4 * i + 2];
    }
    rgba.resize(2 * texels);
}

struct MaterialAnisotropyPolicy final {
    float supported = 1.F;
    float enabled = 1.F;

    [[nodiscard]] float forSampler(const assets::GltfSamplerData& source, std::uint32_t mipLevels) const {
        // Nearest texels, nearest mip transitions and mipless lookups keep authored filtering.
        constexpr int linear = 9729;
        constexpr int linearMipmapLinear = 9987;
        return mipLevels > 1 && source.magFilter == linear && source.minFilter == linearMipmapLinear ? enabled : 1.F;
    }

    // At 80% internal resolution a native texel spans 1.25 texels on
    // screen. Recover three quarters of that extra mip for opaque colour
    // only, preserving some prefiltering for subpixel movement. No bias
    // on low AF tiers or on linear data used for specular shading.
    [[nodiscard]] float colorMipBias(const RendererCreateInfo& info) const {
        if (!(enabled >= 8.F) || !info.linearHdr || !std::isfinite(info.linearHdrScale)) return 0.F;
        const float scale = std::clamp(info.linearHdrScale, 0.5F, 1.F);
        return std::max(-0.375F, 0.75F * std::log2(scale));
    }
};

[[nodiscard]] inline MaterialAnisotropyPolicy materialAnisotropyPolicy(bool deviceFeature, float deviceLimit,
                                                                      std::uint32_t requested) {
    if (!deviceFeature || !std::isfinite(deviceLimit) || deviceLimit <= 1.F) return {};
    if (requested != 1 && requested != 4 && requested != 8 && requested != 16) {
        requested = RendererCreateInfo{}.materialAnisotropy;
    }
    return {deviceLimit, std::min(deviceLimit, static_cast<float>(requested))};
}

[[nodiscard]] constexpr std::uint64_t materialImageLimit(std::uint64_t largestLocalHeap,
                                                         std::uint64_t requestedBytes) {
    constexpr std::uint64_t mib = 1024ULL * 1024;
    constexpr std::uint64_t maximumRequest = std::uint64_t{UINT32_MAX} * mib;
    const auto heap = largestLocalHeap;
    // Reserve room for targets, geometry, uploads and the desktop. On
    // small devices leave three quarters free until the fixed reserve fits.
    // Divide before adding so even synthetic UINT64_MAX heaps are safe.
    const auto reserve = std::max(1536 * mib, heap / 4 + heap / 8);
    const auto maximum = std::max(heap / 4, heap - std::min(heap, reserve));
    if (requestedBytes >= maximumRequest) return maximum;
    if (requestedBytes) return std::min(requestedBytes, maximum);

    // Auto grows continuously from 1/4 at 4 GiB to 3/8 at 8 GiB. Keep
    // the same ratio on larger heaps. No rounding up to a nominal GPU tier.
    const auto extra = heap > 4096 * mib ? (heap - 4096 * mib) / 4 : 0;
    return std::min(maximum, heap / 4 + std::min(heap / 8, extra));
}

struct MaterialImageBudget final {
    std::uint64_t limit = 0;
    std::uint64_t used = 0;
    std::uint64_t rejected = 0;
    std::size_t cachedImages = 0;
    std::size_t reducedImages = 0;
    std::size_t compressedImages = 0;

    // First upload only. Keep room for late material and sky uploads.
    // Small tiers start reducing below 16 RGBA bases, larger tiers below
    // eight (32 MiB at 1K, capped at 128 MiB at 2K+). The actual Vulkan
    // allocation, including mip levels and alignment, still passes reserve().
    [[nodiscard]] constexpr bool preferLowerBaseMip(std::uint32_t width, std::uint32_t height, bool mips) const {
        constexpr std::uint64_t mib = 1024ULL * 1024;
        if (!mips || used >= limit || width % 2 || height % 2) return false;
        const auto texels = std::uint64_t{width} * height;
        const auto remaining = limit - used;
        // Even a single-channel base cannot fit after halving both dimensions.
        if (texels < mib || texels / 4 > remaining) return false;
        // On small heaps many 1K maps can fill the cache before a second
        // batch of 2K assets arrives. Require both a substantial working
        // set and actual pressure so tiny images alone never trigger it.
        if (limit <= 512 * mib && cachedImages >= 64 && used >= limit * 3 / 8) return true;
        const auto bases = limit < 1024 * mib ? 16ULL : 8ULL;
        const auto headroom = std::min(texels, 4 * mib) * 4 * bases;
        return remaining < headroom;
    }

    // On constrained streaming tiers the first uploaded base sticks for
    // the lifetime of every referencing mesh. Waiting until the last 128
    // MiB lets a few 2K sets crowd out entire materials on the next map.
    // Give camera models a larger full-detail allowance. Never discard an
    // authored level zero for a mipless sampler or halve a small atlas.
    [[nodiscard]] constexpr bool streamLowerBaseMip(std::uint32_t width, std::uint32_t height,
                                                   bool allow, bool viewModel) const {
        if (preferLowerBaseMip(width, height, allow)) return true;
        constexpr std::uint64_t mib = 1024ULL * 1024;
        if (!allow || limit > 1024 * mib || used >= limit || width % 2 || height % 2) return false;
        const auto texels = std::uint64_t{width} * height;
        if (texels < mib || texels / 4 > limit - used) return false;
        if (texels >= 4 * mib && used >= limit / (viewModel ? 4 : 8)) return true;
        // Begin reducing 1K world maps just before half occupancy. The
        // remaining room covers later zones and the next environment cube.
        return !viewModel && cachedImages >= 32 && used >= limit * 7 / 16;
    }

    // At 256/512 MiB even a complete set of first lower mips can exceed
    // the heap allowance. Start from the affordable level on first use,
    // preserving an extra level on the camera models. Never invent a level
    // on a mipless or odd-sized source.
    [[nodiscard]] constexpr unsigned streamBaseMip(std::uint32_t width, std::uint32_t height,
                                                   bool allow, bool viewModel) const {
        constexpr std::uint64_t mib = 1024ULL * 1024;
        if (!allow || !width || !height || used >= limit) return 0;
        // A map transition can start with most of the allowance still in
        // use. In the last 128 MiB budget the incoming set against free
        // bytes. Each halving of headroom drops one world mip. This leaves
        // room for more distinct maps as we approach the allocation limit.
        const auto remaining = limit - used;
        const bool pressure = limit <= 1024 * mib && remaining <= std::min(limit / 4, 128 * mib);
        if (limit > 512 * mib && !pressure) {
            return streamLowerBaseMip(width, height, allow, viewModel) ? 1U : 0U;
        }
        unsigned worldEdge = limit <= 256 * mib ? 256U : 512U;
        if (pressure && remaining <= 64 * mib) worldEdge = remaining <= 32 * mib ? 128U : 256U;
        const unsigned edge = worldEdge * (viewModel ? 2U : 1U);
        const unsigned maxLevels = pressure ? 4U : 2U;
        unsigned level = 0;
        while (level < maxLevels && !(width % 2) && !(height % 2) &&
               std::uint64_t{width} * height > std::uint64_t{edge} * edge) {
            width /= 2;
            height /= 2;
            ++level;
        }
        return level;
    }

    bool reserve(std::uint64_t bytes) {
        if (bytes == 0 || used > limit || bytes > limit - used) {
            ++rejected;
            return false;
        }
        used += bytes;
        return true;
    }
    bool release(std::uint64_t bytes) {
        if (bytes > used) {
            return false;
        }
        used -= bytes;
        return true;
    }
};

// Owned by one GPU image, regardless of how many descriptors use it.
// Fallback and environment images reserve bytes without entering the glTF cache.
class MaterialImageAllocation final {
public:
    MaterialImageAllocation() = default;
    MaterialImageAllocation(const MaterialImageAllocation&) = delete;
    MaterialImageAllocation& operator=(const MaterialImageAllocation&) = delete;

    ~MaterialImageAllocation() {
        if (!budget_) {
            return;
        }
        if (cached_) {
            assert(budget_->cachedImages > 0);
            --budget_->cachedImages;
            if (reduced_) {
                assert(budget_->reducedImages > 0);
                --budget_->reducedImages;
            }
            if (compressed_) {
                assert(budget_->compressedImages > 0);
                --budget_->compressedImages;
            }
        }
        (void)budget_->release(bytes_);
    }

    [[nodiscard]] bool reserve(const std::shared_ptr<MaterialImageBudget>& budget, std::uint64_t bytes) {
        if (budget_ || !budget || !budget->reserve(bytes)) {
            return false;
        }
        budget_ = budget;
        bytes_ = bytes;
        return true;
    }

    [[nodiscard]] bool reduced() const noexcept { return reduced_; }

    void markCached(bool reduced = false, bool compressed = false) noexcept {
        assert(budget_ && !cached_);
        ++budget_->cachedImages;
        if (reduced) ++budget_->reducedImages;
        if (compressed) ++budget_->compressedImages;
        reduced_ = reduced;
        compressed_ = compressed;
        cached_ = true;
    }

private:
    std::shared_ptr<MaterialImageBudget> budget_;
    std::uint64_t bytes_ = 0;
    bool cached_ = false;
    bool reduced_ = false;
    bool compressed_ = false;
};

struct MaterialTextureUniforms final {
    std::array<float, 4> mapEnabled{}; // base color, metallic/roughness, normal, emissive
    std::array<float, 4> emissiveNormalScale{};
    std::array<std::uint32_t, 4> uvSets{};
    // AO strength, AO mode, AO UV set and base-color UV tiling; see material_textures.glsl.
    std::array<float, 4> occlusion{0, 0, 0, 1};
};
static_assert(sizeof(MaterialTextureUniforms) == 64);
static_assert(offsetof(MaterialTextureUniforms, emissiveNormalScale) == 16);
static_assert(offsetof(MaterialTextureUniforms, uvSets) == 32);
static_assert(offsetof(MaterialTextureUniforms, occlusion) == 48);

[[nodiscard]] inline MaterialTextureUniforms materialFactorFallbackUniforms(const assets::GltfMaterialData& material) {
    MaterialTextureUniforms result{};
    result.emissiveNormalScale[3] = 1;
    const auto emissive = material.emissiveFactor * material.emissiveStrength;
    if (std::isfinite(material.emissiveStrength) && material.emissiveStrength >= 0 && finiteVec3(emissive) &&
        emissive.x >= 0 && emissive.y >= 0 && emissive.z >= 0) {
        result.emissiveNormalScale = {emissive.x, emissive.y, emissive.z, 1};
    }
    return result;
}

[[nodiscard]] inline std::optional<MaterialTextureUniforms>
materialTextureUniforms(const assets::GltfMaterialData& material) {
    const std::array coordinates{material.baseColorTexCoord, material.metallicRoughnessTexCoord,
                                 material.normalTexCoord, material.emissiveTexCoord};
    const std::array indices{material.baseColorTextureIndex, material.metallicRoughnessTextureIndex,
                             material.normalTextureIndex, material.emissiveTextureIndex};
    if (material.alphaMode != "OPAQUE" || !std::isfinite(material.baseColorTiling) ||
        material.baseColorTiling <= 0.0F || !std::isfinite(material.normalScale) ||
        !std::isfinite(material.emissiveStrength) || material.emissiveStrength < 0 ||
        !std::isfinite(material.metallicFactor) || material.metallicFactor < 0 || material.metallicFactor > 1 ||
        !std::isfinite(material.roughnessFactor) || material.roughnessFactor < 0 || material.roughnessFactor > 1) {
        return std::nullopt;
    }
    for (std::size_t slot = 0; slot < coordinates.size(); ++slot) {
        if (indices[slot] >= 0 && (coordinates[slot] > 1 || material.textureTransforms[slot].enabled)) {
            return std::nullopt;
        }
    }
    for (const auto value : material.baseColorFactor) {
        if (!std::isfinite(value) || value < 0 || value > 1) {
            return std::nullopt;
        }
    }
    const auto emissive = material.emissiveFactor * material.emissiveStrength;
    if (!finiteVec3(emissive) || emissive.x < 0 || emissive.y < 0 || emissive.z < 0) {
        return std::nullopt;
    }
    return MaterialTextureUniforms{{}, {emissive.x, emissive.y, emissive.z, material.normalScale}, coordinates,
                                   {0, 0, 0, material.baseColorTiling}};
}

inline constexpr std::size_t materialOcclusionSlot = 4;

enum class MaterialOcclusionMode : std::uint8_t { Disabled, SharedSample, SeparateSample };

struct MaterialTextureReference final {
    std::size_t imageIndex{};
    assets::GltfSamplerData sampler{};
};

[[nodiscard]] inline std::optional<MaterialTextureReference>
resolveMaterialTexture(const assets::GltfMeshData& mesh, int textureIndex) {
    if (textureIndex < 0 || static_cast<std::size_t>(textureIndex) >= mesh.textures.size()) {
        return std::nullopt;
    }
    const auto& texture = mesh.textures[static_cast<std::size_t>(textureIndex)];
    if (texture.imageIndex < 0 || static_cast<std::size_t>(texture.imageIndex) >= mesh.images.size() ||
        texture.samplerIndex < -1 || (texture.samplerIndex >= 0 &&
                                     static_cast<std::size_t>(texture.samplerIndex) >= mesh.samplers.size())) {
        return std::nullopt;
    }
    return MaterialTextureReference{
        static_cast<std::size_t>(texture.imageIndex),
        texture.samplerIndex >= 0 ? mesh.samplers[static_cast<std::size_t>(texture.samplerIndex)]
                                  : assets::GltfSamplerData{},
    };
}

[[nodiscard]] inline bool materialSamplerUsesMips(const assets::GltfSamplerData& sampler) {
    return sampler.minFilter >= 9984 && sampler.minFilter <= 9987;
}

struct MaterialOcclusionPlan final {
    MaterialOcclusionMode mode = MaterialOcclusionMode::Disabled;
    MaterialTextureReference texture{};
};

[[nodiscard]] inline std::optional<MaterialOcclusionPlan>
materialOcclusionPlan(const assets::GltfMeshData& mesh, const assets::GltfMaterialData& material) {
    if (material.occlusionTextureIndex == -1 || material.occlusionStrength == 0.0F) {
        return MaterialOcclusionPlan{};
    }
    const auto occlusion = resolveMaterialTexture(mesh, material.occlusionTextureIndex);
    if (!occlusion || !std::isfinite(material.occlusionStrength) || material.occlusionStrength < 0.0F ||
        material.occlusionStrength > 1.0F || material.occlusionTexCoord > 1 ||
        material.textureTransforms[materialOcclusionSlot].enabled) {
        return std::nullopt;
    }
    const auto mr = resolveMaterialTexture(mesh, material.metallicRoughnessTextureIndex);
    const auto& aoSampler = occlusion->sampler;
    const bool sameSample = mr && mr->imageIndex == occlusion->imageIndex &&
        material.metallicRoughnessTexCoord == material.occlusionTexCoord &&
        mr->sampler.magFilter == aoSampler.magFilter && mr->sampler.minFilter == aoSampler.minFilter &&
        mr->sampler.wrapS == aoSampler.wrapS && mr->sampler.wrapT == aoSampler.wrapT;
    return MaterialOcclusionPlan{
        sameSample ? MaterialOcclusionMode::SharedSample : MaterialOcclusionMode::SeparateSample,
        *occlusion,
    };
}

struct MaterialMipRequest final {
    bool generateChain;
    bool allowReduction;

    [[nodiscard]] constexpr bool accepts(bool completeChain, bool reduced) const {
        return (!generateChain || completeChain) && (!reduced || allowReduction);
    }
};

struct MaterialImageRequirements final {
    bool preserveRed = false;
    bool needsMipChain = false;
    bool needsOriginalBase = false;

    void includeSampler(bool usesMips) {
        needsMipChain |= usesMips;
        needsOriginalBase |= !usesMips;
    }

    // One linear image may need both a full chain for AO and the original
    // level zero for a separate, non-mipmapped metallic/roughness sampler.
    [[nodiscard]] MaterialMipRequest mipRequest(bool samplerMips, bool linearRgba) const {
        const bool shared = linearRgba && preserveRed;
        return {samplerMips || (shared && needsMipChain), samplerMips && !(shared && needsOriginalBase)};
    }
};

// Share one linear image when multiple glTF texture objects refer to the same
// source with different samplers. AO's red channel and the strongest mip
// requirement must be known before uploading an MR-only use of that source.
[[nodiscard]] inline std::vector<MaterialImageRequirements>
materialImageRequirements(const assets::GltfMeshData& mesh, const std::vector<bool>& referenced) {
    std::vector<MaterialImageRequirements> requirements(mesh.images.size());
    for (std::size_t i = 0; i < mesh.materials.size(); ++i) {
        if (!referenced[i]) {
            continue;
        }
        const auto& material = mesh.materials[i];
        if (const auto ao = materialOcclusionPlan(mesh, material); ao && ao->mode != MaterialOcclusionMode::Disabled) {
            auto& usage = requirements[ao->texture.imageIndex];
            usage.preserveRed = true;
            usage.includeSampler(materialSamplerUsesMips(ao->texture.sampler));
        }
        for (const auto index : {material.metallicRoughnessTextureIndex, material.normalTextureIndex}) {
            if (const auto texture = resolveMaterialTexture(mesh, index)) {
                requirements[texture->imageIndex].includeSampler(materialSamplerUsesMips(texture->sampler));
            }
        }
    }
    return requirements;
}

[[nodiscard]] inline std::uint64_t imageContentHash(std::span<const std::uint8_t> bytes) {
    std::uint64_t value = 14695981039346656037ULL;
    for (const auto byte : bytes) {
        value = (value ^ byte) * 1099511628211ULL;
    }
    return value;
}

[[nodiscard]] inline bool sameImageContent(const std::shared_ptr<const std::vector<std::uint8_t>>& a,
                                           const std::shared_ptr<const std::vector<std::uint8_t>>& b) {
    return a && b && (a == b || *a == *b);
}

} // namespace novacore::render::detail
