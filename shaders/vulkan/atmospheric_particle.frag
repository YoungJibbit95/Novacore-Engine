#version 450

layout(early_fragment_tests) in;

layout(location = 0) in vec2 localPosition;
layout(location = 1) flat in vec4 colourOpacity;
layout(location = 2) flat in float phase;
layout(location = 3) flat in int shape;

layout(location = 0) out vec4 outColour;

float latticeHash(vec2 cell) {
    vec3 p = fract(vec3(cell.xyx) * vec3(0.1031, 0.1030, 0.0973));
    p += dot(p, p.yzx + 33.33);
    return fract((p.x + p.y) * p.z);
}

float noise(vec2 p) {
    vec2 cell = floor(p);
    vec2 f = fract(p);
    f = f * f * (3.0 - 2.0 * f);
    return mix(mix(latticeHash(cell), latticeHash(cell + vec2(1, 0)), f.x),
               mix(latticeHash(cell + vec2(0, 1)), latticeHash(cell + vec2(1, 1)), f.x), f.y);
}

float square(float value) {
    return value * value;
}

void main() {
    vec2 p = localPosition;
    float radius = length(p);
    float edge = 1.0 - smoothstep(0.69, 1.0, radius);
    vec3 tint = colourOpacity.rgb;
    float opacity = colourOpacity.a;

    // Premultiplied colour. Emissive cores add radiance while the smoke
    // branch uses coverage to attenuate the scene behind it.
    if (shape == 0) { // dust mote
        float haze = square(edge) * 0.20;
        float core = 1.0 - smoothstep(0.06, 0.46, radius);
        outColour = opacity * vec4(tint * (haze + core * 0.78), haze * 0.30 + core * 0.46);
    } else if (shape == 1) { // flame tongue
        float height = p.y * 0.5 + 0.5;
        float curl = noise(vec2(p.y * 2.8 + phase * 7.0, phase * 17.0)) - 0.5;
        float width = mix(0.66, 0.16, height * height);
        float centre = (height + 0.23) * curl * 0.50;
        float lateral = abs(p.x - centre) / width;
        float fibre = noise(p * vec2(5.2, 2.6) + vec2(phase * 11.0, -phase * 4.0));
        float body = (1.0 - smoothstep(0.23, 1.02, lateral + 0.28 * fibre)) * edge;
        float hot = square(1.0 - smoothstep(0.03, 0.62, lateral)) *
            (1.0 - smoothstep(0.20, 0.82, height)) * (0.63 + 0.37 * fibre);
        vec3 radiance = tint * (0.79 + 0.30 * fibre) + tint * vec3(0.79, 1.32, 2.30) * hot;
        outColour = opacity * body * vec4(radiance, 0.28 + 0.35 * hot);
    } else if (shape == 2) { // smoke wisps
        vec2 drift = vec2(phase * 19.0, -phase * 9.0);
        float broad = noise(p * 2.4 + drift);
        float detail = noise(p * 5.3 + drift * 1.13);
        float density = smoothstep(0.18, 0.85, broad * 0.74 + detail * 0.26);
        float coverage = opacity * square(edge) * density;
        vec3 scatter = tint * mix(0.70, 1.25, broad);
        outColour = coverage * vec4(scatter, 1.0);
    } else if (shape == 3) { // taper from the head toward the tail
        float along = clamp(p.y * 0.5 + 0.5, 0.0, 1.0);
        float profile = 1.0 - smoothstep(0.06, 0.87, abs(p.x) / mix(0.24, 0.87, along));
        float lengthFade = smoothstep(0.00, 0.50, along) * (1.0 - smoothstep(0.71, 1.0, along));
        float energy = profile * lengthFade;
        float core = square(profile) * smoothstep(0.26, 0.69, along);
        outColour = opacity * energy * vec4(tint * (0.77 + core * 0.89), 0.25 + 0.37 * core);
    } else if (shape == 4) { // bloom-independent soft halo
        float halo = square(edge);
        float core = square(1.0 - smoothstep(0.0, 0.59, radius));
        outColour = opacity * vec4(tint * (0.26 * halo + 1.23 * core), core * 0.22);
    } else { // expanding ring with uneven chromatic filaments
        vec2 warp = p * 3.7 + vec2(phase * 9.0, phase * 13.0);
        float ripple = noise(warp);
        float ringRadius = radius + (ripple - 0.5) * 0.068;
        float filament = 1.0 - smoothstep(0.014, 0.059, abs(ringRadius - 0.74));
        float veil = 1.0 - smoothstep(0.02, 0.19, abs(ringRadius - 0.71));
        float strands = smoothstep(0.20, 0.76, noise(warp * 1.63));
        float strength = filament * (0.46 + 0.54 * strands) + veil * 0.24;
        outColour = opacity * edge * vec4(tint * strength * 1.28, strength * 0.20);
    }
}
