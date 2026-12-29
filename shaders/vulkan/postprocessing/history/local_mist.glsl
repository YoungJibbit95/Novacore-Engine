layout(set = 1, binding = 1) uniform sampler2D mistDepth;
layout(set = 1, binding = 2) uniform sampler2D mistNearDepth;

// A 5x5 lattice covers an 8x8 workgroup including the shared border.
// Each column stores cumulative optical depth and incident sunlight at
// nine distances. Reconstruct the integral at the receiver's OWN depth.
shared vec2 mistColumn[225];

float bankDensity(vec3 p, float referenceHeight) {
    // Smooth, finite banks anchored to the ground in world metres.
    float wind = mist.downRay.w * 6.28318530718;
    float fold = sin(p.x * 0.18 + p.z * 0.065 - 19.0 * wind)
               + 0.55 * sin(p.z * 0.32 - p.x * 0.08 - 5.0 * wind);
    float h = p.y - referenceHeight - 0.56 * fold;
    float layer = 1.0 - smoothstep(0.35, 3.2, abs(h));
    return layer * smoothstep(-1.35, 0.9, fold + 0.45);
}

float mistShadowVisibility(vec3 q, float distanceToEye) {
    float radius = mist.cascade.w;
    float blend = radius > 0.0 ? 1.0 - smoothstep(0.8 * radius, radius, distanceToEye) : 0.0;
    float visible = 0.0;
    if (blend < 1.0) {
        vec2 st = 0.5 * (q.xy + 1.0);
        vec2 f = fract(st / mist.bias.z - 0.5);
        vec4 lit = step(vec4(q.z - mist.bias.x), textureGather(mistDepth, st, 0));
        visible = mix(mix(lit.w, lit.z, f.x), mix(lit.x, lit.y, f.x), f.y);
    }
    if (blend > 0.0) {
        vec2 st = 0.5 * (q.xy * mist.cascade.x + mist.cascade.yz + 1.0);
        vec2 f = fract(st / mist.bias.z - 0.5);
        vec4 lit = step(vec4(q.z - mist.bias.x / mist.cascade.x), textureGather(mistNearDepth, st, 0));
        float detail = mix(mix(lit.w, lit.z, f.x), mix(lit.x, lit.y, f.x), f.y);
        visible = mix(visible, detail, blend);
    }
    return visible;
}

vec2 marchMist(vec2 column, float opticalDepth, float light) {
    float transmitted = exp(-column.x);
    return vec2(column.x + opticalDepth,
                column.y + light * transmitted * (1.0 - exp(-opticalDepth)));
}

vec4 mistTransport(vec2 column, vec3 key) {
    // A small diffuse component remains even in a fully occluded bank.
    float transmission = exp(-column.x);
    vec3 fill = vec3(0.14, 0.18, 0.23) * (1.0 - transmission);
    return vec4(fill + clamp(key, 0.0, 12.0) * (0.18 * column.y), transmission);
}

float mistPhase(float cosine) {
    // Normalized to unity for isotropic scattering. Bound the sunward
    // peak to protect silhouettes in the last few degrees around the sun.
    float d = max(0.25, 1.25 - cosine);
    return min(3.0, 0.75 * inversesqrt(d) / d);
}

void buildMist(ivec2 extent) {
    int index = int(gl_LocalInvocationIndex);
    if (index < 25) {
        ivec2 grid = ivec2(index % 5, index / 5);
        vec2 uv = vec2(ivec2(gl_WorkGroupID.xy) * 8 + grid * 2) / vec2(extent);
        vec2 ndc = 2.0 * (uv - frame.sampling.xy) - 1.0;
        vec3 ray = normalize(mist.forwardRay.xyz + ndc.x * mist.rightRay.xyz + ndc.y * mist.downRay.xyz);
        float phase = mistPhase(dot(ray, mist.sun.xyz));
        float span = min(mist.eyeRadius.w, 34.0) - 2.0;
        float stride = max(span, 0.0) * 0.125;
        vec3 first = mist.eyeRadius.xyz + ray * 2.0;
        vec3 shadowStart = (mist.lightFromWorld * vec4(first, 1.0)).xyz;
        vec3 shadowDelta = (mist.lightFromWorld * vec4(ray * stride, 0.0)).xyz;
        vec2 column = vec2(0.0);
        mistColumn[index * 9] = column;
        for (int i = 0; i < 8; ++i) {
            // A partially covered last interval may use only the nearer
            // endpoint. A midpoint could be behind the visible surface.
            float t = float(i);
            vec3 p = first + ray * (stride * t);
            float optical = stride * frame.lighting.w * bankDensity(p, frame.mistLight.w);
            if (optical > 0.0) {
                vec3 q = shadowStart + shadowDelta * t;
                // Interpolate visibility, never blocker depth. A moving
                // shadow edge then travels continuously between texels.
                float visible = mistShadowVisibility(q, 2.0 + stride * t);
                float fade = 1.0 - smoothstep(0.72, 1.0, (2.0 + stride * t) / mist.eyeRadius.w);
                column = marchMist(column, optical, phase * mix(1.0, visible, fade));
            }
            mistColumn[index * 9 + i + 1] = column;
        }
    }
    barrier();
}

vec2 columnAt(int index, int segment, float fraction) {
    int start = index * 9 + segment;
    return mix(mistColumn[start], mistColumn[start + 1], fraction);
}

vec4 mistAtReceiver(float distanceToSurface) {
    float span = min(mist.eyeRadius.w, 34.0) - 2.0;
    if (distanceToSurface <= 2.0 || span <= 0.0) return vec4(vec3(0.0), 1.0);
    float z = 8.0 * clamp((distanceToSurface - 2.0) / span, 0.0, 1.0);
    int segment = min(7, int(z));
    float t = z - float(segment);
    ivec2 cell = ivec2(gl_LocalInvocationID.xy) / 2;
    vec2 f = (vec2(gl_LocalInvocationID.xy) + 0.5) * 0.5 - vec2(cell);
    int i = cell.y * 5 + cell.x;
    vec2 a = mix(columnAt(i, segment, t), columnAt(i+1, segment, t), f.x);
    vec2 b = mix(columnAt(i+5, segment, t), columnAt(i+6, segment, t), f.x);
    return mistTransport(mix(a, b, f.y), frame.mistLight.rgb);
}
