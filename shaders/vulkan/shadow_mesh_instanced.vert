#version 450
layout(location = 0) in vec3 in_position;
layout(location = 4) in mat4 instance_light_from_local;
void main() {
    gl_Position = instance_light_from_local * vec4(in_position, 1.0);
}
