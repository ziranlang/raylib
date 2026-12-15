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

static int zr_blend_mode;

static inline void BeginBlendMode(int mode) {
  if (mode >= BLEND_ALPHA && mode <= BLEND_ALPHA_PREMULTIPLY) {
    zr_blend_mode = mode;
  }
}

static inline void EndBlendMode(void) {
  zr_blend_mode = BLEND_ALPHA;
}

static inline unsigned char zr_composite(int source, int destination, int alpha) {
  int value;
  switch (zr_blend_mode) {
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
    value = (source * alpha + destination * (255 - alpha) + 127) / 255;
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

static inline Color zr_sample_texture(zr_surface *tex, float s, float t, float lod) {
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

static inline void zr_fragment(Image im, int x, int y, float z, Color c) {
  if (x < 0 || y < 0 || x >= im.width || y >= im.height || !im.data) {
    return;
  }
  if (zr_clipping && !CheckCollisionPointRec((Vector2){x, y}, zr_clip)) {
    return;
  }
  int index = y * im.width + x;
  if (zr_space && zr_active) {
    if (z < 0 || z >= zr_active->depth[index]) {
      return;
    }
    zr_active->depth[index] = z;
  }
  if (c.a != 255 || zr_blend_mode != BLEND_ALPHA) {
    Color dst = GetImageColor(im, x, y);
    c.r = zr_composite(c.r, dst.r, c.a);
    c.g = zr_composite(c.g, dst.g, c.a);
    c.b = zr_composite(c.b, dst.b, c.a);
    c.a = zr_composite(c.a, dst.a, c.a);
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
    zr_fragment(im, x, y, a.z + t * (b.z - a.z), ColorLerp(a.tint, b.tint, t));
  }
}

static inline bool zr_edge(Vector2 from, Vector2 to) {
  return from.y > to.y || (from.y == to.y && from.x < to.x);
}

static inline void zr_triangle(Image im, zr_vertex a, zr_vertex b, zr_vertex c) {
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
  float lod = 0;
  if (tex && tex->pixels.mipmaps > 1) {
    float su = (b.uv.x - a.uv.x) * tex->pixels.width,
          sv = (c.uv.x - a.uv.x) * tex->pixels.width;
    float tu = (b.uv.y - a.uv.y) * tex->pixels.height,
          tv = (c.uv.y - a.uv.y) * tex->pixels.height;
    float bx = b.p.x - a.p.x, by = b.p.y - a.p.y, cx = c.p.x - a.p.x,
          cy = c.p.y - a.p.y;
    float rho = fmax(hypot(su * cy - sv * by, tu * cy - tv * by),
                     hypot(sv * bx - su * cx, tv * bx - tu * cx)) /
                area;
    if (rho > 1) {
      lod = log(rho) / log(2.0);
    }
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
      if (tex) {
        float s = u * a.uv.x + v * b.uv.x + w * c.uv.x,
              q = u * a.uv.y + v * b.uv.y + w * c.uv.y;
        col = ColorTint(zr_sample_texture(tex, s, q, lod), col);
      }
      zr_fragment(im, x, y, u * a.z + v * b.z + w * c.z, col);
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
  if (zr_space) {
    p = GetWorldToScreenEx(v, zr_view3, im.width, im.height);
    depth = zr_Vector3DotProduct(
        zr_Vector3Subtract(v, zr_view3.position),
        zr_Vector3Normalize(zr_Vector3Subtract(zr_view3.target, zr_view3.position)));
  }
  zr_vertices[zr_count] = (zr_vertex){p, zr_uv, zr_tint, depth};
  zr_count++;
  if (zr_count == zr_mode) {
    zr_count = 0;
    if (zr_mode == RL_LINES) {
      zr_line(im, zr_vertices[0], zr_vertices[1]);
    } else {
      zr_triangle(im, zr_vertices[0], zr_vertices[1], zr_vertices[2]);
      if (zr_mode == RL_QUADS) {
        zr_triangle(im, zr_vertices[0], zr_vertices[2], zr_vertices[3]);
      }
    }
  }
}

static inline void rlVertex2f(float x, float y) {
  rlVertex3f(x, y, 0);
}
