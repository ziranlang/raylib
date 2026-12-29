/* RGBA conversions use packed bytes in red-to-alpha order. */
static inline int ColorToInt(Color c) {
  return (int)(((uint32_t)c.r << 24) | ((uint32_t)c.g << 16) | ((uint32_t)c.b << 8) |
               c.a);
}

static inline Color GetColor(unsigned int value) {
  return (Color){value >> 24, value >> 16, value >> 8, value};
}

static inline bool ColorIsEqual(Color a, Color b) {
  return a.r == b.r && a.g == b.g && a.b == b.b && a.a == b.a;
}

static inline Vector4 ColorNormalize(Color c) {
  return (Vector4){c.r / 255.0f, c.g / 255.0f, c.b / 255.0f, c.a / 255.0f};
}

static inline Color ColorFromNormalized(Vector4 v) {
  return (Color){v.x * 255, v.y * 255, v.z * 255, v.w * 255};
}

static inline Color ColorAlpha(Color c, float alpha) {
  c.a = (unsigned char)(255 * zr_clamp(alpha, 0, 1));
  return c;
}

static inline Color Fade(Color c, float alpha) {
  return ColorAlpha(c, alpha);
}

static inline Color ColorTint(Color a, Color b) {
  return (Color){a.r * b.r / 255, a.g * b.g / 255, a.b * b.b / 255, a.a * b.a / 255};
}

static inline Color ColorLerp(Color a, Color b, float factor) {
  float t = zr_clamp(factor, 0, 1);
  /* Round the interpolated components to float before byte conversion. */
  Vector4 mixed = {a.r + (b.r - a.r) * t, a.g + (b.g - a.g) * t, a.b + (b.b - a.b) * t,
                   a.a + (b.a - a.a) * t};
  return (Color){mixed.x, mixed.y, mixed.z, mixed.w};
}

static inline Color ColorBrightness(Color c, float factor) {
  Color target = factor < 0 ? BLACK : WHITE;
  target.a = c.a;
  return ColorLerp(c, target, fabs(factor));
}

static inline unsigned char zr_contrast(float channel, float scale) {
  return (unsigned char)zr_clamp((channel - 127.5f) * scale + 127.5f, 0, 255);
}

static inline Color ColorContrast(Color c, float contrast) {
  float k = zr_square(1 + zr_clamp(contrast, -1, 1));
  return (Color){zr_contrast(c.r, k), zr_contrast(c.g, k), zr_contrast(c.b, k), c.a};
}

// Raylib 6.2 alpha blending uses 8-bit fixed-point weights. ColorTint
// uses division by 255 and can differ by one level on intermediate colors.
static inline Color zr_blend_tint(Color src, Color tint) {
  return (Color){(src.r * (tint.r + 1)) >> 8, (src.g * (tint.g + 1)) >> 8,
                 (src.b * (tint.b + 1)) >> 8, (src.a * (tint.a + 1)) >> 8};
}

static inline Color ColorAlphaBlend(Color dst, Color src, Color tint) {
  src = zr_blend_tint(src, tint);
  if (src.a == 0) {
    return dst;
  }
  if (src.a == 255) {
    return src;
  }
  unsigned weight = src.a + 1, remaining = 256 - weight;
  unsigned alpha = (weight * 256 + dst.a * remaining) >> 8;
  Color out = {0, 0, 0, alpha};
  if (alpha) {
    out.r = ((src.r * weight * 256 + dst.r * dst.a * remaining) / alpha) >> 8;
    out.g = ((src.g * weight * 256 + dst.g * dst.a * remaining) / alpha) >> 8;
    out.b = ((src.b * weight * 256 + dst.b * dst.a * remaining) / alpha) >> 8;
  }
  return out;
}

static inline Vector3 ColorToHSV(Color color) {
  Vector4 c = ColorNormalize(color);
  float hi = fmax(c.x, fmax(c.y, c.z)), lo = fmin(c.x, fmin(c.y, c.z));
  float span = hi - lo, hue = 0;
  if (span > 0) {
    if (hi == c.x) {
      hue = (c.y - c.z) / span;
    } else if (hi == c.y) {
      hue = 2 + (c.z - c.x) / span;
    } else {
      hue = 4 + (c.x - c.y) / span;
    }
    hue *= 60;
    if (hue < 0) {
      hue += 360;
    }
  }
  return (Vector3){hue, hi ? span / hi : 0, hi};
}

static inline Color ColorFromHSV(float hue, float saturation, float value) {
  float h = fmod(hue, 360) / 60;
  if (h < 0) {
    h += 6;
  }
  float c = value * saturation, x = c * (1 - fabs(fmod(h, 2) - 1)), m = value - c;
  float r = h < 1 || h >= 5 ? c : h < 2 || h >= 4 ? x : 0;
  float g = h < 1 ? x : h < 3 ? c : h < 4 ? x : 0;
  float b = h < 2 ? 0 : h < 3 ? x : h < 5 ? c : x;
  return ColorFromNormalized((Vector4){r + m, g + m, b + m, 1});
}
