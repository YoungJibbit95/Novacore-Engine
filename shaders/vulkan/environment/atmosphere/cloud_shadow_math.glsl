// Scalar pieces shared with the CPU contract test. The 1000-unit virtual
// layer makes broad, soft patches, and fades out for geometry above it.
float cloudWindX(float seconds) { return seconds * 0.0625F; }
float cloudWindY(float seconds) { return seconds * 0.03125F; }

float cloudShadowHeight(float worldY) {
    return clamp(1.0F - worldY * 0.001F, 0.0F, 1.0F);
}

float cloudShadowVisibility(float density, float cover, float sunY, float height) {
    float horizon = clamp((sunY - 0.03F) / 0.17F, 0.0F, 1.0F);
    horizon = horizon * horizon * (3.0F - 2.0F * horizon);
    return 1.0F - 0.24F * clamp(density, 0.0F, 1.0F)
        * clamp(cover, 0.0F, 1.0F) * horizon * clamp(height * 4.0F, 0.0F, 1.0F);
}
