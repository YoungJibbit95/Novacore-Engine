#version 450

// Deterministic short-radius GTAO. World depth is conventional Vulkan [0,1].
// The view-space frame below uses +Y down and +Z forward.
layout(location = 0) in vec2 uv;
layout(location = 0) out vec4 factor;
layout(set = 0, binding = 0) uniform sampler2D worldDepth;
layout(push_constant) uniform Settings {
    vec2 rayScale;
    float nearPlane;
    float farPlane;
    float strength;
    float encoded;
} settings;

const float halfPi = 1.570796327;
const float radius = 0.95;

vec3 unproject(ivec2 pixel, vec2 size) {
    float depth = texelFetch(worldDepth, pixel, 0).r;
    float z = settings.nearPlane / mix(1.0, settings.nearPlane / settings.farPlane, depth);
    vec2 slope = ((vec2(pixel) + 0.5) * 2.0 / size - 1.0) * settings.rayScale;
    return vec3(slope, 1.0) * z;
}

// Pick the smaller depth discontinuity on each axis at silhouettes.
vec3 axisDelta(ivec2 pixel, ivec2 axis, vec2 size, vec3 center) {
    vec3 a = unproject(pixel + axis, size) - center;
    vec3 b = center - unproject(pixel - axis, size);
    return abs(a.z) < abs(b.z) ? a : b;
}

vec2 horizon(ivec2 pixel, vec2 dir, float reach, vec2 size, vec3 center, vec3 eye, vec3 normal, float openCos) {
    float best = openCos;
    float contact = 0.0;
    // Keep a tap within a few pixels of a seam. The old outer sample
    // often landed at the zero-weight boundary of the falloff.
    const float taps[3] = float[3](0.055, 0.32, 0.85);
    for (int j = 0; j < 3; ++j) {
        // Never round a short ray back to its own center at distance.
        ivec2 offset = ivec2(round(dir * max(1.0, reach * taps[j])));
        ivec2 q = pixel + offset;
        if (any(lessThan(q, ivec2(0))) || any(greaterThanEqual(q, ivec2(size)))) break;
        vec3 delta = unproject(q, size) - center;
        float d2 = dot(delta, delta);
        float weight = 1.0 - smoothstep(0.06, 1.0, d2 / (radius * radius));
        float inverseDistance = inversesqrt(max(d2, 1e-10));
        float cosine = dot(eye, delta) * inverseDistance;
        if (d2 > 1e-10) best = max(best, mix(openCos, cosine - 0.025, weight));
        // A nearby surface above the receiver's tangent plane blocks
        // ambient light even at a grazing view. Reuse the horizon taps.
        // Ignore coplanar samples and distant background silhouettes.
        if (j < 2) {
            float elevation = (dot(normal, delta) - 0.002) * inverseDistance;
            float proximity = 1.0 - smoothstep(0.0016, 0.04, d2);
            contact = max(contact, max(0.0, elevation - 0.08) * proximity);
        }
    }
    return vec2(acos(clamp(best, -1.0, 1.0)), contact);
}

// Jimenez et al., Practical Real-Time Strategies for Accurate Indirect
// Occlusion. Integrate the cosine-weighted hidden arcs of both half slices.
// Subtract from the open hemisphere of this same normal to keep planes neutral.
float sliceOcclusion(ivec2 p, vec2 size, vec3 center, vec3 eye, vec3 normal, vec2 dir, float reach) {
    vec3 axis = vec3(dir, 0.0);
    vec3 tangent = normalize(axis - eye * dot(eye, axis));
    vec2 projected = vec2(max(dot(normal, eye), 0.0001), dot(normal, tangent));
    float len = length(projected);
    float n = atan(projected.y, projected.x);
    float sine = projected.y / len;
    vec2 a = horizon(p, dir, reach, size, center, eye, normal, -sine);
    vec2 b = horizon(p, -dir, reach, size, center, eye, normal, sine);
    float h1 = a.x, h2 = b.x;
    vec2 hidden = vec2(halfPi + n - h1, halfPi - n - h2);
    float arc = 0.25 * len * (2.0 * cos(n) + cos(2.0 * h1 - n) + cos(2.0 * h2 + n)
                              + 2.0 * sine * (hidden.x - hidden.y));
    return arc + (1.0 - arc) * 0.44 * max(a.y, b.y);
}

void main() {
    vec2 size = vec2(textureSize(worldDepth, 0));
    ivec2 pixel = ivec2(uv * size);
    factor = vec4(1.0);
    if (any(lessThan(pixel, ivec2(1))) || any(greaterThanEqual(pixel, ivec2(size) - 1))) return;
    vec3 center = unproject(pixel, size);
    float reach = min(42.0, radius * size.y / (2.0 * settings.rayScale.y * center.z));
    if (center.z >= min(44.0, settings.farPlane * 0.9999) || reach < 3.0) return;
    vec3 dx = axisDelta(pixel, ivec2(1, 0), size, center);
    vec3 dy = axisDelta(pixel, ivec2(0, 1), size, center);
    vec3 face = cross(dy, dx);
    float squared = dot(face, face);
    if (!(squared > 1e-24)) return;
    vec3 normal = face * inversesqrt(squared);
    vec3 eye = normalize(-center);
    if (dot(normal, eye) < 0.0) normal = -normal;
    float ao = sliceOcclusion(pixel, size, center, eye, normal, vec2(1.0, 0.0), reach)
             + sliceOcclusion(pixel, size, center, eye, normal, vec2(0.5, 0.8660254), reach)
             + sliceOcclusion(pixel, size, center, eye, normal, vec2(-0.5, 0.8660254), reach);
    float fade = (1.0 - smoothstep(24.0, 44.0, center.z)) * smoothstep(3.0, 8.0, reach);
    float visibility = 1.0 - settings.strength * fade * clamp(ao / 3.0, 0.0, 0.78);
    // UNORM contains already-encoded world color. SRGB attachments blend linearly.
    if (settings.encoded > 0.5) visibility = pow(visibility, 1.0 / 2.2);
    factor = vec4(vec3(visibility), 1.0);
}
