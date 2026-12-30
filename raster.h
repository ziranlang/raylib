/* Immediate-mode CPU rasterization for raylib's 2D and 3D primitives.
   Vertex batches are consumed in draw order at the current render target. */
enum { RL_LINES = 2, RL_TRIANGLES = 3, RL_QUADS = 4 };

typedef struct {
  Vector2 p, uv;
  Color tint;
  float z;
} zr_vertex;

static zr_vertex zr_vertices[4];
static int zr_count, zr_mode, zr_top;
static Vector2 zr_uv;
static Color zr_tint;
static unsigned int zr_texture_id;
static Matrix zr_stack[32];

static inline Matrix rlGetMatrixTransform(void) {
  return zr_top ? zr_stack[zr_top] : zr_MatrixIdentity();
}

static inline void rlPushMatrix(void) {
  if (zr_top < 31) {
    Matrix m = rlGetMatrixTransform();
    zr_top++;
    zr_stack[zr_top] = m;
  }
}

static inline void rlPopMatrix(void) {
  if (zr_top) {
    zr_top--;
  }
}

static inline void rlTranslatef(float x, float y, float z) {
  zr_stack[zr_top] =
      zr_MatrixMultiply(zr_MatrixTranslate(x, y, z), rlGetMatrixTransform());
}

static inline void rlScalef(float x, float y, float z) {
  zr_stack[zr_top] = zr_MatrixMultiply(zr_MatrixScale(x, y, z), rlGetMatrixTransform());
}

static inline void rlRotatef(float degrees, float x, float y, float z) {
  zr_stack[zr_top] = zr_MatrixMultiply(
      zr_MatrixRotate((Vector3){x, y, z}, degrees * DEG2RAD), rlGetMatrixTransform());
}

/* Complete primitives are submitted immediately in rlVertex3f. As with an
   rlgl batch boundary, incomplete vertices cannot enter the next batch. */
static inline void rlDrawRenderBatchActive(void) {
  zr_count = 0;
}

static inline void rlBegin(int mode) {
  zr_count = 0;
  zr_mode = mode;
}

static inline void rlEnd(void) {
  zr_count = 0;
  zr_mode = 0;
}

static inline void rlColor4ub(unsigned char r, unsigned char g, unsigned char b,
                              unsigned char a) {
  zr_tint = (Color){r, g, b, a};
}

static inline void rlColor3f(float r, float g, float b) {
  rlColor4ub(r * 255, g * 255, b * 255, 255);
}

static inline void rlTexCoord2f(float u, float v) {
  zr_uv = (Vector2){u, v};
}

static inline void rlSetTexture(unsigned int id) {
  zr_texture_id = id;
}

static inline unsigned char zr_composite(int source, int destination, int alpha,
                                         int dstAlpha, bool alphaChannel) {
  int value;
  switch (zr_blend_mode) {
  case BLEND_CUSTOM:
  case BLEND_CUSTOM_SEPARATE:
    value = zr_blend_channel(source, destination, alpha, dstAlpha, alphaChannel);
    break;
  case BLEND_ADDITIVE:
    value = (source * alpha + 127) / 255 + destination;
    break;
  case BLEND_MULTIPLIED:
    value = (source * destination + destination * (255 - alpha) + 127) / 255;
    break;
  case BLEND_ADD_COLORS:
    value = source + destination;
    break;
  case BLEND_SUBTRACT_COLORS:
    value = source - destination;
    break;
  case BLEND_ALPHA_PREMULTIPLY:
    value = source + (destination * (255 - alpha) + 127) / 255;
    break;
  default:
    // The normalized framebuffer rounds each product before addition.
    value = (source * alpha + 127) / 255 + (destination * (255 - alpha) + 127) / 255;
    break;
  }
  return value > 255 ? 255 : value < 0 ? 0 : value;
}

static inline int zr_wrap(int i, int n, int wrap) {
  if (wrap == TEXTURE_WRAP_MIRROR_CLAMP && i < 0) {
    i = -i - 1;
  }
  if (wrap == TEXTURE_WRAP_CLAMP || wrap == TEXTURE_WRAP_MIRROR_CLAMP) {
    return i < 0 ? 0 : i >= n ? n - 1 : i;
  }
  int cycle = wrap == TEXTURE_WRAP_REPEAT ? n : 2 * n;
  i %= cycle;
  if (i < 0) {
    i += cycle;
  }
  return i < n ? i : cycle - i - 1;
}

static inline Color zr_texel(zr_surface *tex, Image im, int x, int y) {
  x = zr_wrap(x, im.width, tex->wrap);
  y = zr_wrap(y, im.height, tex->wrap);
  return GetImageColor(im, x, tex->target ? im.height - 1 - y : y);
}

/* Texture samples are rounded to the nearest normalized byte. ColorLerp
 * intentionally truncates, so it cannot be used for the filtering steps. */
static inline Color zr_filter_lerp(Color a, Color b, float amount) {
  return (Color){a.r + (b.r - a.r) * amount + 0.5f, a.g + (b.g - a.g) * amount + 0.5f,
                 a.b + (b.b - a.b) * amount + 0.5f, a.a + (b.a - a.a) * amount + 0.5f};
}

static inline Color zr_sample_level(zr_surface *tex, Image im, float s, float t) {
  float u = s * im.width, v = t * im.height;
  if (tex->filter == TEXTURE_FILTER_POINT) {
    return zr_texel(tex, im, floor(u), floor(v));
  }
  u -= 0.5f;
  v -= 0.5f;
  int x = floor(u), y = floor(v);
  Color top =
      zr_filter_lerp(zr_texel(tex, im, x, y), zr_texel(tex, im, x + 1, y), u - x);
  Color bottom = zr_filter_lerp(zr_texel(tex, im, x, y + 1),
                                zr_texel(tex, im, x + 1, y + 1), u - x);
  return zr_filter_lerp(top, bottom, v - y);
}

static inline Image zr_next_level(Image im) {
  im.data = (unsigned char *)im.data + GetPixelDataSize(im.width, im.height, im.format);
  im.width = im.width > 1 ? im.width / 2 : 1;
  im.height = im.height > 1 ? im.height / 2 : 1;
  im.mipmaps--;
  return im;
}

static inline Color zr_sample_lod(zr_surface *tex, float s, float t, float lod) {
  Image im = tex->pixels;
  bool linear = tex->filter == TEXTURE_FILTER_TRILINEAR;
  if (!linear) {
    lod = floor(lod + 0.5f);
  }
  while (im.mipmaps > 1 && lod >= 1) {
    im = zr_next_level(im);
    lod--;
  }
  Color a = zr_sample_level(tex, im, s, t);
  if (!linear || im.mipmaps == 1 || lod <= 0) {
    return a;
  }
  Color b = zr_sample_level(tex, zr_next_level(im), s, t);
  return zr_filter_lerp(a, b, lod);
}

typedef struct {
  float lod, ds, dt;
  int taps;
} zr_footprint;

// The eigenvectors of the texture-coordinate gradient times its transpose
// give the axes of one screen pixel in texel space. Select a mip level from
// the short axis and spread samples along the long axis, up to the limit.
static inline zr_footprint zr_texture_footprint(zr_surface *tex, float sx, float tx,
                                                float sy, float ty) {
  zr_footprint fp = {0};
  float rho = fmax(hypot(sx, tx), hypot(sy, ty));
  if (tex->anisotropy > 1 && rho > 1) {
    double a = (double)sx * sx + (double)sy * sy, b = (double)sx * tx + (double)sy * ty,
           c = (double)tx * tx + (double)ty * ty;
    double high = (a + c + hypot(a - c, 2 * b)) * 0.5;
    double major = sqrt(high);
    double minor = fabs((double)sx * ty - (double)sy * tx) / major;
    rho = fmax(1.0, fmax(minor, major / tex->anisotropy));
    if (major > rho && isfinite(major)) {
      fp.taps = fmin(tex->anisotropy, ceil(major / rho));
      double u = a >= c ? high - c : b, v = a >= c ? b : high - a;
      double length = hypot(u, v);
      if (length > 0) {
        fp.ds = u * major / (length * tex->pixels.width * fp.taps);
        fp.dt = v * major / (length * tex->pixels.height * fp.taps);
      }
    }
  }
  if (rho > 1) {
    fp.lod = log(rho) / log(2.0);
  }
  return fp;
}

static inline Color zr_sample_texture(zr_surface *tex, float s, float t,
                                      const zr_footprint *fp) {
  if (!fp || fp->taps <= 1) {
    return zr_sample_lod(tex, s, t, fp ? fp->lod : 0);
  }
  int n = fp->taps, r = n / 2, g = n / 2, b = n / 2, a = n / 2;
  for (int i = 0; i < n; i++) {
    float offset = i - 0.5f * (n - 1);
    Color sample =
        zr_sample_lod(tex, s + offset * fp->ds, t + offset * fp->dt, fp->lod);
    r += sample.r;
    g += sample.g;
    b += sample.b;
    a += sample.a;
  }
  return (Color){r / n, g / n, b / n, a / n};
}

static int zr_eye;
typedef struct zr_program zr_program;
static zr_program *zr_current_program;
static inline Color zr_shade(zr_program *g, zr_surface *tex, float u, float v,
                             const zr_footprint *fp, Color tint);

/* Match the reference RGBA8 attachment's fixed-point blend. Expand an
 * 8-bit factor to 16 bits by repeating its byte, then round the high word.
 * Modulation takes place before this step and uses normalized floats. */
static inline unsigned zr_texture_product(unsigned value, unsigned factor) {
  return (value * factor * 257u + 32768u) >> 16;
}

static inline Color zr_texture_over(Color c, Color d) {
  unsigned a = c.a, b = 255 - a;
  return (Color){zr_texture_product(c.r, a) + zr_texture_product(d.r, b),
                 zr_texture_product(c.g, a) + zr_texture_product(d.g, b),
                 zr_texture_product(c.b, a) + zr_texture_product(d.b, b),
                 zr_texture_product(c.a, a) + zr_texture_product(d.a, b)};
}

static inline void zr_fragment(Image im, int x, int y, float z, Color c,
                               bool textured) {
  if (x < 0 || y < 0 || x >= im.width || y >= im.height || !im.data) {
    return;
  }
  if (zr_clipping && !CheckCollisionPointRec((Vector2){x, y}, zr_clip)) {
    return;
  }
  if (zr_stereo && (x < zr_eye * (im.width / 2) || x >= (zr_eye + 1) * (im.width / 2) ||
                    z < 0 || z > 1)) {
    return;
  }
  int index = y * im.width + x;
  if (zr_depth_test) {
    if (!zr_active && !zr_screen_depth) {
      size_t count = (size_t)im.width * im.height;
      zr_screen_depth = malloc(count * sizeof(float));
      if (!zr_screen_depth) {
        rlDisableDepthTest();
        TraceLog(LOG_ERROR, "Cannot allocate the screen depth buffer");
        return;
      }
      for (size_t i = 0; i < count; i++) {
        zr_screen_depth[i] = 1e30f;
      }
    }
    float *depth = zr_active ? zr_active->depth : zr_screen_depth;
    /* In the default orthographic view positive Z points toward the viewer.
       Camera and stereo projections already supply increasing distance. */
    if (!zr_space && !zr_stereo) {
      z = -z;
    } else if (z < 0) {
      return;
    }
    if (z > depth[index]) {
      return;
    }
    if (!zr_no_depth_write) {
      depth[index] = z;
    }
  }
  if (c.a != 255 || zr_blend_mode != BLEND_ALPHA) {
    Color dst = GetImageColor(im, x, y);
    if (textured && zr_blend_mode == BLEND_ALPHA &&
        im.format == PIXELFORMAT_UNCOMPRESSED_R8G8B8A8) {
      c = zr_texture_over(c, dst);
    } else {
      c.r = zr_composite(c.r, dst.r, c.a, dst.a, false);
      c.g = zr_composite(c.g, dst.g, c.a, dst.a, false);
      c.b = zr_composite(c.b, dst.b, c.a, dst.a, false);
      c.a = zr_composite(c.a, dst.a, c.a, dst.a, true);
    }
  }
  if (im.format == 7) {
    ((Color *)im.data)[index] = c;
  } else {
    SetPixelColor((unsigned char *)im.data + index * GetPixelDataSize(1, 1, im.format),
                  c, im.format);
  }
}

/* Cover pixel centers along the dominant axis. Adjacent segments share an
   endpoint, so the end of each interval is exclusive. */
static inline void zr_line(Image im, zr_vertex a, zr_vertex b) {
  float dx = b.p.x - a.p.x, dy = b.p.y - a.p.y;
  bool horizontal = fabs(dx) >= fabs(dy);
  float first = horizontal ? a.p.x : a.p.y, last = horizontal ? b.p.x : b.p.y;
  if (first == last) {
    return;
  }
  int lo = fmax(0, ceil(fmin(first, last) - 0.5f)),
      hi = fmin(horizontal ? im.width : im.height, ceil(fmax(first, last) - 0.5f));
  for (int i = lo; i < hi; i++) {
    float t = (i + 0.5f - first) / (last - first);
    int x = horizontal ? i : floor(a.p.x + dx * t - 0.00001f),
        y = horizontal ? floor(a.p.y + dy * t + 0.00001f) : i;
    Color col = ColorLerp(a.tint, b.tint, t);
    if (zr_current_program) {
      col = zr_shade(zr_current_program, zr_find(zr_texture_id),
                     a.uv.x + t * (b.uv.x - a.uv.x), a.uv.y + t * (b.uv.y - a.uv.y),
                     NULL, col);
    }
    zr_fragment(im, x, y, a.z + t * (b.z - a.z), col, false);
  }
}

static inline bool zr_edge(Vector2 from, Vector2 to) {
  return from.y > to.y || (from.y == to.y && from.x < to.x);
}

/* Both triangles of an axis-aligned textured quad share one UV plane.
 * Compute its gradients once in OpenGL viewport coordinates. In particular,
 * do not round two sets of barycentric weights at nearest-texel boundaries. */
typedef struct {
  float s, t, ds, dt;
} zr_uv_plane;

static inline float zr_window_coord(float pos, int size, bool flip) {
  float scale = (flip ? -2.0f : 2.0f) / size;
  float clip = (double)scale * pos + (flip ? 1.0f : -1.0f);
  return (clip + 1.0) * (0.5 * size);
}

static inline bool zr_quad_plane(Image im, const zr_vertex *v, zr_uv_plane *uv) {
  if (!zr_texture_id || zr_space || im.width <= 0 || im.height <= 0) {
    return false;
  }
  int i = v[0].p.y == v[1].p.y ? 0 : 1;
  const zr_vertex *a = &v[i], *b = &v[i + 1], *c = &v[i + 2], *d = &v[(i + 3) % 4];
  if (a->p.y != b->p.y || b->p.x != c->p.x || c->p.y != d->p.y || d->p.x != a->p.x ||
      a->uv.y != b->uv.y || b->uv.x != c->uv.x || c->uv.y != d->uv.y ||
      d->uv.x != a->uv.x) {
    return false;
  }
  float x = zr_window_coord(b->p.x, im.width, false);
  float y = zr_window_coord(b->p.y, im.height, true);
  float width = x - zr_window_coord(a->p.x, im.width, false);
  float height = zr_window_coord(c->p.y, im.height, true) - y;
  if (fabs(width * height) < 0.000001f) {
    return false;
  }
  float inverse = 1.0f / (width * height);
  uv->ds = (b->uv.x - a->uv.x) * (height * inverse);
  uv->dt = (c->uv.y - b->uv.y) * (width * inverse);
  uv->s = b->uv.x - uv->ds * (x - 0.5f);
  uv->t = b->uv.y - uv->dt * (y - 0.5f);
  return true;
}

static inline unsigned char zr_weighted_byte(unsigned char value,
                                             unsigned char weight) {
  // Exact round(value * weight / 255) with intermediates below 65536.
  unsigned short product = value * weight + 128;
  return (product + (product >> 8)) >> 8;
}

/* Normalized framebuffer modulation rounds to nearest, unlike ColorTint. */
static inline Color zr_modulate(Color c, Color tint) {
  return (Color){zr_weighted_byte(c.r, tint.r), zr_weighted_byte(c.g, tint.g),
                 zr_weighted_byte(c.b, tint.b), zr_weighted_byte(c.a, tint.a)};
}

static inline void zr_triangle(Image im, zr_vertex a, zr_vertex b, zr_vertex c,
                               const zr_uv_plane *plane) {
  float area = zr_cross(a.p, b.p, c.p);
  if (fabs(area) < 0.000001f) {
    return;
  }
  if (area > 0 && !zr_space) {
    return;
  }
  if (area < 0) {
    zr_vertex t = c;
    c = b;
    b = t;
    area = -area;
  }
  int x0 = fmax(0, floor(fmin(a.p.x, fmin(b.p.x, c.p.x)))),
      x1 = fmin(im.width, ceil(fmax(a.p.x, fmax(b.p.x, c.p.x))));
  int y0 = fmax(0, floor(fmin(a.p.y, fmin(b.p.y, c.p.y)))),
      y1 = fmin(im.height, ceil(fmax(a.p.y, fmax(b.p.y, c.p.y))));
  zr_surface *tex = zr_find(zr_texture_id);
  if (tex && !tex->pixels.data) {
    TraceLog(LOG_ERROR, "A texture kept in the window cannot be drawn in memory");
    return;
  }
  zr_footprint fp = {0};
  if (tex && (tex->pixels.mipmaps > 1 || tex->anisotropy > 1)) {
    float su = (b.uv.x - a.uv.x) * tex->pixels.width,
          sv = (c.uv.x - a.uv.x) * tex->pixels.width;
    float tu = (b.uv.y - a.uv.y) * tex->pixels.height,
          tv = (c.uv.y - a.uv.y) * tex->pixels.height;
    float bx = b.p.x - a.p.x, by = b.p.y - a.p.y, cx = c.p.x - a.p.x,
          cy = c.p.y - a.p.y;
    fp = zr_texture_footprint(tex, (su * cy - sv * by) / area,
                              (tu * cy - tv * by) / area, (sv * bx - su * cx) / area,
                              (tv * bx - tu * cx) / area);
  }
  bool solid = ColorIsEqual(a.tint, b.tint) && ColorIsEqual(a.tint, c.tint);
  for (int y = y0; y < y1; y++) {
    for (int x = x0; x < x1; x++) {
      Vector2 p = {x + 0.5f, y + 0.5f};
      float u = zr_cross(b.p, c.p, p), v = zr_cross(c.p, a.p, p),
            w = zr_cross(a.p, b.p, p);
      if (u < 0 || v < 0 || w < 0 || (u == 0 && !zr_edge(b.p, c.p)) ||
          (v == 0 && !zr_edge(c.p, a.p)) || (w == 0 && !zr_edge(a.p, b.p))) {
        continue;
      }
      u /= area;
      v /= area;
      w /= area;
      Color col = a.tint;
      if (!solid) {
        col.r = round(u * a.tint.r + v * b.tint.r + w * c.tint.r);
        col.g = round(u * a.tint.g + v * b.tint.g + w * c.tint.g);
        col.b = round(u * a.tint.b + v * b.tint.b + w * c.tint.b);
        col.a = round(u * a.tint.a + v * b.tint.a + w * c.tint.a);
      }
      if (tex || zr_current_program) {
        float s, q;
        if (plane) {
          s = (double)plane->ds * x + plane->s;
          q = (double)plane->dt * (im.height - 1 - y) + plane->t;
        } else {
          s = u * a.uv.x + v * b.uv.x + w * c.uv.x;
          q = u * a.uv.y + v * b.uv.y + w * c.uv.y;
        }
        col = zr_current_program ? zr_shade(zr_current_program, tex, s, q, &fp, col)
                                 : zr_modulate(zr_sample_texture(tex, s, q, &fp), col);
      }
      zr_fragment(im, x, y, u * a.z + v * b.z + w * c.z, col,
                  tex && !zr_current_program);
    }
  }
}

#include "remote.h"

static inline Color zr_over(Color src, Color dst, unsigned char inverse) {
  return (Color){src.r + zr_weighted_byte(dst.r, inverse),
                 src.g + zr_weighted_byte(dst.g, inverse),
                 src.b + zr_weighted_byte(dst.b, inverse),
                 src.a + zr_weighted_byte(dst.a, inverse)};
}

static inline void zr_alpha_span(Color *row, int width, Color src,
                                 unsigned char inverse) {
  int x = 0;
  // Use full groups of four pixels and a scalar tail without crossing a row.
  for (; x <= width - 4; x += 4) {
    for (int i = 0; i < 4; i++) {
      row[x + i] = zr_over(src, row[x + i], inverse);
    }
  }
  for (; x < width; x++) {
    row[x] = zr_over(src, row[x], inverse);
  }
}

#if defined(__SSE2__) && defined(__GNUC__) && !defined(ZR_PORTABLE)
#include <emmintrin.h>

// For p = 256q + r, floor((257p + 32768)/65536) equals
// (p + q + 128) >> 8 since r/256 cannot advance the integer sum.
static inline __m128i zr_blend_words(__m128i c, __m128i factor) {
  __m128i p = _mm_mullo_epi16(c, factor);
  return _mm_srli_epi16(
      _mm_add_epi16(_mm_add_epi16(p, _mm_srli_epi16(p, 8)), _mm_set1_epi16(128)), 8);
}

static inline __m128i zr_tinted_pair(__m128i c, __m128i d, __m128i tint) {
  // Tint rounds after adding the bias, before extracting the high byte.
  __m128i p = _mm_add_epi16(_mm_mullo_epi16(c, tint), _mm_set1_epi16(128));
  c = _mm_mulhi_epu16(p, _mm_set1_epi16(257));
  __m128i alpha = _mm_shufflehi_epi16(_mm_shufflelo_epi16(c, 255), 255);
  return _mm_add_epi16(zr_blend_words(c, alpha),
                       zr_blend_words(d, _mm_sub_epi16(_mm_set1_epi16(255), alpha)));
}
#endif

/* Point samples on an axis-aligned quad are separable. Keep the same
 * float rounding as zr_triangle and zr_sample_level at texel boundaries.
 * Bound the column table independently of the framebuffer width. */
static inline void zr_texture_spans(Image im, zr_surface *tex, const zr_uv_plane *uv,
                                    Color tint, int left, int top, int right,
                                    int bottom) {
  Image src = tex->pixels;
  bool white = ColorIsEqual(tint, WHITE);
  int columns[128];
  while (left < right) {
    int count = right - left;
    if (count > 128) {
      count = 128;
    }
    for (int i = 0; i < count; i++) {
      float s = (double)uv->ds * (left + i) + uv->s;
      float u = s * src.width;
      columns[i] = zr_wrap(floor(u), src.width, tex->wrap);
    }
#if defined(__SSE2__) && defined(__GNUC__) && !defined(ZR_PORTABLE)
    bool linear = true;
    for (int i = 1; i < count; i++) {
      if (columns[i] != columns[0] + i) {
        linear = false;
        break;
      }
    }
    __m128i weights =
        _mm_setr_epi16(tint.r, tint.g, tint.b, tint.a, tint.r, tint.g, tint.b, tint.a);
#endif
    for (int y = top; y < bottom; y++) {
      float t = (double)uv->dt * (im.height - 1 - y) + uv->t;
      float v = t * src.height;
      int sy = zr_wrap(floor(v), src.height, tex->wrap);
      if (tex->target) {
        sy = src.height - 1 - sy;
      }
      const Color *from = (const Color *)src.data + sy * src.width;
      Color *row = (Color *)im.data + y * im.width + left;
      int i = 0;
#if defined(__SSE2__) && defined(__GNUC__) && !defined(ZR_PORTABLE)
      if (!white && src.data != im.data) {
        const __m128i zero = _mm_setzero_si128();
        for (; i <= count - 4; i += 4) {
          __m128i c, d;
          if (linear) {
            memcpy(&c, from + columns[i], 16);
          } else {
            Color samples[4] = {from[columns[i]], from[columns[i + 1]],
                                from[columns[i + 2]], from[columns[i + 3]]};
            memcpy(&c, samples, 16);
          }
          memcpy(&d, row + i, 16);
          __m128i lo = zr_tinted_pair(_mm_unpacklo_epi8(c, zero),
                                      _mm_unpacklo_epi8(d, zero), weights);
          __m128i hi = zr_tinted_pair(_mm_unpackhi_epi8(c, zero),
                                      _mm_unpackhi_epi8(d, zero), weights);
          __m128i result = _mm_packus_epi16(lo, hi);
          memcpy(row + i, &result, 16);
        }
      }
#endif
      for (; i < count; i++) {
        Color c = from[columns[i]];
        if (!white) {
          c = zr_modulate(c, tint);
        }
        if (c.a == 255) {
          row[i] = c;
        } else if (c.a) {
          row[i] = zr_texture_over(c, row[i]);
        }
      }
    }
    left += count;
  }
}

/* The default white shape texture has no surface. For uniform axis-aligned
 * quads, cover each pixel center once without traversing both triangles. */
static inline bool zr_rectangle(Image im, const zr_vertex *v) {
  if (zr_current_program || zr_depth_test || zr_space || zr_stereo ||
      zr_blend_mode != BLEND_ALPHA || !im.data ||
      im.format != PIXELFORMAT_UNCOMPRESSED_R8G8B8A8) {
    return false;
  }
  Vector2 a = v[0].p, b = v[1].p, c = v[2].p, d = v[3].p;
  Color color = v[0].tint;
  if (a.x != b.x || b.y != c.y || c.x != d.x || d.y != a.y ||
      !(a.x < c.x && a.y < c.y) || (c.x - a.x) * (c.y - a.y) < 0.000001f ||
      !ColorIsEqual(color, v[1].tint) || !ColorIsEqual(color, v[2].tint) ||
      !ColorIsEqual(color, v[3].tint)) {
    return false;
  }
  if (!color.a) {
    return true;
  }
  double left = fmax(0, ceil(a.x - 0.5)), top = fmax(0, ceil(a.y - 0.5));
  double right = fmin(im.width, ceil(c.x - 0.5)),
         bottom = fmin(im.height, ceil(c.y - 0.5));
  if (zr_clipping) {
    left = fmax(left, zr_clip.x);
    top = fmax(top, zr_clip.y);
    right = fmin(right, zr_clip.x + zr_clip.width);
    bottom = fmin(bottom, zr_clip.y + zr_clip.height);
  }
  if (left >= right || top >= bottom) {
    return true;
  }
  if (zr_texture_id != 1) {
    zr_surface *tex = zr_find(zr_texture_id);
    zr_uv_plane uv;
    if (!tex || !tex->pixels.data || tex->filter != TEXTURE_FILTER_POINT ||
        tex->anisotropy > 1 || tex->pixels.mipmaps != 1 ||
        tex->pixels.format != PIXELFORMAT_UNCOMPRESSED_R8G8B8A8 ||
        tex->pixels.data == im.data || !zr_quad_plane(im, v, &uv)) {
      return false;
    }
    zr_texture_spans(im, tex, &uv, color, left, top, right, bottom);
    return true;
  }
  int width = (int)right - (int)left;
  // As in zr_composite, round the two products independently, including alpha.
  unsigned alpha = color.a, inverse = 255 - alpha;
  Color src = {(color.r * alpha + 127) / 255, (color.g * alpha + 127) / 255,
               (color.b * alpha + 127) / 255, (alpha * alpha + 127) / 255};
  for (int y = (int)top; y < (int)bottom; y++) {
    Color *row = (Color *)im.data + y * im.width + (int)left;
    if (alpha == 255) {
      for (int x = 0; x < width; x++) {
        row[x] = color;
      }
    } else {
      zr_alpha_span(row, width, src, inverse);
    }
  }
  return true;
}

static inline void zr_submit(Image im, const zr_vertex *vertices) {
  if (zr_remote_submit(vertices) ||
      (zr_mode == RL_QUADS && zr_rectangle(im, vertices))) {
    return;
  }
  if (zr_mode == RL_LINES) {
    zr_line(im, vertices[0], vertices[1]);
  } else {
    zr_uv_plane uv;
    const zr_uv_plane *plane =
        zr_mode == RL_QUADS && zr_quad_plane(im, vertices, &uv) ? &uv : NULL;
    zr_triangle(im, vertices[0], vertices[1], vertices[2], plane);
    if (zr_mode == RL_QUADS) {
      zr_triangle(im, vertices[0], vertices[2], vertices[3], plane);
    }
  }
}

/* Clip in homogeneous coordinates before dividing by w. A triangle gains
 * at most one vertex per frustum plane. Lines keep their two endpoints. */
typedef struct zr_clip_vertex {
  Quaternion pos;
  Vector2 uv;
  Color tint;
} zr_clip_vertex;

static inline float zr_plane_distance(Quaternion p, int plane) {
  float coord = plane < 2 ? p.x : plane < 4 ? p.y : p.z;
  return plane % 2 ? p.w - coord : p.w + coord;
}

static inline zr_clip_vertex zr_intersect(zr_clip_vertex a, zr_clip_vertex b, float t) {
  Quaternion p = a.pos, q = b.pos;
  return (zr_clip_vertex){
      {p.x + (q.x - p.x) * t, p.y + (q.y - p.y) * t, p.z + (q.z - p.z) * t,
       p.w + (q.w - p.w) * t},
      {a.uv.x + (b.uv.x - a.uv.x) * t, a.uv.y + (b.uv.y - a.uv.y) * t},
      zr_filter_lerp(a.tint, b.tint, t)};
}

static inline void zr_eye_primitive(Image im, int eye, int first, int second,
                                    int third) {
  bool line = third < 0;
  int count = line ? 2 : 3;
  int index[] = {first, second, third};
  zr_clip_vertex a[9], b[9];
  for (int i = 0; i < count; i++) {
    zr_vertex v = zr_vertices[index[i]];
    Quaternion pos = {v.p.x, v.p.y, v.z, 1};
    pos = zr_QuaternionTransform(pos, zr_eyes.viewOffset[eye]);
    pos = zr_QuaternionTransform(pos, zr_eyes.projection[eye]);
    a[i] = (zr_clip_vertex){pos, v.uv, v.tint};
  }
  for (int plane = 0; plane < 6; plane++) {
    int n = 0;
    for (int i = 0; i < count; i++) {
      int prev = i ? i - 1 : count - 1;
      float x = zr_plane_distance(a[prev].pos, plane),
            y = zr_plane_distance(a[i].pos, plane);
      if ((i || !line) && (x < 0) != (y < 0)) {
        b[n++] = zr_intersect(a[prev], a[i], x / (x - y));
      }
      if (y >= 0) {
        b[n++] = a[i];
      }
    }
    if (n < (line ? 2 : 3)) {
      return;
    }
    count = n;
    memcpy(a, b, count * sizeof(zr_clip_vertex));
  }
  zr_vertex projected[9];
  for (int i = 0; i < count; i++) {
    Quaternion pos = a[i].pos;
    if (!(pos.w > 0)) {
      return;
    }
    Vector2 point = {(im.width / 2) * (eye + (pos.x / pos.w + 1) * 0.5f),
                     im.height * (1 - pos.y / pos.w) * 0.5f};
    projected[i] = (zr_vertex){point, a[i].uv, a[i].tint, (pos.z / pos.w + 1) * 0.5f};
  }
  if (line) {
    zr_line(im, projected[0], projected[1]);
  } else {
    for (int i = 2; i < count; i++) {
      zr_triangle(im, projected[0], projected[i - 1], projected[i], NULL);
    }
  }
}

static inline void zr_submit_stereo(Image im) {
  if (!zr_active) {
    zr_screen_local();
  }
  for (int eye = 0; eye < 2; eye++) {
    zr_eye = eye;
    zr_eye_primitive(im, eye, 0, 1, zr_mode == RL_LINES ? -1 : 2);
    if (zr_mode == RL_QUADS) {
      zr_eye_primitive(im, eye, 0, 2, 3);
    }
  }
}

static inline void rlVertex3f(float x, float y, float z) {
  if (!zr_mode) {
    return;
  }
  Image im = zr_canvas();
  Vector3 v = {x, y, z};
  if (zr_top) {
    v = zr_Vector3Transform(v, rlGetMatrixTransform());
  }
  Vector2 p = {v.x, v.y};
  float depth = v.z;
  if (zr_camera) {
    p = GetWorldToScreen2D(p, zr_view);
  }
  if (zr_stereo) {
    if (zr_space) {
      v = zr_Vector3Transform(v, GetCameraMatrix(zr_view3));
    } else {
      v.x = p.x;
      v.y = p.y;
    }
    p = (Vector2){v.x, v.y};
    depth = v.z;
  } else if (zr_space) {
    p = GetWorldToScreenEx(v, zr_view3, im.width, im.height);
    depth = zr_Vector3DotProduct(
        zr_Vector3Subtract(v, zr_view3.position),
        zr_Vector3Normalize(zr_Vector3Subtract(zr_view3.target, zr_view3.position)));
  }
  zr_vertices[zr_count] = (zr_vertex){p, zr_uv, zr_tint, depth};
  zr_count++;
  if (zr_count == zr_mode) {
    zr_count = 0;
    if (zr_stereo) {
      zr_submit_stereo(im);
    } else {
      zr_submit(im, zr_vertices);
    }
  }
}

static inline void rlVertex2f(float x, float y) {
  rlVertex3f(x, y, 0);
}
