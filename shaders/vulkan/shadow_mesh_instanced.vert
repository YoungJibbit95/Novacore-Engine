#version 450
layout(location = 0) in vec3 in_position;
layout(location = 4) in mat4 instance_light_from_local;
// Opt-in for matched GPU trials. Keep the measured shipping path by default.
#ifndef NOVACORE_DIRECTIONAL_AFFINE
#define NOVACORE_DIRECTIONAL_AFFINE 0
#endif

void main() {
#if NOVACORE_DIRECTIONAL_AFFINE
    // DirectionalShadowCamera is orthographic. The mesh TRS preserves
    // the last row (0,0,0,1), even for skinned positions and mirrored scales.
    vec3 clip = mat4x3(instance_light_from_local) * vec4(in_position, 1.0);
    gl_Position = vec4(clip, 1.0);
#else
    gl_Position = instance_light_from_local * vec4(in_position, 1.0);
#endif
}
