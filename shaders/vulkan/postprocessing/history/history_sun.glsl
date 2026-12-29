// Optional history variant. Set 1 reuses the already rendered shadow map,
// dynamic UBO and ray basis of this frame slot. Nothing survives dispatch.
layout(set = 1, binding = 0, std140) uniform MistShadow {
    mat4 lightFromWorld;
    vec4 rightRay;
    vec4 downRay;
    vec4 forwardRay;
    vec4 eyeRadius;
    vec4 bias;
    vec4 sun;
    vec4 cascade;  // far clip XY scale, XY shift and near radius
} mist;
