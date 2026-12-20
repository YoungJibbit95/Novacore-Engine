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

const float radius = 0.95;

// Depth reconstruction. The ray is the view position at unit depth.
struct Receiver {
    ivec2 pixel;
    ivec2 extent;
    vec2 pixelSlope;
    vec3 ray;
    float z;
    vec3 eye;
    vec3 normal;
    float reach;
};

float viewDepth(float raw) {
    return settings.nearPlane / mix(1.0, settings.nearPlane / settings.farPlane, raw);
}

vec3 receiverNormal(vec4 upperLeft, vec4 lowerRight, float z, vec2 pixelSlope, vec2 ray) {
    // Two gathers meet at the center texel. Inverse depth is affine on a
    // projected plane. Use the smaller of the two one-sided derivatives.
    vec2 backward = upperLeft.y - upperLeft.xz;
    vec2 forward = lowerRight.zx - upperLeft.y;
    vec2 gradient = mix(backward, forward, lessThan(abs(forward), abs(backward)));
    // A one-pixel leaf between two similar jumps has no reliable slope.
    // Keep an asymmetric edge's small derivative, even at an extremum:
    // one side can still belong to a continuous tilted receiver.
    vec2 largest = max(abs(forward), abs(backward));
    gradient = mix(gradient, vec2(0.0), lessThan(forward * backward, -0.25 * largest * largest));
    gradient *= z * (1.0 / settings.nearPlane - 1.0 / settings.farPlane) / pixelSlope;
    return normalize(vec3(gradient, -1.0 - dot(gradient, ray)));
}

// Horizon search. Return the horizon cosine and the short-range contact.
vec2 horizon(Receiver surface, vec2 dir, float openCos) {
    float peak = 0.0;
    float supported = 0.0;
    float contact = 0.0;
    // Keep the outer reach and move the middle tap closer to small creases.
    const float taps[3] = float[3](0.055, 0.28, 0.85);
    for (int j = 0; j < 3; ++j) {
        // Integer conversion truncates toward zero. Resolve half-pixel
        // ties outward on both sides, including the shortest diagonal tap.
        ivec2 offset = ivec2(dir * max(1.0, surface.reach * taps[j]) + 0.5 * sign(dir));
        ivec2 q = surface.pixel + offset;
        if (any(lessThan(q, ivec2(0))) || any(greaterThanEqual(q, surface.extent))) break;
        float z = viewDepth(texelFetch(worldDepth, q, 0).r);
        vec3 delta = surface.ray * (z - surface.z);
        delta.xy += vec2(offset) * surface.pixelSlope * z;
        float d2 = dot(delta, delta);
        float weight = 1.0 - smoothstep(0.06, 1.0, d2 / (radius * radius));
        float inverseDistance = inversesqrt(max(d2, 1e-10));
        float cosine = dot(surface.eye, delta) * inverseDistance;
        // A rounded diagonal tap can leave its ideal slice. Test its actual
        // height above the tangent plane before extending that slice.
        float height = dot(surface.normal, delta);
        float rise = max(0.0, cosine - 0.025 - openCos) * weight * smoothstep(0.002, 0.005, height);
        // Keep the second highest rise as evidence of a continuous blocker.
        supported = max(supported, min(peak, rise));
        peak = max(peak, rise);
        if (j < 2) {
            float elevation = (height - 0.002) * inverseDistance;
            float proximity = 1.0 - smoothstep(0.0016, 0.04, d2);
            // A close seam can legitimately be visible to only one tap.
            supported = max(supported, rise * proximity);
            contact = max(contact, max(0.0, elevation - 0.08) * proximity);
        }
    }
    // A second rise at least half as high supports the whole peak. The
    // outer tap on a solid wall naturally sits lower in the falloff.
    float horizonCos = openCos + mix(peak, min(peak, 2.0 * supported), 0.30);
    return vec2(clamp(horizonCos, -1.0, 1.0), contact);
}

// Jimenez et al., Practical Real-Time Strategies for Accurate Indirect
// Occlusion. Expand cos(2h +/- n) using the known horizon cosines and
// projected normal components. Both hidden arcs vanish on an open plane.
float integrateSlice(vec2 projected, vec2 horizonCos) {
    vec2 h = acos(horizonCos);
    vec2 halfSin2h = horizonCos * sqrt(max(vec2(0.0), 1.0 - horizonCos * horizonCos));
    float n = atan(projected.y, projected.x);
    return 0.5 * (projected.x * dot(horizonCos, horizonCos)
        + projected.y * (halfSin2h.x - halfSin2h.y + 2.0 * n + h.y - h.x));
}

float sliceOcclusion(Receiver surface, vec2 dir) {
    vec3 axis = vec3(dir, 0.0);
    vec3 tangent = normalize(axis - surface.eye * dot(surface.eye, axis));
    vec2 projected = vec2(max(dot(surface.normal, surface.eye), 0.0001), dot(surface.normal, tangent));
    float sine = projected.y / length(projected);
    vec2 a = horizon(surface, dir, -sine);
    vec2 b = horizon(surface, -dir, sine);
    float arc = integrateSlice(projected, vec2(a.x, b.x));
    // At a concave corner both half slices already contain a blocker. Limit
    // the contact boost by their overlap without weakening a one-sided seam.
    float contact = max(a.y, b.y) * (1.0 - 0.5 * min(a.y, b.y));
    return arc + (1.0 - arc) * 0.44 * contact;
}

void main() {
    Receiver surface;
    surface.extent = textureSize(worldDepth, 0);
    vec2 size = vec2(surface.extent);
    surface.pixel = ivec2(uv * size);
    factor = vec4(1.0);
    if (any(lessThan(surface.pixel, ivec2(1))) || any(greaterThanEqual(surface.pixel, surface.extent - 1))) return;
    vec4 upperLeft = textureGather(worldDepth, vec2(surface.pixel) / size, 0);
    surface.z = viewDepth(upperLeft.y);
    surface.reach = min(42.0, radius * size.y / (2.0 * settings.rayScale.y * surface.z));
    if (surface.z >= min(44.0, settings.farPlane * 0.9999) || surface.reach < 3.0) return;
    vec4 lowerRight = textureGather(worldDepth, (vec2(surface.pixel) + 1.0) / size, 0);
    surface.pixelSlope = 2.0 * settings.rayScale / size;
    surface.ray = vec3((vec2(surface.pixel) + 0.5) * surface.pixelSlope - settings.rayScale, 1.0);
    surface.eye = normalize(-surface.ray);
    surface.normal = receiverNormal(upperLeft, lowerRight, surface.z, surface.pixelSlope, surface.ray.xy);
    float ao = sliceOcclusion(surface, vec2(1.0, 0.0))
             + sliceOcclusion(surface, vec2(0.5, 0.8660254))
             + sliceOcclusion(surface, vec2(-0.5, 0.8660254));
    float fade = (1.0 - smoothstep(24.0, 44.0, surface.z)) * smoothstep(3.0, 8.0, surface.reach);
    float visibility = 1.0 - settings.strength * fade * clamp(ao / 3.0, 0.0, 0.78);
    // UNORM contains already-encoded world color. SRGB attachments blend linearly.
    if (settings.encoded > 0.5) visibility = pow(visibility, 1.0 / 2.2);
    factor = vec4(vec3(visibility), 1.0);
}
