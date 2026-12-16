#version 450

layout(location = 0) in vec4 v_color;
layout(location = 1) in vec2 glowCoord;
layout(location = 0) out vec4 out_color;

void main() {
    // A compact polynomial falloff has zero slope at the ellipse boundary.
    // Lines, glyphs and flat panels provide a constant zero coordinate.
    float glow = max(1.0 - dot(glowCoord, glowCoord), 0.0);
    out_color = vec4(v_color.rgb, v_color.a * glow * glow * glow);
}
