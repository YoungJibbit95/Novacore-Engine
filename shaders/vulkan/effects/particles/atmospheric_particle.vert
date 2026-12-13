#version 450

layout(location = 0) in vec4 inCentreOpacity;
layout(location = 1) in vec4 inColourShape;
layout(location = 2) in vec4 inRadiiAnglePhase;

layout(push_constant) uniform ParticleCamera {
    mat4 viewProjection;
    vec4 right;
    vec4 up;
} camera;

layout(location = 0) out vec2 localPosition;
layout(location = 1) flat out vec4 colourOpacity;
layout(location = 2) flat out float phase;
layout(location = 3) flat out int shape;

const vec2 corners[6] = vec2[6](
    vec2(-1, -1), vec2(1, -1), vec2(1, 1),
    vec2(-1, -1), vec2(1, 1), vec2(-1, 1));

void main() {
    localPosition = corners[gl_VertexIndex];
    vec2 offset = localPosition * inRadiiAnglePhase.xy;
    float angle = inRadiiAnglePhase.z;
    vec2 direction = vec2(cos(angle), sin(angle));
    vec2 rotated = mat2(direction, vec2(-direction.y, direction.x)) * offset;
    vec3 position = inCentreOpacity.xyz + rotated.x * camera.right.xyz + rotated.y * camera.up.xyz;
    gl_Position = camera.viewProjection * vec4(position, 1.0);
    colourOpacity = vec4(inColourShape.rgb, inCentreOpacity.w);
    phase = inRadiiAnglePhase.w;
    shape = int(inColourShape.w);
}
