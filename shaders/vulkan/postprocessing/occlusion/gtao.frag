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

// Keep the current pipeline as the control until the matched Vulkan run.
// 0 = shipping control, 1 = edge contacts, 2 = same contacts with depth reuse.
#ifndef NOVACORE_GTAO_EDGE_CONTACTS
#define NOVACORE_GTAO_EDGE_CONTACTS 0
#endif

#if NOVACORE_GTAO_EDGE_CONTACTS
// One D24 step also bounds the D32F spacing immediately below clear depth.
const float rawDepthStep = 1.0 / 16777215.0;
const float contactRangeSquared = 0.04;
#endif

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
#if NOVACORE_GTAO_EDGE_CONTACTS
    float depthStepScale;
#endif
#if NOVACORE_GTAO_EDGE_CONTACTS == 2
    vec3 ringRadii;
#endif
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
#if NOVACORE_GTAO_EDGE_CONTACTS
    // On a plane the second difference vanishes up to depth quantization.
    // Center the derivative only there: choosing the smaller slope on a
    // staircase consistently tilts the normal toward the camera.
    gradient = mix(gradient, 0.5 * (backward + forward),
                   lessThan(abs(backward - forward), vec2(2.5 * rawDepthStep)));
#endif
    gradient *= z * (1.0 / settings.nearPlane - 1.0 / settings.farPlane) / pixelSlope;
    return normalize(vec3(gradient, -1.0 - dot(gradient, ray)));
}

#if NOVACORE_GTAO_EDGE_CONTACTS
// A raw-depth difference maps to normal height through both endpoints'
// view depths. A centered derivative adds up to half a step of uncertainty
// per pixel of extrapolation on each axis. Keep the 2 mm floor nearby.
float heightBias(Receiver surface, float z, vec2 offset) {
    float steps = 1.0 + 0.5 * (abs(offset.x) + abs(offset.y));
    return max(0.002, surface.depthStepScale * z * steps);
}

// At full reach the inner ring visits (2,0), (1,2) and their mirrors.
// A horizontal strip one pixel from the receiver can fall through all
// six directions. The normal gathers already contain this missing ring.
float adjacentContact(Receiver surface, float center, float before, float after, vec2 axis) {
    // A convex silhouette, a clear neighbor or a continuous slope supplies
    // no evidence for a crease. Never interpolate two depth layers.
    float curvature = (center - before) + (center - after);
    if (curvature <= 2.5 * rawDepthStep || max(before, after) >= 1.0) return 0.0;
    float z = viewDepth(min(before, after));
    vec3 delta = surface.ray * (z - surface.z);
    delta.xy += (after < before ? axis : -axis) * surface.pixelSlope * z;
    float d2 = dot(delta, delta);
    float height = max(0.0, dot(surface.normal, delta) - heightBias(surface, z, axis));
    // Unit hemisphere integral to elevation e is sin(e)^2 per azimuth.
    float proximity = 1.0 - smoothstep(0.0016, contactRangeSquared, d2);
    return proximity * height * height / max(d2, 1e-10);
}

float resolveContacts(Receiver surface, vec4 upperLeft, vec4 lowerRight, float occlusion) {
    // One adjacent texel spans about 53 degrees at its center. Credit at
    // most 45 degrees and never add it to an already occluded sector.
    const float fraction = 0.125;
    if (occlusion >= fraction) return occlusion;
    float x = adjacentContact(surface, upperLeft.y, upperLeft.x, lowerRight.z, vec2(1.0, 0.0));
    float y = adjacentContact(surface, upperLeft.y, upperLeft.z, lowerRight.x, vec2(0.0, 1.0));
    return max(occlusion, fraction * max(x, y));
}
#endif

// Keep the outer reach and move the middle tap closer to small creases.
// Share the initializer while leaving the control's local array intact.
#define NOVACORE_GTAO_TAPS float[3](0.055, 0.28, 0.85)

#if NOVACORE_GTAO_EDGE_CONTACTS == 2
// Opposite directions have identical absolute offsets, even at ties.
struct SlicePlan {
    int first;
    int cached;
    float openDepth;
};

SlicePlan planSlice(Receiver surface, vec2 dir, float center) {
    SlicePlan plan;
    float major = max(abs(dir.x), abs(dir.y));
    plan.first = major * surface.ringRadii.y < 1.5 ? 1 : 0;
    // At unit major offset the minor offset is zero on X and one on
    // either diagonal. When first == 1 it addresses the very same texel.
    // The (-X,+Y) diagonal is absent from both gathers.
    plan.cached = dir.x > 0.0 && major * surface.ringRadii.x < 1.5 ? plan.first : -1;
    // The horizontal slice stays on one row even on pitched ground.
    // Diagonal rounding can change the slope, so require both zeros.
    bool level = surface.normal.x == 0.0 && (dir.y == 0.0 || surface.normal.y == 0.0);
    plan.openDepth = level ? center : 1.0;
    return plan;
}
#endif

// Horizon search. Return the horizon cosine and the short-range contact.
#if NOVACORE_GTAO_EDGE_CONTACTS == 2
vec2 horizon(Receiver surface, vec2 dir, float openCos, SlicePlan plan, float neighbor) {
#else
vec2 horizon(Receiver surface, vec2 dir, float openCos) {
#endif
    float peak = 0.0;
    float supported = 0.0;
    float contact = 0.0;
#if NOVACORE_GTAO_EDGE_CONTACTS == 2
    int first = plan.first;
    float detached = 0.0;
    vec2 rounding = 0.5 * sign(dir);
#else
    const float taps[3] = NOVACORE_GTAO_TAPS;
#if NOVACORE_GTAO_EDGE_CONTACTS
    int first = 0;
    float detached = 0.0;
    // With these three slice directions both inner taps round to the same
    // texel below this threshold. Read it once, never as its own support.
    float major = max(abs(dir.x), abs(dir.y));
    if (major * (surface.reach * taps[1]) < 1.5) first = 1;
#else
    const int first = 0;
#endif
#endif
    for (int j = first; j < 3; ++j) {
        // Integer conversion truncates toward zero. Resolve half-pixel
        // ties outward on both sides, including the shortest diagonal tap.
#if NOVACORE_GTAO_EDGE_CONTACTS == 2
        ivec2 offset = ivec2(dir * surface.ringRadii[j] + rounding);
#else
        ivec2 offset = ivec2(dir * max(1.0, surface.reach * taps[j]) + 0.5 * sign(dir));
#endif
        ivec2 q = surface.pixel + offset;
        if (any(lessThan(q, ivec2(0))) || any(greaterThanEqual(q, surface.extent))) break;
#if NOVACORE_GTAO_EDGE_CONTACTS
#if NOVACORE_GTAO_EDGE_CONTACTS == 2
        float raw = neighbor;
        if (j != plan.cached) raw = texelFetch(worldDepth, q, 0).r;
        // Equal depths imply zero height when the normal has no
        // component along any axis touched by this slice.
        if (raw == plan.openDepth) continue;
#else
        float raw = texelFetch(worldDepth, q, 0).r;
#endif
        float z = viewDepth(raw);
#else
        float z = viewDepth(texelFetch(worldDepth, q, 0).r);
#endif
        vec3 delta = surface.ray * (z - surface.z);
        delta.xy += vec2(offset) * surface.pixelSlope * z;
        float d2 = dot(delta, delta);
        // A rounded diagonal tap can leave its ideal slice. Test its actual
        // height above the tangent plane before extending that slice.
#if NOVACORE_GTAO_EDGE_CONTACTS
        float height = dot(surface.normal, delta);
        // A clear texel is not a wall, even when a slanted surface reaches
        // the far clip inside the radius. Open terrain also needs no angle
        // or falloff evaluation. Continue searching beyond a missing tap.
        float bias = heightBias(surface, z, vec2(offset));
        if (!(raw < 1.0 && d2 < radius * radius && height > bias)) continue;
        height -= bias - 0.002;
#endif
        float weight = 1.0 - smoothstep(0.06, 1.0, d2 / (radius * radius));
        float inverseDistance = inversesqrt(max(d2, 1e-10));
        float cosine = dot(surface.eye, delta) * inverseDistance;
#if !NOVACORE_GTAO_EDGE_CONTACTS
        float height = dot(surface.normal, delta);
#endif
        float rise = max(0.0, cosine - 0.025 - openCos) * weight * smoothstep(0.002, 0.005, height);
        // Keep the second highest rise as evidence of a continuous blocker.
        supported = max(supported, min(peak, rise));
        peak = max(peak, rise);
        if (j < 2) {
#if NOVACORE_GTAO_EDGE_CONTACTS
            // Only a tall, isolated interior sample is a likely detached
            // silhouette. The last tap has no evidence beyond it.
            detached = max(detached, rise * smoothstep(0.20, 0.30, height));
#endif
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
#if NOVACORE_GTAO_EDGE_CONTACTS
    // Preserve a sustained horizon and the entire 20 cm contact region.
    horizonCos -= 0.12 * max(0.0, detached - 2.0 * supported);
#endif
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

#if NOVACORE_GTAO_EDGE_CONTACTS == 2
float sliceOcclusion(Receiver surface, vec2 dir, vec2 neighbors, float center) {
#else
float sliceOcclusion(Receiver surface, vec2 dir) {
#endif
    vec3 axis = vec3(dir, 0.0);
    vec3 tangent = normalize(axis - surface.eye * dot(surface.eye, axis));
    vec2 projected = vec2(max(dot(surface.normal, surface.eye), 0.0001), dot(surface.normal, tangent));
    float sine = projected.y / length(projected);
#if NOVACORE_GTAO_EDGE_CONTACTS == 2
    SlicePlan plan = planSlice(surface, dir, center);
    vec2 a = horizon(surface, dir, -sine, plan, neighbors.x);
    vec2 b = horizon(surface, -dir, sine, plan, neighbors.y);
#else
    vec2 a = horizon(surface, dir, -sine);
    vec2 b = horizon(surface, -dir, sine);
#endif
#if NOVACORE_GTAO_EDGE_CONTACTS
    // The integral is exactly zero for two open half slices. Avoid two
    // acos and an atan on open ground, retaining the contact term below.
    float arc = 0.0;
    if (a.x > -sine || b.x > sine) arc = integrateSlice(projected, vec2(a.x, b.x));
#else
    float arc = integrateSlice(projected, vec2(a.x, b.x));
#endif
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
#if NOVACORE_GTAO_EDGE_CONTACTS
    surface.depthStepScale = rawDepthStep * surface.z * (1.0 / settings.nearPlane - 1.0 / settings.farPlane)
                           * -dot(surface.normal, surface.ray);
#endif
#if NOVACORE_GTAO_EDGE_CONTACTS == 2
    // Scale and clamp three times per receiver, not once per horizon tap.
    const float taps[3] = NOVACORE_GTAO_TAPS;
    surface.ringRadii.x = max(1.0, surface.reach * taps[0]);
    surface.ringRadii.y = max(1.0, surface.reach * taps[1]);
    surface.ringRadii.z = max(1.0, surface.reach * taps[2]);
    // Keep the original accumulation order with one shared search body.
    // The two gather footprints overlap at the center. In (+,-) order
    // they contain the X neighbors and the (+X,+Y)/(-X,-Y) pair only.
    float ao = 0.0;
    for (int slice = 0; slice < 3; ++slice) {
        vec2 dir = slice == 0 ? vec2(1.0, 0.0) : vec2(slice == 1 ? 0.5 : -0.5, 0.8660254);
        vec2 neighbors = slice == 0 ? vec2(lowerRight.z, upperLeft.x)
                       : vec2(lowerRight.y, upperLeft.w);
        ao += sliceOcclusion(surface, dir, neighbors, upperLeft.y);
    }
#else
    float ao = sliceOcclusion(surface, vec2(1.0, 0.0))
             + sliceOcclusion(surface, vec2(0.5, 0.8660254))
             + sliceOcclusion(surface, vec2(-0.5, 0.8660254));
#endif
    float fade = (1.0 - smoothstep(24.0, 44.0, surface.z)) * smoothstep(3.0, 8.0, surface.reach);
#if NOVACORE_GTAO_EDGE_CONTACTS
    float occlusion = resolveContacts(surface, upperLeft, lowerRight, ao / 3.0);
    float visibility = 1.0 - settings.strength * fade * clamp(occlusion, 0.0, 0.78);
#else
    float visibility = 1.0 - settings.strength * fade * clamp(ao / 3.0, 0.0, 0.78);
#endif
    // UNORM contains already-encoded world color. SRGB attachments blend linearly.
    if (settings.encoded > 0.5) visibility = pow(visibility, 1.0 / 2.2);
    factor = vec4(vec3(visibility), 1.0);
}
#undef NOVACORE_GTAO_TAPS
