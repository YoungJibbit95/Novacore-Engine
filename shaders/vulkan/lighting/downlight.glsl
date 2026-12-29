// Positive W identifies a lantern. Recessed fixtures have negative W,
// spherical lights zero. Axis is socket -> cap, delta is receiver -> socket.
float lampEase(float x) {
    float t = clamp(x, 0.0F, 1.0F);
    return t * t * (3.0F - 2.0F * t);
}

float downlightWeight(vec4 light, vec3 delta, float distance2, float upward) {
    if (light.w == 0.0F) return 1.0F;
    if (light.w < 0.0F) return lampEase((upward - 0.16F) * 2.0F);
    if (light.w > 1.0F) {
        // Tilted fixture. See setMaterialFrameLights for the 24-bit encoding.
        uint word = uint(light.w);
        vec3 axis;
        axis.x = float(word >> 16u) - 127.0F;
        axis.y = float((word >> 8u) & 255u) - 127.0F;
        axis.z = float(word & 255u) - 127.0F;
        upward = dot(delta, axis) * inversesqrt(distance2 * max(dot(axis, axis), 1.0F));
    }
    // A wide skirt of light on the paving, a smaller lateral component
    // through the opal glass, no direct light through the iron roof.
    float skirt = lampEase((upward - 0.07F) * 1.65F);
    float side = lampEase((upward + 0.40F) * 3.2F);
    // Soften the cast-iron foot's penumbra around the pole. Keep the
    // casing out of the inverse-square singularity, including brass rails.
    float pole = 1.0F - 0.86F * lampEase((upward - 0.961F) * 26.0F);
    float height = light.w > 1.0F ? 0.18F : light.w;
    float casing = lampEase((distance2 / max(height * height, 1.e-6F) - 2.5F) * 0.20F);
    return (0.18F * side + 0.82F * skirt) * pole * casing;
}

// Horizontal clearance from the nearest static probe to each wall, in
// cells. Ignore saturated rays: they encode a lower bound, not a wall.
// A blocker must be between both endpoints, never behind the source.
float lampWall(float source, float receiver, float positive, float negative) {
    float signX = receiver > source ? 1.0F : -1.0F;
    float reach = signX > 0.0F ? positive : negative;
    if (reach >= 1.0F || 3.0F * reach <= signX * source) return 1.0F;
    return 1.0F - lampEase((signX * receiver - 3.0F * reach - 0.025F) * 5.0F);
}

#ifdef NOVACORE_DAYLIGHT_FRAME
float lanternVisibility(vec4 lamp, vec3 source, vec3 point) {
    if (lamp.w <= 0.0 || !localIrradianceEnabled()) return 1.0;
    // One static-field read, only inside a lantern's radius. Anchor XZ
    // to the fixture to avoid crawling cell boundaries over the pavement.
    vec3 a = (source - local_irradiance.origin.xyz) / local_irradiance.spacing.xyz;
    vec3 b = (point - local_irradiance.origin.xyz) / local_irradiance.spacing.xyz;
    vec3 p = floor(vec3(a.x, 0.5 * (a.y + b.y), a.z) + 0.5);
    uvec3 size = local_irradiance.dimensions.xyz;
    if (any(lessThan(p, vec3(0.0))) || any(greaterThanEqual(p, vec3(size)))) return 1.0;
    uvec3 i = uvec3(p);
    uvec4 probe = local_irradiance.probes[i.x + size.x * (i.y + size.y * i.z)];
    if (probe.w < 0x01000000u) return 1.0;
    vec4 r = unpackUnorm4x8(probe.z);
    return lampWall(a.x - p.x, b.x - p.x, r.x, r.y) * lampWall(a.z - p.z, b.z - p.z, r.z, r.w);
}

// Distance from the sight ray to an opal capsule inside a frosted
// hexagonal shade. Local metres, Y up, Z points out through this pane.
// A parallel-sided thin sheet returns the ray to its incident direction.
float lanternTransmission(vec3 pane, vec3 view, float cosine, float blur) {
    float t = max(0.0F, (pane.x * view.x + pane.z * view.z) /
                         max(0.00001F, view.x * view.x + view.z * view.z));
    vec3 d = pane;
    d.y -= clamp(pane.y - t * view.y, -0.063F, 0.063F);
    d -= max(0.0F, dot(d, view)) * view;
    float miss = sqrt(dot(d, d));
    float core = lampEase(0.5F + (0.043F - miss) / blur);
    float frost = 1.0F / (1.0F + 190.0F * miss * miss);
    // IOR 1.5, Schlick F0=0.04. Effective optical depth of 3 mm opal
    // glass at normal incidence is 0.14. Refract inside the thin sheet.
    float grazing = 1.0F - clamp(cosine, 0.0F, 1.0F);
    float g2 = grazing * grazing;
    float transmit = 0.96F * (1.0F - g2 * g2 * grazing);
    float path = inversesqrt(1.0F - (1.0F - cosine * cosine) / 2.25F);
    return transmit * transmit * exp(-0.14F * path) * (8.5F * core + 1.1F * frost);
}

// The secondary UVs are in decimetres about (+64,-64) on the six panes
// only. Iron, trim and ordinary scenery have no optical response. Solve
// the enclosed light in the depth-tested pane, no framebuffer readback
// or extra transparent pass. Works even beyond the active light budget.
bool lanternPane(vec2 uv) {
    return abs(uv.x - 64.0) <= 0.78 && abs(uv.y + 64.0) <= 1.81;
}

vec3 lanternGlass(vec2 uv, vec3 p, vec3 n, vec3 eye, float power) {
    vec2 local = (uv - vec2(64.0, -64.0)) * 0.1;
    // At pane edges extrapolated helper UVs can fail the mask. Only the
    // frame-wide dusk test may precede the quad derivatives in either pass.
    vec2 dx = dFdx(local), dy = dFdy(local);
    vec3 px = dFdx(p), py = dFdy(p);
    if (!lanternPane(uv)) return vec3(0.0);
    vec3 view = eye - p;
    view *= inversesqrt(max(dot(view, view), 1e-20));
    vec3 u = px * dy.y - py * dx.y;
    u *= sign(dx.x * dy.y - dy.x * dx.y) * inversesqrt(max(dot(u,u), 1e-20));
    vec3 rise = cross(u, n);
    // 28 mm taper over 360 mm, projected onto the hexagon apothem.
    vec3 up = (rise + n * 0.0673575) * 0.997739;
    vec3 radial = cross(up, u);
    vec3 ray = vec3(dot(view, u), dot(view, up), dot(view, radial));
    vec3 pane = vec3(local, 0.120378 - local.y * 0.0673575);
    float blur = clamp(0.019 + max(length(dx), length(dy)), 0.019, 0.105);
    float light = lanternTransmission(pane, ray, dot(view, n), blur);
    return vec3(1.0, 0.53, 0.19) * (light * power);
}
#endif
