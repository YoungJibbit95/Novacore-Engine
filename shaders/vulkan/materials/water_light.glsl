// The opaque water asset includes a virtual diffuse bed. Keep its extra
// transmitted sunlight separate from specular, fill, emission and sky.
float waterBedFocus = 0.0;
vec3 waterBedTint;
bool meshWater = false;
float poolCoverage = 0.0;
float waterCoverage = 0.0;
float planarHit = 0.0;

// TEXCOORD_1 is reserved only on explicitly tagged ripple primitives.
// The tag is constant across the triangle, with room for interpolation error.
bool lakeDepthAvailable(vec2 column) {
    return (material_frame.inspection.w & 2u) != 0u && abs(column.y + 4096.0) < 0.5
        && column.x >= 0.0 && column.x <= 3.751;
}

float lakeCoverage(float depth, float depthFootprint) {
    // Dampen short waves and specular returns in a few centimetres of water.
    // Widen at grazing angles without washing out the middle of the lake.
    return smoothstep(0.005, 0.14 + min(depthFootprint, 0.16), depth);
}

// Two refracted segments through the opaque asset's virtual water column.
// The return colour represents diffuse in-scattering, so it remains subject
// to the actual scene lighting and cannot glow in darkness. Lengths in m.
vec3 lakeTransmission(float depth, float sunY, float eyeY) {
    const float eta2 = 1.0 / (1.333 * 1.333);
    float towardLight = max(sunY, 0.0);
    float towardEye = max(eyeY, 0.0);
    float path = depth * (1.0 / sqrt(1.0 - eta2 + eta2 * towardLight * towardLight)
                        + 1.0 / sqrt(1.0 - eta2 + eta2 * towardEye * towardEye));
    // Effective extinction and limiting colour of a shallow, clear lake.
    return exp(-vec3(0.68, 0.29, 0.22) * path);
}

vec3 lakeDiffuse(vec3 bed, float depth, float sunY, float eyeY) {
    vec3 through = lakeTransmission(depth, sunY, eyeY);
    // Caustics concentrate only light from the bed, never the in-scatter.
    if (meshWater) waterBedTint = bed * through;
    vec3 scatter = vec3(0.016, 0.064, 0.076);
    return bed * through + scatter * (1.0 - through);
}

// Three resolved wind modes from surface_ripples.glsl. Approximate focusing
// with the height curvature along each mode at the refracted sun footprint.
// The source clock wraps at 32 s. Zero depth is the legacy surface.
float waterFocus(vec2 worldXZ, vec2 footprint, vec3 sun, float depth, float phase) {
    vec2 underwater = sun.xz / 1.333;
    float down = sqrt(max(1.0 - dot(underwater, underwater), 0.01));
    float path = depth / down;
    vec2 p = worldXZ + underwater * path;
    vec2 wind = vec2(0.89442719, 0.44721360);
    vec2 crosswind = vec2(-wind.y, wind.x);
    vec3 along = vec3(8.95, 11.30, 15.20);
    vec3 across = vec3(2.10, -1.70, 9.30);
    vec3 kx = along * wind.x + across * crosswind.x;
    vec3 kz = along * wind.y + across * crosswind.y;
    vec3 width = abs(kx) * footprint.x + abs(kz) * footprint.y;
    vec3 resolved = 1.0 - smoothstep(vec3(0.45), vec3(2.85), width);
    vec3 angle = p.x * kx + p.y * kz + vec3(3.43, 0.76, 5.31)
               - 6.28318530718 * fract(vec3(48, 54, 67) * phase);
    vec3 curvature = vec3(0.005548, 0.003850, 0.001796) * (kx * kx + kz * kz);
    float convergence = dot(curvature * resolved, sin(angle));
    float focus = smoothstep(0.08, 0.94, convergence * min(path, 1.4));
    return focus * smoothstep(0.02, 0.27, sun.y) * exp(-0.74 * path);
}

#ifdef MATERIAL_ENVIRONMENT
layout(set = 2, binding = 2) uniform sampler2D planar_capture;

// Capture alpha stores positive camera Z for the depth-aware plane and
// zero for uncovered sky. Gather raw taps before hardware interpolation:
// a clear texel blended with a distant object is not a nearer surface.
float planarBlend(vec4 v, vec2 f) {
    return mix(mix(v.w, v.z, f.x), mix(v.x, v.y, f.x), f.y);
}

float planarCoverage(vec4 taps, vec2 f) {
    return planarBlend(step(vec4(0.0001), taps), f);
}

float planarContinuity(vec4 a, vec2 fa, vec4 b, vec2 fb) {
    // Measure both footprints against the unperturbed ray. A newly entering
    // tap starts at zero weight, so moving across a texel cannot toggle the
    // entire wave displacement. Discontinuities include clear sky (Z = 0).
    float z = planarBlend(a, fa);
    vec4 da = a - z, db = b - z;
    float error2 = max(planarBlend(da * da, fa), planarBlend(db * db, fb));
    float limit = 0.05 + 0.04 * z;
    return 1.0 - smoothstep(limit * limit, 4.0 * limit * limit, error2);
}

vec4 guardedPlanar(vec2 base, vec2 ripple) {
    vec4 taps = textureGather(planar_capture, base, 3);
    vec2 grid = vec2(textureSize(planar_capture, 0));
    vec2 fa = fract(base * grid - 0.5);
    float coverage = planarCoverage(taps, fa);
    if (coverage <= 0.0) return vec4(0.0);
    vec4 direct = vec4(textureLod(planar_capture, base, 0.0).rgb, coverage);
    vec2 border = min(ripple, 1.0 - ripple);
    float shift = smoothstep(0.0, 0.035, min(border.x, border.y)) * smoothstep(0.85, 1.0, coverage);
    if (shift <= 0.0) return direct;
    vec4 offset = textureGather(planar_capture, ripple, 3);
    vec2 fb = fract(ripple * grid - 0.5);
    shift *= planarContinuity(taps, fa, offset, fb);
    if (shift <= 0.0) return direct;
    return mix(direct, vec4(textureLod(planar_capture, ripple, 0.0).rgb, planarCoverage(offset, fb)), shift);
}

// Project the perturbed ray through the original camera basis after
// reflecting its Y component back. A horizontal sheet maps to the exact
// jittered screen coordinate. Bound the angular shift for short ripples.
vec2 planarUv(vec3 view, vec3 mirror, vec3 right, vec3 down, vec3 forward, vec2 jitter) {
    vec3 ray = mix(-view, vec3(mirror.x, -mirror.y, mirror.z), 0.16);
    float z = dot(ray, forward);
    if (z <= 0.0001) return vec2(-1.0);
    vec2 xy = vec2(dot(ray, right), dot(ray, down)) / vec2(dot(right, right), dot(down, down));
    return 0.5 + jitter + 0.5 * xy / z;
}

vec3 planarRadiance(vec3 sky, vec3 view, vec3 mirror, float roughness) {
    if ((material_frame.inspection.w & 1u) == 0u || waterCoverage <= 0.0) return sky;
    // A rain pool on a nearby rock cannot borrow the lake's capture, or vice versa.
    if (((material_frame.inspection.w & 4u) != 0u) != meshWater) return sky;
    float dy = abs(v_world_position.y - material_frame.eye.w);
    float weight = waterCoverage * (1.0 - smoothstep(0.04, 0.12, dy))
                 * (1.0 - smoothstep(0.23, 0.56, roughness));
    if (weight <= 0.0) return sky;
    vec2 uv = planarUv(view, mirror, material_frame.right.xyz, material_frame.down.xyz,
                       material_frame.forward.xyz, vec2(material_frame.right.w, material_frame.down.w));
    vec2 base = uv;
    if (meshWater)
        base = planarUv(view, vec3(-view.x, view.y, -view.z), material_frame.right.xyz,
            material_frame.down.xyz, material_frame.forward.xyz, vec2(material_frame.right.w, material_frame.down.w));
    vec2 border = min(base, 1.0 - base);
    weight *= smoothstep(0.0, 0.035, min(border.x, border.y));
    if (weight <= 0.0) return sky;
    // Transparent black clear gives premultiplied edge coverage after
    // bilinear interpolation. Uncovered rays retain filtered sky radiance.
    vec4 reflected = meshWater ? guardedPlanar(base, uv) : textureLod(planar_capture, uv, 0.0);
    planarHit = weight * reflected.a;
    return sky * (1.0 - planarHit) + reflected.rgb * weight;
}
#endif
