#version 450
layout(location = 0) in vec3 position;
layout(location = 1) in vec3 lastPosition;
layout(push_constant) uniform Pose {
    mat4 current;
    mat4 previous;
} pose;
layout(location = 0) out vec4 previousClip;
layout(location = 1) flat out uint flags;

void main() {
    // Match world_mesh_vert.glsl exactly for the read-only EQUAL test.
    gl_Position = pose.current * vec4(position, 1.0);
    // Interpolate homogeneous coordinates with the current triangle's W.
    // Dividing at vertices would bend the previous screen-space position.
    previousClip = pose.previous * vec4(lastPosition, 1.0);
    flags = uint(gl_InstanceIndex);
}
