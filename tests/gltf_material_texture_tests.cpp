#include "../engine/src/assets/import/image/ImageDecoder.hpp"
#include "../engine/src/render/materials/MaterialBaseMip.hpp"
#include "../engine/src/render/materials/MaterialTextureMath.hpp"
#include "../engine/src/render/materials/MaterialScalarPacking.hpp"
#include "fixtures/material_image_cache.hpp"
#include "novacore/assets/GltfAnimationBridge.hpp"
#include "novacore/assets/GltfDocument.hpp"

#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <iterator>
#include <limits>
#include <sstream>

namespace {
namespace fs = std::filesystem;
namespace assets = novacore::assets;
namespace material_filter {
using std::abs;
using std::clamp;
using std::max;
using std::min;
using std::sqrt;
#include "../shaders/vulkan/material_filter.glsl"
} // namespace material_filter
int failures = 0;
void expect(bool condition, const char* message) {
    if (!condition) {
        ++failures;
        std::cerr << "[fail] " << message << '\n';
    }
}
std::vector<std::uint8_t> bytes(const fs::path& path) {
    std::ifstream stream(path, std::ios::binary);
    return {std::istreambuf_iterator<char>(stream), std::istreambuf_iterator<char>()};
}
void write(const fs::path& path, std::span<const std::uint8_t> data) {
    std::ofstream stream(path, std::ios::binary);
    stream.write(reinterpret_cast<const char*>(data.data()), static_cast<std::streamsize>(data.size()));
}
void append(std::vector<std::uint8_t>& target, const auto& value) {
    const auto* begin = reinterpret_cast<const std::uint8_t*>(&value);
    target.insert(target.end(), begin, begin + sizeof(value));
}
void replace(std::string& text, std::string_view from, std::string_view to) {
    const auto at = text.find(from);
    expect(at != std::string::npos, "fixture mutation locates its intended field");
    if (at != std::string::npos) {
        text.replace(at, from.size(), to);
    }
}
void writeJson(const fs::path& path, const std::string& json) { std::ofstream(path) << json; }

void testDecode(const std::vector<std::uint8_t>& png, const std::vector<std::uint8_t>& jpeg) {
    const auto decoded = assets::detail::decodeGltfImage(png, "image/png");
    const std::vector<std::uint8_t> expected{255, 0, 0, 255, 0, 255, 0, 128, 0, 0, 255, 64, 255, 255, 255, 0};
    expect(decoded.ok() && decoded.width == 2 && decoded.height == 2 && decoded.pixels == expected,
           "PNG RGBA colors, straight alpha and top-left row order survive without a gamma/flip/premultiply repair");
    const auto lossy = assets::detail::decodeGltfImage(jpeg, "image/jpeg");
    expect(lossy.ok() && lossy.width == 2 && lossy.height == 2, "JPEG uses the maintained decoder");
    if (lossy.ok()) {
        expect(std::abs(int(lossy.pixels[0]) - 80) <= 3 && std::abs(int(lossy.pixels[1]) - 120) <= 3 &&
                   std::abs(int(lossy.pixels[2]) - 160) <= 3 && lossy.pixels[3] == 255,
               "JPEG channels preserve authored values within compression tolerance");
    }
    expect(!assets::detail::decodeGltfImage(png, "image/jpeg").ok(), "MIME/signature mismatch is rejected");
    expect(!assets::detail::decodeGltfImage({}, "image/png").ok(), "empty image input is rejected");
    const std::array<std::uint8_t, 6> gif{'G', 'I', 'F', '8', '9', 'a'};
    expect(!assets::detail::decodeGltfImage(gif, "image/gif").ok(), "unsupported formats are explicitly rejected");
    auto oversized = png;
    oversized[16] = 0;
    oversized[17] = 0;
    oversized[18] = 64;
    oversized[19] = 0;
    expect(!assets::detail::decodeGltfImage(oversized, "image/png").ok(),
           "oversized dimensions are rejected before allocation");
    expect(!assets::detail::decodeGltfImage(std::span(png).first(16), "image/png").ok(),
           "truncated PNG cannot produce partial pixels");
}

void testMaterialUniformsAndBudget(const std::vector<std::uint8_t>& png) {
    namespace detail = novacore::render::detail;
    assets::GltfSamplerData sampler{};
    const auto defaultTier = novacore::render::RendererCreateInfo{}.materialAnisotropy;
    expect(defaultTier == 4 && detail::materialAnisotropyPolicy(true, 16.F, defaultTier).forSampler(sampler, 8) == 4.F &&
               detail::materialAnisotropyPolicy(true, 2.F, defaultTier).forSampler(sampler, 8) == 2.F,
           "trilinear material samplers still use the device limit up to 4x by default");
    for (const auto tier : {1U, 4U, 8U, 16U}) {
        const auto policy = detail::materialAnisotropyPolicy(true, 16.F, tier);
        expect(policy.supported == 16.F && policy.enabled == static_cast<float>(tier) &&
                   policy.forSampler(sampler, 8) == policy.enabled,
               "supported, enabled and trilinear filtering reflect the requested tier");
    }
    for (const auto tier : {0U, 2U, 9U, 17U, std::numeric_limits<std::uint32_t>::max()}) {
        expect(detail::materialAnisotropyPolicy(true, 16.F, tier).enabled == 4.F,
               "invalid requests use the established default");
    }
    for (const float limit : {-1.F, 0.F, 1.F, std::numeric_limits<float>::infinity(),
                              std::numeric_limits<float>::quiet_NaN()}) {
        const auto policy = detail::materialAnisotropyPolicy(true, limit, 16);
        expect(policy.supported == 1.F && policy.enabled == 1.F && policy.forSampler(sampler, 8) == 1.F,
               "invalid or absent device anisotropy stays disabled");
    }
    const auto unavailable = detail::materialAnisotropyPolicy(false, 16.F, 16);
    const auto high = detail::materialAnisotropyPolicy(true, 7.5F, 16);
    auto scaled = novacore::render::RendererCreateInfo{};
    const auto sharp = detail::materialAnisotropyPolicy(true, 16.F, 8);
    scaled.linearHdrScale = .8F;
    expect(sharp.colorMipBias(scaled) == 0.F, "SDR uses native texture footprints");
    scaled.linearHdr = true;
    expect(std::abs(sharp.colorMipBias(scaled) + .241446F) < .00001F &&
           unavailable.colorMipBias(scaled) == 0.F && high.colorMipBias(scaled) == 0.F,
           "subnative colour mip compensation requires actual 8x hardware filtering");
    scaled.linearHdrScale = .5F;
    expect(sharp.colorMipBias(scaled) == -.375F, "mip bias is bounded at the minimum render scale");
    for (float scale : {1.F, 2.F, std::numeric_limits<float>::quiet_NaN()}) {
        scaled.linearHdrScale = scale;
        expect(sharp.colorMipBias(scaled) == 0.F, "native and malformed scales leave material sampling unchanged");
    }
    expect(unavailable.supported == 1.F && unavailable.enabled == 1.F && high.enabled == 7.5F &&
               high.forSampler(sampler, 8) == 7.5F && high.forSampler(sampler, 1) == 1.F,
           "feature negotiation, fractional device limits and single-level images constrain filtering");
    sampler.magFilter = 9728;
    expect(high.forSampler(sampler, 8) == 1.0F,
           "intentional nearest magnification keeps nearest texels");
    sampler.magFilter = 9729;
    for (const int minFilter : {9728, 9729, 9984, 9985, 9986}) {
        sampler.minFilter = minFilter;
        expect(high.forSampler(sampler, 8) == 1.0F,
               "authored nearest or mipless minification is preserved");
    }

    std::vector<std::uint8_t> materialPixels{9, 12, 244, 67, 99, 0, 255, 2, 33, 128, 64, 181};
    novacore::render::detail::packMetallicRoughness(materialPixels);
    expect(materialPixels == std::vector<std::uint8_t>{12, 244, 0, 255, 128, 64},
           "RG storage preserves every roughness and metallic byte in texel order");
    expect(!novacore::render::RenderFrameInfo{}.materialTexturesEnabled, "material texture upload remains opt-in");
    assets::GltfMaterialData source{};
    source.baseColorTextureIndex = 0;
    source.baseColorTexCoord = 1;
    source.normalScale = 0.6F;
    source.emissiveFactor = {0.1F, 0.2F, 0.3F};
    source.emissiveStrength = 2;
    const auto uniforms = detail::materialTextureUniforms(source);
    expect(uniforms && uniforms->uvSets[0] == 1 && uniforms->uvSets[1] == 0 &&
               std::abs(uniforms->emissiveNormalScale[1] - 0.4F) < 0.00001F &&
               uniforms->emissiveNormalScale[3] == 0.6F && uniforms->mapEnabled[0] == 0,
           "GPU metadata preserves selected UV, emissive strength and normal scale without claiming a map is bound");
    source.alphaMode = "BLEND";
    expect(!detail::materialTextureUniforms(source), "BLEND requires explicit fallback in this opaque slice");
    source.textureTransforms[0].enabled = true;
    source.baseColorTexCoord = 7;
    const auto fallback = detail::materialFactorFallbackUniforms(source);
    expect(fallback.mapEnabled == std::array<float, 4>{} && fallback.uvSets == std::array<std::uint32_t, 4>{} &&
               std::abs(fallback.emissiveNormalScale[0] - .2F) < .00001F &&
               std::abs(fallback.emissiveNormalScale[1] - .4F) < .00001F &&
               std::abs(fallback.emissiveNormalScale[2] - .6F) < .00001F,
           "unsupported alpha/transform/UV retains factor emission in the actual fallback UBO with maps disabled");
    source.textureTransforms[0].enabled = false;
    source.baseColorTexCoord = 1;
    source.alphaMode = "MASK";
    expect(!detail::materialTextureUniforms(source), "MASK requires alpha-aware depth/caster follow-up");
    source.alphaMode = "OPAQUE";
    source.textureTransforms[0].enabled = true;
    expect(!detail::materialTextureUniforms(source), "retained texture transforms require explicit renderer fallback");
    source.textureTransforms[0].enabled = false;
    source.normalScale = std::numeric_limits<float>::infinity();
    expect(!detail::materialTextureUniforms(source), "invalid synthetic material data cannot enter a UBO");
    source.emissiveStrength = std::numeric_limits<float>::infinity();
    expect(detail::materialFactorFallbackUniforms(source).emissiveNormalScale[0] == 0,
           "fallback emission rejects non-finite factors instead of sending NaN/inf to the shader");
    source.emissiveStrength = -1;
    expect(detail::materialFactorFallbackUniforms(source).emissiveNormalScale[0] == 0,
           "fallback emission rejects negative strength");
    source.emissiveStrength = 2;
    source.emissiveFactor.x = -.1F;
    expect(detail::materialFactorFallbackUniforms(source).emissiveNormalScale[1] == 0,
           "fallback emission fails closed for a negative factor component");
    detail::MaterialImageBudget budget{100};
    expect(budget.reserve(60) && !budget.reserve(50) && budget.used == 60 && budget.rejected == 1,
           "image budget rejects an allocation before exceeding the real resident byte limit");
    expect(budget.release(60) && budget.used == 0 && budget.reserve(100),
           "failed upload/deferred retirement rollback makes reserved capacity available again");
    expect(!budget.release(101) && budget.used == 100, "invalid retirement cannot underflow the resident byte counter");
    expect(budget.release(100) && !budget.reserve(std::numeric_limits<std::uint64_t>::max()) && budget.used == 0,
           "allocation-size overflow is rejected without corrupting the budget");
    auto first = std::make_shared<const std::vector<std::uint8_t>>(png);
    auto second = std::make_shared<const std::vector<std::uint8_t>>(png);
    auto changed = png;
    changed.back() ^= 1;
    auto third = std::make_shared<const std::vector<std::uint8_t>>(changed);
    expect(first != second && detail::sameImageContent(first, second) &&
               detail::imageContentHash(*first) == detail::imageContentHash(*second) &&
               !detail::sameImageContent(first, third),
           "distinct body/arm payload objects deduplicate by actual content, with byte equality after the hash");
}

void testScalarStorage() {
    using namespace novacore::render::detail;
    using enum ScalarChannel;
    std::array<std::uint8_t, 12> flat{166,158,156,255, 166,158,156,255, 166,158,156,255};
    expect(uniformRgba(flat) && uniformRgba(std::span{flat}.first<4>()) &&
               !uniformRgba(std::span{flat}.first<7>()) && !uniformRgba({}),
           "only whole, nonempty RGBA texels qualify for a single-texel image");
    std::vector<std::uint8_t> constant(64 * 64 * 4, 192);
    expect(!collapseUniformMaterial(std::span{constant}.first<16>()) &&
               !collapseUniformMaterial(std::span{constant}.first<4096>()) && collapseUniformMaterial(constant),
           "preserve small mip chains and collapse large constant textures");
    constant.back() ^= 1;
    expect(!collapseUniformMaterial(constant), "retain a varying alpha in the final texel");
    for (auto& channel : flat) {
        channel ^= 1;
        expect(!uniformRgba(flat), "one bit at any position retains the complete texture");
        channel ^= 1;
    }
    // A black first texel cannot by itself distinguish a constant from a copy.
    std::vector<std::uint8_t> mono{0,0,0,255, 64,64,64,255, 255,255,255,255};
    const auto full = packScalarMaterial(mono, MaterialChannels::Rgba);
    expect(full && *full == ScalarMapping{Sample,Sample,Sample,One} &&
               mono == std::vector<std::uint8_t>{0,64,255}, "R8 reconstructs all RGBA channels of linear gray maps");
    std::vector<std::uint8_t> normal{127,127,255,0, 127,127,255,0};
    const auto fixed = packScalarMaterial(normal, MaterialChannels::Rgba);
    expect(fixed && *fixed == ScalarMapping{Sample,Sample,One,Zero} && normal.size() == 2,
           "constant endpoints retain alpha and blue without quantization");
    for (auto metal : {0, 255}) {
        const auto value = static_cast<std::uint8_t>(metal);
        std::vector<std::uint8_t> pixels{31,0,value,240, 33,211,value,17, 91,253,value,124};
        auto fullPixels = pixels;
        expect(!packScalarMaterial(fullPixels, MaterialChannels::Rgba) && fullPixels == pixels,
               "shared AO/red cannot be discarded by the full-channel path");
        const auto mr = packScalarMaterial(pixels, MaterialChannels::GreenBlue);
        expect(mr && *mr == ScalarMapping{Zero,Sample,metal ? One : Zero,One} &&
                   pixels == std::vector<std::uint8_t>{0,211,253}, "metallic endpoints reconstruct the RG path");
    }
    const auto unchanged = [](std::vector<std::uint8_t> pixels, MaterialChannels kind) {
        const auto original = pixels;
        return !packScalarMaterial(pixels, kind) && pixels == original;
    };
    expect(unchanged({}, MaterialChannels::GreenBlue) && unchanged({1,1,1}, MaterialChannels::Rgba) &&
               unchanged({0,0,0,255, 6,6,6,254}, MaterialChannels::Rgba) &&
               unchanged({0,0,0,255, 6,5,6,255}, MaterialChannels::Rgba) &&
               unchanged({0,21,0,0, 0,38,1,0}, MaterialChannels::GreenBlue) &&
               unchanged({0,21,17,0, 0,38,17,0}, MaterialChannels::GreenBlue),
           "truncation, one-byte deviations and nonendpoint constants preserve the source for fallback");
}

void testLinearRgStorage() {
    using novacore::render::detail::packLinearMaterialRg;
    using Bytes = std::vector<std::uint8_t>;
    const Bytes orm{31,0,0,255, 33,211,0,255, 91,253,0,255};
    for (const std::uint8_t blue : {0, 255}) {
        for (const std::uint8_t alpha : {0, 255}) {
            auto image = orm;
            for (std::size_t texel = 0; texel < image.size(); texel += 4) {
                image[texel + 2] = blue;
                image[texel + 3] = alpha;
            }
            const auto endpoints = packLinearMaterialRg(image);
            expect(endpoints && endpoints->blueOne == (blue != 0) && endpoints->alphaOne == (alpha != 0) &&
                       image == Bytes{31,0,33,211,91,253},
                   "RG8 stores independent material channels and reconstructs both fixed endpoints");
        }
    }
    const auto unchanged = [](Bytes image) {
        const auto original = image;
        return !packLinearMaterialRg(image) && image == original;
    };
    expect(unchanged({}) && unchanged({1,2,0}) && unchanged({1,2,1,255}) &&
               unchanged({1,2,0,254}), "malformed and nonendpoint RGBA sources remain untouched");
    for (const auto offset : {orm.size() - 2, orm.size() - 1}) {
        auto image = orm;
        image[offset] ^= 0xFF;
        expect(unchanged(image), "an endpoint change in the last texel retains RGBA storage");
    }
}

void testBaseMip() {
    using novacore::render::detail::reduceMaterialBaseMip;
    using Bytes = std::vector<std::uint8_t>;
    const Bytes checker{0, 0, 0, 255, 255, 0, 1, 0,
                        255, 0, 1, 0, 0, 255, 0, 255};
    for (bool srgb : {false, true}) {
        Bytes image = checker;
        std::uint32_t width = 2, height = 2;
        expect(reduceMaterialBaseMip(image, width, height, srgb) && width == 1 && height == 1 &&
                   image == (srgb ? Bytes{188, 137, 1, 128} : Bytes{128, 64, 1, 128}),
               "base mip averages RGB in linear light and alpha independently, rounding half steps up");
    }

    Bytes rows;
    for (std::uint8_t i = 0; i < 24; ++i) rows.insert(rows.end(), {i, 42, 0, 255});
    std::uint32_t width = 6, height = 4;
    expect(reduceMaterialBaseMip(rows, width, height, false) && width == 3 && height == 2 &&
               rows == Bytes{4,42,0,255, 6,42,0,255, 8,42,0,255, 16,42,0,255, 18,42,0,255, 20,42,0,255},
           "in-place reduction preserves row order and stride across a rectangular image");

    for (unsigned i = 0; i < 256; ++i) {
        const auto value = static_cast<std::uint8_t>(i);
        Bytes image(16, value);
        width = height = 2;
        expect(reduceMaterialBaseMip(image, width, height, true) && image == Bytes(4, value),
               "all uniform sRGB code values survive reduction");
    }
    const auto reject = [](std::uint32_t w, std::uint32_t h, Bytes image) {
        const auto before = image;
        auto x = w, y = h;
        expect(!reduceMaterialBaseMip(image, x, y, true) && image == before && x == w && y == h,
               "unsuitable image leaves dimensions and pixels unchanged");
    };
    reject(0, 2, {});
    reject(2, 0, {});
    reject(1, 4, checker);
    reject(2, 3, Bytes(24));
    reject(2, 2, Bytes(15));
    reject(2, 2, Bytes(17));
    reject(2, 2, {});
    reject(1U << 31, 1U << 31, {}); // RGBA byte count would wrap to zero.
}

void testMaterialFiltering() {
    using namespace material_filter;
    constexpr float roughness = 0.20F;
    const float authoredLobe = materialGgxAlphaSquared(roughness, 0.0F);
    expect(std::abs(authoredLobe - .0016F) < 0.000001F,
           "GGX receives the fourth power of authored perceptual roughness");
    expect(materialEffectiveRoughness(roughness, 0.0F, authoredLobe) == roughness &&
               std::abs(materialEffectiveRoughness(roughness, .0609F,
                   materialGgxAlphaSquared(roughness, .0609F)) - .5F) < .000001F &&
               materialEffectiveRoughness(1.0F, .125F, materialGgxAlphaSquared(1.0F, .125F)) == 1.0F,
           "inspection and environment use perceptual roughness after GGX variance and saturation");
    expect(materialNormalMapVariance(1.0F, 1.0F) == 0.0F &&
               materialNormalMapVariance(.975F, 1.0F) == 0.0F &&
               materialNormalMapVariance(.55F, 0.0F) == 0.0F,
           "unit, quantized flat and disabled normal maps leave authored roughness intact");
    const float subtle = materialNormalMapVariance(.80F, 1.0F);
    const float mixed = materialNormalMapVariance(.55F, 1.0F);
    expect(subtle > 0.0F && mixed > subtle && materialGgxAlphaSquared(roughness, mixed) > authoredLobe,
           "greater subpixel normal variation broadens the GGX specular distribution");
    expect(materialNormalMapVariance(.55F, 2.0F) >= mixed &&
               materialNormalMapVariance(.55F, -1.0F) == mixed &&
               materialNormalMapVariance(.0F, 1000.0F) <= .125F &&
               materialGgxAlphaSquared(1.0F, mixed) == 1.0F,
           "normal strength and roughness filtering remain bounded");

    const float partialDetail = materialFallbackDetailWeight(.24F);
    expect(materialFallbackDetailWeight(.08F) == 1.0F && partialDetail > 0.0F && partialDetail < 1.0F &&
               materialFallbackDetailWeight(.40F) == 0.0F,
           "fallback detail preserves the near pattern and vanishes smoothly at small screen sizes");
    expect(materialHorizonVisibility(1.0F) == 1.0F && materialHorizonVisibility(0.0F) == 1.0F &&
               materialHorizonVisibility(-.5F) == .25F && materialHorizonVisibility(-1.0F) == 0.0F,
           "specular sky is retained above the mesh horizon and attenuated into the surface");
    expect(materialHorizonVisibility(-1.001F) == 0.0F && materialHorizonVisibility(1.001F) == 1.0F,
           "horizon visibility stays bounded at floating-point endpoints");
    for (const float cosine : {0.0F, .001F, .25F, .75F, 1.0F}) {
        expect(std::abs(materialSchlickWeight(cosine) - std::pow(1.0F - cosine, 5.0F)) < .000001F,
               "fixed Schlick multiplications match the BRDF reference exponent");
    }
}

void testOcclusionTexturePlanning() {
    using namespace novacore::render::detail;
    assets::GltfMeshData mesh{};
    mesh.images.resize(2);
    mesh.samplers.resize(3);
    mesh.samplers[0].minFilter = 9729; // Non-mipmapped metallic/roughness sampler.
    mesh.samplers[1] = mesh.samplers[0]; // Equivalent settings in another glTF object.
    mesh.samplers[2].minFilter = 9987;
    mesh.textures.resize(4);
    mesh.textures[0] = {0, 0};
    mesh.textures[1] = {0, 1};
    mesh.textures[2] = {0, 2};
    mesh.textures[3] = {1, 2};
    mesh.materials.resize(2);
    mesh.materials[0].metallicRoughnessTextureIndex = 0;
    auto& material = mesh.materials[1];
    material = mesh.materials[0];
    expect(!materialImageRequirements(mesh, {true, true})[0].preserveRed,
           "MR-only images keep the two-channel storage path");

    material.occlusionTextureIndex = 1;
    const auto shared = materialOcclusionPlan(mesh, material);
    expect(shared && shared->mode == MaterialOcclusionMode::SharedSample && shared->texture.imageIndex == 0 &&
               materialImageRequirements(mesh, {true, true})[0].preserveRed,
           "equal image/UV/sampler use one RGB-preserving texture sample even when texture indices differ");
    expect(!materialImageRequirements(mesh, {true, false})[0].preserveRed,
           "an unused material's AO does not promote live MR images");

    material.occlusionTexCoord = 1;
    const auto separateUv = materialOcclusionPlan(mesh, material);
    expect(separateUv && separateUv->mode == MaterialOcclusionMode::SeparateSample &&
               separateUv->texture.imageIndex == 0,
           "different AO UVs sample the same image separately");
    material.occlusionTexCoord = 0;
    material.occlusionTextureIndex = 2;
    const auto separateSampler = materialOcclusionPlan(mesh, material);
    const auto sharedImageMips = materialImageRequirements(mesh, {true, true});
    expect(separateSampler && separateSampler->mode == MaterialOcclusionMode::SeparateSample &&
               sharedImageMips[0].preserveRed && sharedImageMips[0].needsMipChain,
           "different AO samplers share the full mip chain instead of duplicating the linear image");

    for (bool samplerMips : {false, true}) {
        const auto request = sharedImageMips[0].mipRequest(samplerMips, true);
        expect(request.generateChain && !request.allowReduction && !request.accepts(true, true) &&
                   !request.accepts(false, false) && request.accepts(true, false),
               "mixed MR and AO samplers share an original base and reject reduced cache hits in either order");
    }
    const auto unshared = sharedImageMips[0].mipRequest(true, false);
    expect(unshared.allowReduction && unshared.accepts(true, true) && !unshared.accepts(false, false),
           "a mipmapped color texture remains independent of the shared linear image");
    expect(!sharedImageMips[0].mipRequest(false, false).accepts(true, true),
           "non-mipmapped color lookups cannot reuse a reduced cache entry");

    material.occlusionTextureIndex = 3;
    const auto separateImage = materialOcclusionPlan(mesh, material);
    const auto splitUse = materialImageRequirements(mesh, {true, true});
    expect(separateImage && separateImage->mode == MaterialOcclusionMode::SeparateSample &&
               separateImage->texture.imageIndex == 1 && !splitUse[0].preserveRed && splitUse[1].preserveRed,
           "a separate AO image leaves unrelated MR images compact");
    material.occlusionStrength = 0;
    const auto neutral = materialOcclusionPlan(mesh, material);
    expect(neutral && neutral->mode == MaterialOcclusionMode::Disabled,
           "zero AO strength uses neutral indirect lighting without an AO texture fetch");
    material.occlusionStrength = 1;
    material.textureTransforms[materialOcclusionSlot].enabled = true;
    expect(!materialOcclusionPlan(mesh, material) && materialTextureUniforms(material).has_value(),
           "unsupported AO transforms disable AO independently of the other textures");
}

void testMaterialAllocationLifetime() {
    using novacore::render::detail::materialImageLimit;
    constexpr std::uint64_t mib = 1024ULL * 1024;
    constexpr auto maximumRequest = std::uint64_t{UINT32_MAX} * mib;
    static_assert(materialImageLimit(1024 * mib, 0) == 256 * mib);
    static_assert(materialImageLimit(2048 * mib, 0) == 512 * mib);
    static_assert(materialImageLimit(4096 * mib, 0) == 1024 * mib);
    static_assert(materialImageLimit(6144 * mib, 0) == 2048 * mib);
    static_assert(materialImageLimit(8192 * mib, 0) == 3072 * mib);
    static_assert(materialImageLimit(16384 * mib, 0) == 6144 * mib);
    static_assert(materialImageLimit(1024 * mib, maximumRequest) == 256 * mib);
    static_assert(materialImageLimit(3072 * mib, maximumRequest) == 1536 * mib);
    static_assert(materialImageLimit(4096 * mib, maximumRequest) == 2560 * mib);
    static_assert(materialImageLimit(8192 * mib, maximumRequest) == 5120 * mib);
    static_assert(materialImageLimit(32768 * mib, 16384 * mib) == 16384 * mib);
    static_assert(materialImageLimit(32768 * mib, maximumRequest) == 20480 * mib);
    static_assert(materialImageLimit(8192 * mib, 256 * mib) == 256 * mib);
    static_assert(materialImageLimit(8192 * mib, 1024 * mib) == 1024 * mib);
    static_assert(materialImageLimit(8192 * mib, 768 * mib) == 768 * mib);
    static_assert(materialImageLimit(8192 * mib, 1536 * mib) == 1536 * mib);
    static_assert(materialImageLimit(8192 * mib, UINT64_MAX) == 5120 * mib);
    static_assert(materialImageLimit(UINT64_MAX, maximumRequest) == UINT64_MAX - UINT64_MAX / 4 - UINT64_MAX / 8);
    static_assert(materialImageLimit(UINT64_MAX, 0) == UINT64_MAX / 4 + UINT64_MAX / 8);
    static_assert(materialImageLimit(0, maximumRequest) == 0);
    static_assert(materialImageLimit(0, 1) == 0);
    using novacore::render::detail::MaterialImageAllocation;
    using novacore::render::detail::MaterialImageBudget;
    constexpr auto reduce = [](std::uint64_t cap, std::uint64_t free, std::uint32_t edge, bool mips = true) {
        return MaterialImageBudget{cap, cap - free}.preferLowerBaseMip(edge, edge, mips);
    };
    // Standard/large tiers retain full quality until half the small-tier
    // headroom. Exhaustion and images without a usable lower mip stay explicit.
    static_assert(!reduce(1024 * mib, 1, 2048));
    static_assert(!reduce(1024 * mib, mib - 1, 2048));
    static_assert(!reduce(1024 * mib, 128 * mib, 2048));
    static_assert(reduce(1024 * mib, 128 * mib - 1, 2048));
    static_assert(!reduce(1536 * mib, 32 * mib, 1024));
    static_assert(reduce(1536 * mib, 32 * mib - 1, 1024));
    static_assert(!reduce(2048 * mib, 128 * mib, 4096));
    static_assert(reduce(2048 * mib, 127 * mib, 4096));
    static_assert(!reduce(1024 * mib, 64 * mib, 2048, false));
    static_assert(!reduce(1024 * mib, 64 * mib, 2049));
    static_assert(!reduce(1024 * mib, 4 * mib, 512));
    static_assert(!MaterialImageBudget{1024 * mib, 1023 * mib}.preferLowerBaseMip(UINT32_MAX-1, UINT32_MAX-1, true));
    constexpr auto dense = [](std::uint64_t cap, std::uint64_t used, std::size_t images) {
        MaterialImageBudget budget{cap, used};
        budget.cachedImages = images;
        return budget;
    };
    constexpr auto crowded = dense(512 * mib, 192 * mib, 64);
    static_assert(crowded.preferLowerBaseMip(1024, 1024, true));
    static_assert(crowded.preferLowerBaseMip(2048, 2048, true));
    static_assert(!crowded.preferLowerBaseMip(1024, 1024, false));
    static_assert(!crowded.preferLowerBaseMip(1024, 1023, true));
    static_assert(!crowded.preferLowerBaseMip(512, 512, true));
    static_assert(!dense(512 * mib, 192 * mib - 1, 64).preferLowerBaseMip(1024, 1024, true));
    static_assert(!dense(512 * mib, 192 * mib, 63).preferLowerBaseMip(1024, 1024, true));
    static_assert(!dense(768 * mib, 400 * mib, 100).preferLowerBaseMip(2048, 2048, true));
    static_assert(!dense(512 * mib, 512 * mib - 1, 100).preferLowerBaseMip(2048, 2048, true));
    constexpr auto streaming = dense(1024 * mib, 128 * mib, 9);
    constexpr auto eco = dense(512 * mib, 0, 0);
    constexpr auto low = dense(256 * mib, 0, 0);
    static_assert(eco.streamBaseMip(2048, 2048, true, false) == 2);
    static_assert(eco.streamBaseMip(2048, 2048, true, true) == 1);
    static_assert(eco.streamBaseMip(1024, 1024, true, true) == 0);
    static_assert(eco.streamBaseMip(512, 512, true, false) == 0);
    static_assert(low.streamBaseMip(1024, 1024, true, false) == 2);
    static_assert(low.streamBaseMip(1024, 1024, true, true) == 1);
    static_assert(low.streamBaseMip(1026, 1024, true, false) == 1);
    static_assert(low.streamBaseMip(2048, 2048, false, false) == 0);
    static_assert(low.streamBaseMip(2047, 2048, true, false) == 0);
    // Stream into a live scene, retaining existing camera and sky images.
    constexpr auto tight = dense(768 * mib, 640 * mib, 32);
    constexpr auto tighter = dense(512 * mib, 448 * mib, 32);
    constexpr auto last = dense(256 * mib, 224 * mib, 32);
    static_assert(tight.streamBaseMip(2048, 2048, true, false) == 2);
    static_assert(tighter.streamBaseMip(2048, 2048, true, false) == 3);
    static_assert(last.streamBaseMip(2048, 2048, true, false) == 4);
    static_assert(last.streamBaseMip(2048, 2048, true, true) == 3);
    static_assert(last.streamBaseMip(2048, 2048, false, false) == 0);
    static_assert(last.streamBaseMip(2046, 2048, true, false) == 1);
    static_assert(last.streamBaseMip(128, 128, true, false) == 0);
    static_assert(last.streamBaseMip(8192, 8192, true, false) == 4);
    static_assert(dense(256 * mib, 256 * mib, 99).streamBaseMip(2048, 2048, true, false) == 0);
    static_assert(dense(2048 * mib, 2016 * mib, 99).streamBaseMip(2048, 2048, true, false) == 1);
    static_assert(streaming.streamBaseMip(2048, 2048, true, true) == 0);
    static_assert(streaming.streamBaseMip(2048, 2048, true, false) == 1);
    static_assert(streaming.streamLowerBaseMip(2048, 2048, true, false));
    static_assert(!streaming.streamLowerBaseMip(2048, 2048, true, true));
    static_assert(!streaming.streamLowerBaseMip(1024, 1024, true, false));
    constexpr auto occupied = dense(1024 * mib, 448 * mib, 32);
    static_assert(!dense(1024*mib, 448*mib - 1, 32).streamLowerBaseMip(1024, 1024, true, false));
    static_assert(!dense(1024*mib, 448*mib, 31).streamLowerBaseMip(1024, 1024, true, false));
    static_assert(occupied.streamLowerBaseMip(1024, 1024, true, false));
    static_assert(!occupied.streamLowerBaseMip(1024, 1024, true, true));
    static_assert(!occupied.streamLowerBaseMip(2048, 2048, false, false));
    static_assert(!occupied.streamLowerBaseMip(2047, 2048, true, false));
    static_assert(!occupied.streamLowerBaseMip(512, 512, true, false));
    static_assert(!dense(2048*mib, 1650*mib, 256).streamLowerBaseMip(2048, 2048, true, false));
    static_assert(!reduce(512 * mib, 256 * mib, 2048));
    static_assert(reduce(512 * mib, 256 * mib - 1, 2048));
    static_assert(!reduce(768 * mib, 64 * mib, 1024));
    static_assert(reduce(768 * mib, 64 * mib - 1, 1024));
    static_assert(!reduce(512 * mib, 1, 512));
    static_assert(!reduce(512 * mib, 1, 2048, false));
    static_assert(!reduce(512 * mib, 1, 2049));
    static_assert(!reduce(512 * mib, 0, 2048));
    static_assert(!MaterialImageBudget{256, 257}.preferLowerBaseMip(2048, 2048, true));
    static_assert(!MaterialImageBudget{512 * mib, 0}.preferLowerBaseMip(UINT32_MAX-1, UINT32_MAX-1, true));

    auto budget = std::make_shared<MaterialImageBudget>(MaterialImageBudget{100});
    {
        MaterialImageAllocation fallback;
        MaterialImageAllocation environment;
        expect(fallback.reserve(budget, 8) && environment.reserve(budget, 12) && budget->cachedImages == 0,
               "fallback and IBL allocation consume bytes without becoming cached glTF images");
        {
            MaterialImageAllocation pending;
            expect(pending.reserve(budget, 60) && budget->used == 80 && budget->cachedImages == 0,
                   "incomplete uploads retain their byte reservation only");
        }
        expect(budget->used == 20 && budget->cachedImages == 0,
               "aborted uploads recover capacity without adding a cached image");
        auto imported = std::make_shared<MaterialImageAllocation>();
        if (!imported->reserve(budget, 75)) {
            expect(false, "material upload fits in the restored capacity");
            return;
        }
        imported->markCached(true);
        expect(imported->reduced(), "a coarser base cannot serve full-resolution non-mip samplers");
        auto duplicate = imported;
        auto retiredMeshImage = imported;
        imported.reset();
        expect(budget->cachedImages == 1 && budget->reducedImages == 1 && budget->used == 95,
               "multiple descriptors sharing one image reserve and count it only once");
        {
            MaterialImageAllocation rejected;
            expect(!rejected.reserve(budget, 6) && budget->rejected == 1,
                   "budget rejection leaves image count and byte usage intact");
        }
        duplicate.reset();
        expect(budget->cachedImages == 1 && budget->reducedImages == 1 && budget->used == 95,
               "the deferred mesh continues to own its shared cached image");
        retiredMeshImage.reset();
        expect(budget->cachedImages == 0 && budget->reducedImages == 0 && budget->used == 20,
               "retiring the last shared owner releases just its cached image");
    }
    expect(budget->cachedImages == 0 && budget->used == 0, "destroying the last owners releases counts and bytes");
}

std::string fixture(std::string_view image, std::size_t binarySize, std::size_t pngSize, bool externalBuffer = true) {
    std::ostringstream out;
    out << R"({"asset":{"version":"2.0"},"buffers":[{"byteLength":)" << binarySize;
    if (externalBuffer) {
        out << R"(,"uri":"geometry.bin")";
    }
    out << R"(}],"bufferViews":[{"buffer":0,"byteOffset":0,"byteLength":36},
      {"buffer":0,"byteOffset":36,"byteLength":24},
      {"buffer":0,"byteOffset":60,"byteLength":12},
      {"buffer":0,"byteOffset":72,"byteLength":6},
      {"buffer":0,"byteOffset":80,"byteLength":)"
        << pngSize << R"(}],
      "accessors":[{"bufferView":0,"componentType":5126,"count":3,"type":"VEC3"},
      {"bufferView":1,"componentType":5126,"count":3,"type":"VEC2"},
      {"bufferView":2,"componentType":5123,"normalized":true,"count":3,"type":"VEC2"},
      {"bufferView":3,"componentType":5123,"count":3,"type":"SCALAR"}],
      "meshes":[{"primitives":[{"attributes":{"POSITION":0,"TEXCOORD_0":1,"TEXCOORD_1":2},"indices":3,"material":0}]}],
      "images":[)"
        << image << R"(],"textures":[{"source":0,"sampler":0}],
      "samplers":[{"magFilter":9728,"minFilter":9987,"wrapS":33071,"wrapT":33648}],
      "materials":[{"pbrMetallicRoughness":{"baseColorTexture":{"index":0,"texCoord":1},
      "metallicRoughnessTexture":{"index":0,"texCoord":0}},
      "normalTexture":{"index":0,"texCoord":1,"scale":0.6},"emissiveTexture":{"index":0,"texCoord":1},
      "extensions":{"KHR_materials_emissive_strength":{"emissiveStrength":2}},"alphaMode":"OPAQUE"}]})";
    return out.str();
}

void testImport(const fs::path& directory, const std::vector<std::uint8_t>& png) {
    std::vector<std::uint8_t> binary;
    for (const float value :
         std::array{0.F, 0.F, 0.F, 1.F, 0.F, 0.F, 0.F, 1.F, 0.F, .125F, .25F, .75F, .125F, .25F, .875F}) {
        append(binary, value);
    }
    for (const std::uint16_t value : {0, 0, 65535, 0, 0, 65535, 0, 1, 2}) {
        append(binary, value);
    }
    binary.resize(80);
    binary.insert(binary.end(), png.begin(), png.end());
    write(directory / "geometry.bin", binary);
    write(directory / "checker.png", png);
    auto json = fixture(R"({"uri":"checker.png","mimeType":"image/png"})", binary.size(), png.size());
    const auto path = directory / "fixture.gltf";
    writeJson(path, json);
    assets::GltfMeshData mesh;
    auto result = assets::loadGltfMeshData(path, mesh);
    if (!result.ok()) {
        for (const auto& error : result.errors) {
            std::cerr << error << '\n';
        }
    }
    expect(result.ok(), "external PNG and normalized UV1 form a complete valid glTF material fixture");
    if (result.ok()) {
        expect(mesh.images.size() == 1 && mesh.images[0].encodedBytes && *mesh.images[0].encodedBytes == png,
               "external encoded image survives the generic CPU asset boundary without decoding");
        expect(mesh.textures[0].imageIndex == 0 && mesh.textures[0].samplerIndex == 0 &&
                   mesh.samplers[0].wrapS == 33071 && mesh.samplers[0].wrapT == 33648 &&
                   mesh.samplers[0].minFilter == 9987,
               "image/texture/sampler linkage and authored filter/wrap are retained");
        const auto& material = mesh.materials[0];
        expect(material.baseColorTexCoord == 1 && material.metallicRoughnessTexCoord == 0 &&
                   material.normalTexCoord == 1 && material.emissiveTexCoord == 1 &&
                   std::abs(material.normalScale - .6F) < .00001F && material.emissiveStrength == 2,
               "independent texture UV selection, normal scale and emissive strength survive import");
        expect(material.occlusionTextureIndex == -1 && material.occlusionStrength == 1.0F,
               "absent AO is untextured and keeps the glTF strength default");
        const auto& primitive = mesh.primitives[0];
        expect(primitive.texcoords[1].x == .75F && primitive.texcoords1[1].x == 1 && primitive.texcoords1[1].y == 0,
               "UV1 is distinct from UV0 and normalized integer values decode correctly");
        auto subset = mesh;
        subset.primitives[0].positions[0].x += 1;
        expect(subset.images[0].encodedBytes == mesh.images[0].encodedBytes &&
                   subset.primitives[0].texcoords1.size() == 3,
               "mesh subsets share immutable image payloads and retain the secondary UV set");
        auto skinSource = mesh;
        auto& skinPrimitive = skinSource.primitives[0];
        skinPrimitive.skinIndex = 0;
        skinPrimitive.normals.assign(3, {0, 0, 1});
        skinPrimitive.joints.assign(3, {0, 0, 0, 0});
        skinPrimitive.weights.assign(3, {1, 0, 0, 0});
        assets::GltfAnimationAsset animation{};
        animation.skeleton.joints.push_back({"root", -1, {}});
        animation.inverseBindMatrices.push_back({});
        novacore::animation::GlobalPose pose{{novacore::animation::Mat4{}}};
        assets::GltfMeshData animated;
        expect(assets::skinGltfMesh(skinSource, animation, pose, animated).ok() && animated.images.size() == 1 &&
                   animated.images[0].encodedBytes == mesh.images[0].encodedBytes,
               "initial real CPU skinning shares encoded image data with the source");
        pose.joints[0].at(0, 3) = 2;
        expect(assets::skinGltfMesh(skinSource, animation, pose, animated).ok() && animated.primitives.size() == 1 &&
                   animated.images.size() == 1 && animated.primitives[0].positions[0].x == 2 &&
                   animated.primitives[0].texcoords1[1].x == 1 &&
                   animated.images[0].encodedBytes == mesh.images[0].encodedBytes && animated.textures.size() == 1,
               "reused animated vertex output retains immutable image/sampler/UV1 metadata across frames");
    }

    const auto importFails = [&](std::string changed, const char* message) {
        writeJson(path, changed);
        assets::GltfMeshData invalid;
        expect(!assets::loadGltfMeshData(path, invalid).ok(), message);
    };
    auto changed = json;
    replace(changed, "\"texCoord\":1", "\"texCoord\":2");
    importFails(changed, "unsupported requested UV set is rejected explicitly");
    changed = json;
    replace(changed, "\"index\":0", "\"index\":9");
    importFails(changed, "dangling material texture reference is rejected");
    changed = json;
    replace(changed, "\"wrapS\":33071", "\"wrapS\":7");
    importFails(changed, "unsupported sampler values are rejected instead of silently changed");
    changed = json;
    replace(changed, "\"source\":0", "\"source\":9");
    importFails(changed, "a dangling texture image cannot pass the CPU asset boundary");
    auto withOcclusion = json;
    replace(withOcclusion, "\"normalTexture\":", R"("occlusionTexture":{"index":0,"texCoord":1,"strength":0.65},"normalTexture":)");
    writeJson(path, withOcclusion);
    expect(assets::loadGltfMeshData(path, mesh).ok() && mesh.materials[0].occlusionTextureIndex == 0 &&
               mesh.materials[0].occlusionTexCoord == 1 && std::abs(mesh.materials[0].occlusionStrength - .65F) < .00001F,
           "occlusion texture index, independent UV and non-default strength survive import");
    changed = withOcclusion;
    replace(changed, "\"strength\":0.65", "\"strength\":1.01");
    importFails(changed, "occlusion strength greater than one is rejected");
    changed = withOcclusion;
    replace(changed, "\"strength\":0.65", "\"strength\":-0.1");
    importFails(changed, "negative occlusion strength is rejected");
    changed = withOcclusion;
    replace(changed, "\"occlusionTexture\":{\"index\":0", "\"occlusionTexture\":{\"index\":9");
    importFails(changed, "a dangling occlusion texture is rejected");
    changed = json;
    replace(changed, "\"componentType\":5123,\"normalized\":true,\"count\":3,\"type\":\"VEC2\"",
            "\"componentType\":5123,\"normalized\":true,\"count\":2,\"type\":\"VEC2\"");
    importFails(changed, "UV1 vertex-count mismatch is rejected before upload");
    changed = json;
    replace(changed, "\"texCoord\":1",
            "\"texCoord\":1,\"extensions\":{\"KHR_texture_transform\":{\"rotation\":1,\"offset\":[0.2,0.3],\"scale\":["
            "2,3],\"texCoord\":0}}");
    writeJson(path, changed);
    expect(assets::loadGltfMeshData(path, mesh).ok() && mesh.materials[0].textureTransforms[0].enabled &&
               mesh.materials[0].textureTransforms[0].rotation == 1 &&
               mesh.materials[0].textureTransforms[0].offset.x == .2F &&
               mesh.materials[0].textureTransforms[0].scale.y == 3 &&
               mesh.materials[0].textureTransforms[0].texCoord == 0 &&
               !novacore::render::detail::materialTextureUniforms(mesh.materials[0]),
           "optional texture transforms survive CPU import with exact metadata and explicit renderer fallback");
    changed = json;
    replace(changed, R"("materials":[)", R"("materials":[
      {"pbrMetallicRoughness":{
        "baseColorTexture":{"extensions":{"KHR_texture_transform":{"unknown":{"nested":""}}}},
        "metallicRoughnessTexture":{"extensions":{"KHR_texture_transform":{}}}},
       "normalTexture":{"extensions":{"KHR_texture_transform":{"offset":[0.25,0.5]}}},
       "emissiveTexture":{"extensions":{"KHR_texture_transform_extra":{"rotation":1}}},
       "occlusionTexture":{"extensions.KHR_texture_transform":{"extra":0}}},
      {"pbrMetallicRoughness":{
        "baseColorTexture":{"extensions":{"KHR_texture_transform":null}},
        "metallicRoughnessTexture":{"extensions":{"KHR_texture_transform":{"scale":[2,3]}}}},
       "normalTexture":{"extras":{"extensions":{"KHR_texture_transform":{"rotation":1}}}},
       "emissiveTexture":{"extensions":{"KHR_texture_transform":{"texCoord":1}}},
       "occlusionTextureExtra":{"extensions":{"KHR_texture_transform":{"rotation":1}}}},
    )");
    writeJson(path, changed);
    const auto transformsResult = assets::loadGltfMeshData(path, mesh);
    expect(transformsResult.ok() && mesh.materials.size() == 3, "import the transform-prefix fixture");
    if (transformsResult.ok() && mesh.materials.size() == 3) {
        constexpr std::array firstMaterial{true, false, true, false, true};
        for (std::size_t slot = 0; slot < firstMaterial.size(); ++slot) {
            expect(mesh.materials[0].textureTransforms[slot].enabled == firstMaterial[slot] &&
                       mesh.materials[1].textureTransforms[slot].enabled != firstMaterial[slot] &&
                       !mesh.materials[2].textureTransforms[slot].enabled,
                   "only descendants of a material's exact texture transform path enable its slot");
        }
        expect(mesh.materials[0].textureTransforms[2].offset.y == 0.5F &&
                   mesh.materials[1].textureTransforms[1].scale.y == 3.0F &&
                   mesh.materials[1].textureTransforms[3].texCoord == 1,
               "transform properties stay with their original material and texture slot");
    }
    changed = json;
    replace(changed, "\"alphaMode\":\"OPAQUE\"", "\"alphaMode\":\"BLEND\"");
    writeJson(path, changed);
    expect(assets::loadGltfMeshData(path, mesh).ok() && mesh.materials[0].alphaMode == "BLEND",
           "BLEND metadata is retained for explicit renderer fallback rather than renamed opaque");

    write(directory / "checker space.png", png);
    changed = json;
    replace(changed, "checker.png", "checker%20space.png");
    writeJson(path, changed);
    expect(assets::loadGltfMeshData(path, mesh).ok() && *mesh.images[0].encodedBytes == png,
           "external image URIs use the existing percent-decoded file path contract");
    changed = json;
    replace(changed, "checker.png", "checker%GG.png");
    importFails(changed, "malformed external image URI escapes report an import error");

    constexpr auto dataImage =
        R"({"uri":"data:image/png;base64,iVBORw0KGgoAAAANSUhEUgAAAAIAAAACCAYAAABytg0kAAAAGUlEQVR4nAXBAQEAAAjDIKI9ms0niOTQKg9AGAe6dfu8vgAAAABJRU5ErkJggg=="})";
    writeJson(path, fixture(dataImage, binary.size(), png.size()));
    expect(assets::loadGltfMeshData(path, mesh).ok() && mesh.images[0].mimeType == "image/png" &&
               *mesh.images[0].encodedBytes == png,
           "data URI images retain their exact PNG payload and inferred MIME");

    auto glbJson = fixture(R"({"bufferView":4,"mimeType":"image/png"})", binary.size(), png.size(), false);
    replace(glbJson, "\"meshes\":", R"("nodes":[{"mesh":0,"translation":[2,0,0]},{"mesh":0,"translation":[-3,0,0]},
      {"children":[0,1],"translation":[5,0,0]}],"scenes":[{"nodes":[2]}],"scene":0,"meshes":)");
    while (glbJson.size() % 4) {
        glbJson += ' ';
    }
    while (binary.size() % 4) {
        binary.push_back(0);
    }
    const auto makeGlb = [&](std::size_t firstBinSize) {
        const bool split = firstBinSize != binary.size();
        std::vector<std::uint8_t> glb;
        const auto size = static_cast<std::uint32_t>(28 + glbJson.size() + binary.size() + (split ? 8 : 0));
        for (const std::uint32_t value : {0x46546c67U, 2U, size, static_cast<std::uint32_t>(glbJson.size()), 0x4e4f534aU}) {
            append(glb, value);
        }
        glb.insert(glb.end(), glbJson.begin(), glbJson.end());
        const auto appendBin = [&](std::span<const std::uint8_t> chunk) {
            append(glb, static_cast<std::uint32_t>(chunk.size()));
            append(glb, 0x004e4942U);
            glb.insert(glb.end(), chunk.begin(), chunk.end());
        };
        appendBin(std::span(binary).first(firstBinSize));
        if (split) appendBin(std::span(binary).subspan(firstBinSize));
        return glb;
    };
    const auto glbPath = directory / "fixture.glb";
    write(glbPath, makeGlb(binary.size()));
    expect(assets::loadGltfMeshData(glbPath, mesh).ok() && mesh.images.size() == 1 &&
               mesh.images[0].bufferViewIndex == 4 && mesh.images[0].encodedBytes &&
               *mesh.images[0].encodedBytes == png && mesh.sceneInfo.binaryBytes == binary.size(),
           "GLB bufferView images resolve with their original MIME/source and exact encoded bytes");
    expect(mesh.nodes.size() == 3 && mesh.nodes[0].parentNodeIndex == 2 && mesh.nodes[1].parentNodeIndex == 2 &&
               mesh.primitives.size() == 2 && mesh.primitives[0].nodeIndex == 0 && mesh.primitives[1].nodeIndex == 1 &&
               mesh.primitives[0].positions[0].x == 7 && mesh.primitives[1].positions[0].x == 2 &&
               mesh.primitives[1].texcoords1[1].x == 1 && mesh.primitives[1].indices == mesh.primitives[0].indices,
           "the final instance retains the same source arrays and its independent node transform");

    auto split = makeGlb(64);
    write(glbPath, split);
    const auto splitResult = assets::loadGltfMeshData(glbPath, mesh);
    const bool hasSplitData = splitResult.ok() && mesh.images.size() == 1 && mesh.images[0].encodedBytes &&
        mesh.primitives.size() == 2 && mesh.primitives[1].texcoords1.size() == 3;
    expect(hasSplitData && mesh.sceneInfo.binaryBytes == binary.size() &&
               *mesh.images[0].encodedBytes == png && mesh.primitives[1].texcoords1[1].x == 1,
           "legacy multiple BIN chunks still concatenate correctly across a bufferView boundary");
    if (!hasSplitData) return;
    const auto encodedAfterImport = mesh.images[0].encodedBytes;
    split.pop_back();
    write(glbPath, split);
    const auto truncated = assets::loadGltfMeshData(glbPath, mesh);
    expect(!truncated.ok() && truncated.errors[0].starts_with("GLB declared length exceeds file size") &&
               mesh.images[0].encodedBytes == encodedAfterImport && *encodedAfterImport == png,
           "truncation preserves the diagnostic, and previous output owns its encoded bytes after the GLB changes");
}
} // namespace

int main() {
    const auto fixtureDirectory = fs::path(__FILE__).parent_path() / "fixtures/materials";
    const auto png = bytes(fixtureDirectory / "checker.png");
    const auto jpeg = bytes(fixtureDirectory / "solid.jpg");
    expect(!png.empty() && !jpeg.empty(), "owned deterministic image fixtures are available");
    if (png.empty() || jpeg.empty()) {
        return 1;
    }
    testDecode(png, jpeg);
    testMaterialUniformsAndBudget(png);
    novacore::render::test::material_cache::checkFormats(expect, png);
    novacore::render::test::material_cache::checkCollisionAndQuota(expect);
    novacore::render::test::material_cache::checkProbeBoundaries(expect);
    novacore::render::test::material_cache::checkGrowthAndRetirement(expect);
    testScalarStorage();
    testLinearRgStorage();
    testBaseMip();
    testMaterialFiltering();
    testOcclusionTexturePlanning();
    testMaterialAllocationLifetime();
    const auto directory =
        fs::temp_directory_path() /
        ("novacore-materials-" + std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
    fs::create_directory(directory);
    testImport(directory, png);
    for (const auto* name : {"geometry.bin", "checker.png", "checker space.png", "fixture.gltf", "fixture.glb"}) {
        fs::remove(directory / name);
    }
    fs::remove(directory);
    return failures == 0 ? 0 : 1;
}
