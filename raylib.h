#ifndef ZIRAN_RAYLIB_H
#define ZIRAN_RAYLIB_H

/* Portable software rendering and audio subset of the raylib 6.2 C interface. */
#include <stdio.h>
#include <stdarg.h>
#include <math.h>
#define PI 3.14159265358979323846f
#define DEG2RAD (PI / 180.0f)
#define RAD2DEG (180.0f / PI)
#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

typedef struct Vector2 {
  float x, y;
} Vector2;

typedef struct Vector3 {
  float x, y, z;
} Vector3;

typedef struct Vector4 {
  float x, y, z, w;
} Vector4;

typedef Vector4 Quaternion;

typedef struct Color {
  unsigned char r, g, b, a;
} Color;

typedef struct Rectangle {
  float x, y, width, height;
} Rectangle;

typedef struct BoundingBox {
  Vector3 min, max;
} BoundingBox;

typedef struct Camera2D {
  Vector2 offset, target;
  float rotation, zoom;
} Camera2D;

typedef struct Image {
  void *data;
  int width, height, mipmaps, format;
} Image;

#define LIGHTGRAY ((Color){200, 200, 200, 255})
#define GRAY ((Color){130, 130, 130, 255})
#define DARKGRAY ((Color){80, 80, 80, 255})
#define YELLOW ((Color){253, 249, 0, 255})
#define GOLD ((Color){255, 203, 0, 255})
#define ORANGE ((Color){255, 161, 0, 255})
#define PINK ((Color){255, 109, 194, 255})
#define RED ((Color){230, 41, 55, 255})
#define MAROON ((Color){190, 33, 55, 255})
#define GREEN ((Color){0, 228, 48, 255})
#define LIME ((Color){0, 158, 47, 255})
#define DARKGREEN ((Color){0, 117, 44, 255})
#define SKYBLUE ((Color){102, 191, 255, 255})
#define BLUE ((Color){0, 121, 241, 255})
#define DARKBLUE ((Color){0, 82, 172, 255})
#define PURPLE ((Color){200, 122, 255, 255})
#define VIOLET ((Color){135, 60, 190, 255})
#define DARKPURPLE ((Color){112, 31, 126, 255})
#define BEIGE ((Color){211, 176, 131, 255})
#define BROWN ((Color){127, 106, 79, 255})
#define DARKBROWN ((Color){76, 63, 47, 255})
#define WHITE ((Color){255, 255, 255, 255})
#define BLACK ((Color){0, 0, 0, 255})
#define BLANK ((Color){0, 0, 0, 0})
#define MAGENTA ((Color){255, 0, 255, 255})
#define RAYWHITE ((Color){245, 245, 245, 255})

static inline float zr_clamp(float v, float lo, float hi) {
  return v < lo ? lo : v > hi ? hi : v;
}

static inline float zr_square(float x) {
  return x * x;
}

static inline float zr_cross(Vector2 a, Vector2 b, Vector2 p) {
  return (b.x - a.x) * (p.y - a.y) - (b.y - a.y) * (p.x - a.x);
}

static inline Vector2 zr_turn(Vector2 p, float degrees) {
  float radians = degrees * 0.017453292519943295f;
  float s = sin(radians), c = cos(radians);
  return (Vector2){p.x * c - p.y * s, p.x * s + p.y * c};
}

static inline Vector2 GetWorldToScreen2D(Vector2 p, Camera2D camera) {
  Vector2 q =
      zr_turn((Vector2){p.x - camera.target.x, p.y - camera.target.y}, camera.rotation);
  return (Vector2){camera.offset.x + q.x * camera.zoom,
                   camera.offset.y + q.y * camera.zoom};
}

static inline Vector2 GetScreenToWorld2D(Vector2 p, Camera2D camera) {
  Vector2 q = zr_turn((Vector2){p.x - camera.offset.x, p.y - camera.offset.y},
                      -camera.rotation);
  return (Vector2){camera.target.x + q.x / camera.zoom,
                   camera.target.y + q.y / camera.zoom};
}

static inline bool CheckCollisionPointRec(Vector2 p, Rectangle r) {
  return p.x >= r.x && p.x < r.x + r.width && p.y >= r.y && p.y < r.y + r.height;
}

static inline bool CheckCollisionRecs(Rectangle a, Rectangle b) {
  return a.x < b.x + b.width && b.x < a.x + a.width && a.y < b.y + b.height &&
         b.y < a.y + a.height;
}

static inline Rectangle GetCollisionRec(Rectangle a, Rectangle b) {
  if (!CheckCollisionRecs(a, b)) {
    return (Rectangle){0};
  }
  float left = fmax(a.x, b.x), top = fmax(a.y, b.y);
  return (Rectangle){left, top, fmin(a.x + a.width, b.x + b.width) - left,
                     fmin(a.y + a.height, b.y + b.height) - top};
}

static inline bool CheckCollisionPointCircle(Vector2 p, Vector2 center, float r) {
  return zr_square(p.x - center.x) + zr_square(p.y - center.y) <= r * r;
}

static inline bool CheckCollisionCircles(Vector2 a, float ar, Vector2 b, float br) {
  return CheckCollisionPointCircle(a, b, ar + br);
}

static inline bool CheckCollisionCircleRec(Vector2 c, float radius, Rectangle r) {
  Vector2 nearest = {zr_clamp(c.x, r.x, r.x + r.width),
                     zr_clamp(c.y, r.y, r.y + r.height)};
  return CheckCollisionPointCircle(c, nearest, radius);
}

static inline bool CheckCollisionCircleLine(Vector2 c, float radius, Vector2 a,
                                            Vector2 b) {
  float x = b.x - a.x, y = b.y - a.y, len = x * x + y * y;
  float t = len ? zr_clamp(((c.x - a.x) * x + (c.y - a.y) * y) / len, 0, 1) : 0;
  return CheckCollisionPointCircle(c, (Vector2){a.x + x * t, a.y + y * t}, radius);
}

/* raylib tests the dominant axis and uses an open margin. */
static inline bool CheckCollisionPointLine(Vector2 point, Vector2 a, Vector2 b,
                                           int threshold) {
  float dx = b.x - a.x, dy = b.y - a.y;
  float area = (point.x - a.x) * dy - (point.y - a.y) * dx;
  if (fabs(area) >= threshold * fmax(fabs(dx), fabs(dy))) {
    return false;
  }
  if (fabs(dx) >= fabs(dy)) {
    return point.x >= fmin(a.x, b.x) && point.x <= fmax(a.x, b.x);
  }
  return point.y >= fmin(a.y, b.y) && point.y <= fmax(a.y, b.y);
}

static inline bool CheckCollisionPointTriangle(Vector2 p, Vector2 a, Vector2 b,
                                               Vector2 c) {
  float u = zr_cross(a, b, p), v = zr_cross(b, c, p), w = zr_cross(c, a, p);
  return (u > 0 && v > 0 && w > 0) || (u < 0 && v < 0 && w < 0);
}

static inline bool CheckCollisionPointPoly(Vector2 p, const Vector2 *points,
                                           int count) {
  bool contained = false;
  for (int i = 0, j = count - 1; i < count; j = i++) {
    Vector2 a = points[i], b = points[j];
    if ((a.y > p.y) != (b.y > p.y) &&
        p.x < a.x + (b.x - a.x) * (p.y - a.y) / (b.y - a.y)) {
      contained = !contained;
    }
  }
  return contained;
}

static inline bool CheckCollisionLines(Vector2 a, Vector2 b, Vector2 c, Vector2 d,
                                       Vector2 *point) {
  float den = (b.x - a.x) * (d.y - c.y) - (b.y - a.y) * (d.x - c.x);
  if (fabs(den) < 0.000001f) {
    return false;
  }
  float t = zr_cross(a, c, d) / den, u = zr_cross(a, c, b) / den;
  if (t < 0 || t > 1 || u < 0 || u > 1) {
    return false;
  }
  if (point) {
    *point = (Vector2){a.x + t * (b.x - a.x), a.y + t * (b.y - a.y)};
  }
  return true;
}

static inline bool CheckCollisionSpheres(Vector3 a, float ar, Vector3 b, float br) {
  return zr_square(a.x - b.x) + zr_square(a.y - b.y) + zr_square(a.z - b.z) <=
         zr_square(ar + br);
}

static inline bool CheckCollisionBoxes(BoundingBox a, BoundingBox b) {
  return a.min.x <= b.max.x && a.max.x >= b.min.x && a.min.y <= b.max.y &&
         a.max.y >= b.min.y && a.min.z <= b.max.z && a.max.z >= b.min.z;
}

static inline bool CheckCollisionBoxSphere(BoundingBox b, Vector3 center, float r) {
  Vector3 nearest = {zr_clamp(center.x, b.min.x, b.max.x),
                     zr_clamp(center.y, b.min.y, b.max.y),
                     zr_clamp(center.z, b.min.z, b.max.z)};
  return CheckCollisionSpheres(nearest, 0, center, r);
}

static inline Vector2 GetSplinePointLinear(Vector2 a, Vector2 b, float t) {
  return (Vector2){a.x + (b.x - a.x) * t, a.y + (b.y - a.y) * t};
}

static inline Vector2 GetSplinePointBezierQuadratic(Vector2 a, Vector2 b, Vector2 c,
                                                    float t) {
  return GetSplinePointLinear(GetSplinePointLinear(a, b, t),
                              GetSplinePointLinear(b, c, t), t);
}

static inline Vector2 GetSplinePointBezierCubic(Vector2 a, Vector2 b, Vector2 c,
                                                Vector2 d, float t) {
  return GetSplinePointLinear(GetSplinePointBezierQuadratic(a, b, c, t),
                              GetSplinePointBezierQuadratic(b, c, d, t), t);
}

static inline Vector2 zr_weighted(Vector2 a, Vector2 b, Vector2 c, Vector2 d, float w,
                                  float x, float y, float z) {
  return (Vector2){a.x * w + b.x * x + c.x * y + d.x * z,
                   a.y * w + b.y * x + c.y * y + d.y * z};
}

static inline Vector2 GetSplinePointBasis(Vector2 a, Vector2 b, Vector2 c, Vector2 d,
                                          float t) {
  float s = 1 - t, t2 = t * t, t3 = t2 * t;
  return zr_weighted(a, b, c, d, s * s * s / 6, (4 - 6 * t2 + 3 * t3) / 6,
                     (1 + 3 * t + 3 * t2 - 3 * t3) / 6, t3 / 6);
}

static inline Vector2 GetSplinePointCatmullRom(Vector2 a, Vector2 b, Vector2 c,
                                               Vector2 d, float t) {
  float t2 = t * t, t3 = t2 * t;
  return zr_weighted(a, b, c, d, (-t + 2 * t2 - t3) / 2, (2 - 5 * t2 + 3 * t3) / 2,
                     (t + 4 * t2 - 3 * t3) / 2, (t3 - t2) / 2);
}

#include "types.h"
#include "colors.h"
#include "image.h"
#include "random.h"
#include "text.h"
#include "unicode.h"
#include "files.h"
#include "data.h"
#include "directories.h"
#include "wave.h"
#include "compression.h"
#include "convert.h"
#include "painting.h"
#include "camera.h"
#include "mesh.h"
#include "input.h"
#include "timing.h"
#include "gestures.h"
#include "movement.h"
#include "blend.h"
#include "surface.h"
#include "raster.h"
#include "shapes.h"
#include "codecs.h"
#include "atlas.h"
#include "font.h"
#include "export.h"
#include "model.h"
#include "iqm.h"
#include "iqm_mesh.h"
#include "obj.h"
#include "parametric.h"
#include "cubicmap.h"
#ifdef ZIRAN_STDIO_H
#include "../audio/pcm-client.h"
#include "sound.h"
#include "stream.h"
#include "music.h"
#endif
#endif
