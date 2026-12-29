/* Integer source coordinates and a floating-point blend oracle, independent
 * of the renderer's normalized UV plane and integer compositing arithmetic. */
#define ZIRAN_RAYLIB_OFFSCREEN
#ifdef RAYLIB_REFERENCE
#include <raylib.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static RenderTexture2D framebuffer;
#else
#include "../raylib.h"
#endif
#ifdef TEXTURE_TIMING
#include <time.h>
#endif

static Color expected[320 * 180];
static Color background = {63, 48, 107, 81};

// The pinned release on the private Linux display blends with 16-bit
// factors. For example, destination 152 at source alpha 26 contributes 136.
static int channel(int s, int d, double alpha) {
  return (int)round(s * alpha * 65535.0 / 65536) +
         (int)round(d * (1 - alpha) * 65535.0 / 65536);
}

static void model(Image src, Rectangle rec, int dx, int dy, int scale, Color tint,
                  Rectangle clip) {
  int width = GetScreenWidth(), height = GetScreenHeight();
  int w = fabs(rec.width), h = fabs(rec.height);
  for (int j = 0; j < h * scale; j++) {
    int y = dy + j;
    if (y < 0 || y >= height || y < clip.y || y >= clip.y + clip.height) {
      continue;
    }
    int sy = rec.y + (rec.height < 0 ? h - 1 - j / scale : j / scale);
    sy = (sy + src.height) % src.height;
    for (int i = 0; i < w * scale; i++) {
      int x = dx + i;
      if (x < 0 || x >= width || x < clip.x || x >= clip.x + clip.width) {
        continue;
      }
      int sx = rec.x + (rec.width < 0 ? w - 1 - i / scale : i / scale);
      sx = (sx + src.width) % src.width;
      Color s = ((Color *)src.data)[sy * src.width + sx];
      Color *p = &expected[y * width + x];
      int a = (s.a * tint.a + 127) / 255;
      double weight = a / 255.0;
      *p = (Color){channel((s.r * tint.r + 127) / 255, p->r, weight),
                   channel((s.g * tint.g + 127) / 255, p->g, weight),
                   channel((s.b * tint.b + 127) / 255, p->b, weight),
                   channel(a, p->a, weight)};
    }
  }
}

static void check(int step) {
#ifdef RAYLIB_REFERENCE
  EndTextureMode();
  Image actual = LoadImageFromTexture(framebuffer.texture);
  ImageFlipVertical(&actual);
  BeginTextureMode(framebuffer);
#else
  Image actual = LoadImageFromScreen();
#endif
  if (!actual.data || actual.width != GetScreenWidth() ||
      actual.height != GetScreenHeight() ||
      memcmp(actual.data, expected, actual.width * actual.height * 4)) {
    printf("texture mismatch at %d\n", step);
    for (int k = 0; actual.data && k < actual.width * actual.height; k++) {
      Color p = ((Color *)actual.data)[k], q = expected[k];
      if (memcmp(&p, &q, 4)) {
        printf("pixel %d actual %d %d %d %d expected %d %d %d %d\n", k, p.r, p.g, p.b,
               p.a, q.r, q.g, q.b, q.a);
        break;
      }
    }
    fflush(stdout);
    abort();
  }
  UnloadImage(actual);
}

static Image pattern(int width, int height, int mode) {
  Image im = GenImageColor(width, height, BLANK);
  for (int i = 0; i < width * height; i++) {
    int alpha = mode == 0 ? 255 : mode == 1 ? (i % 5 ? 255 : 0) : i % 256;
    ((Color *)im.data)[i] = (Color){i * 23, i * 71, i * 191, alpha};
  }
  return im;
}

static void reset(void) {
  ClearBackground(background);
  for (int i = 0; i < GetScreenWidth() * GetScreenHeight(); i++) {
    expected[i] = background;
  }
}

static void edges(void) {
  SetConfigFlags(FLAG_WINDOW_HIDDEN);
  InitWindow(37, 23, "Texture edges");
  RenderTexture2D target = LoadRenderTexture(19, 15);
#ifdef RAYLIB_REFERENCE
  framebuffer = LoadRenderTexture(37, 23);
  BeginTextureMode(framebuffer);
#endif
  Image src = pattern(19, 15, 2);
  Texture2D texture = LoadTextureFromImage(src);
  reset();
  for (int i = 0; i < 32; i++) {
    int x = i * 11 % 49 - 9, y = i * 7 % 33 - 6, scale = 1 + (i / 4) % 2;
    Rectangle rec = {i % 8 - 2, i % 7 - 1, i % 2 ? -17 : 17, i % 4 < 2 ? 13 : -13};
    Rectangle clip = i % 3 ? (Rectangle){0, 0, 37, 23} : (Rectangle){4, 2, 21, 17};
    Color tint = i % 5 ? WHITE : (Color){97, 233, 171, 159};
    BeginScissorMode(clip.x, clip.y, clip.width, clip.height);
    DrawTexturePro(texture, rec, (Rectangle){x, y, 17 * scale, 13 * scale},
                   (Vector2){0}, 0, tint);
    EndScissorMode();
    model(src, rec, x, y, scale, tint, clip);
    check(i);
  }
  Color extremes[] = {{0, 255, 1, 0},
                      {255, 0, 254, 1},
                      {1, 254, 0, 128},
                      {0, 1, 255, 254},
                      {255, 0, 255, 255}};
  for (int i = 0; i < 5; i++) {
    for (int scale = 1; scale <= 2; scale++) {
      reset();
      Rectangle clip = {3, 1, 25, 19}, rec = {0, 0, 19, 15};
      BeginScissorMode(3, 1, 25, 19);
      DrawTexturePro(texture, rec, (Rectangle){-1, 2, 19 * scale, 15 * scale},
                     (Vector2){0}, 0, extremes[i]);
      EndScissorMode();
      model(src, rec, -1, 2, scale, extremes[i], clip);
      check(40 + i * 2 + scale);
    }
  }
  UpdateTexture(target.texture, src.data);
  SetTextureFilter(target.texture, TEXTURE_FILTER_POINT);
  DrawTexture(target.texture, 3, 4, WHITE);
  model(src, (Rectangle){0, 0, 19, 15}, 3, 4, 1, WHITE, (Rectangle){0, 0, 37, 23});
  check(32);
  // Half a turn exercises the triangle path with the same texel and blend rules.
  Color tint = {201, 97, 155, 183};
  DrawTexturePro(texture, (Rectangle){0, 0, 19, 15}, (Rectangle){23, 17, 19, 15},
                 (Vector2){0}, 180, tint);
  model(src, (Rectangle){0, 0, -19, -15}, 4, 2, 1, tint, (Rectangle){0, 0, 37, 23});
  check(34);
  UnloadRenderTexture(target);
#ifdef RAYLIB_REFERENCE
  EndTextureMode();
  UnloadRenderTexture(framebuffer);
#endif
  UnloadTexture(texture);
  UnloadImage(src);
  CloseWindow();
}

#if defined(TEXTURE_TIMING) || defined(RAYLIB_REFERENCE)
static void mixed(Image src, Texture2D tex, int i, bool oracle) {
  int x = i * 37 % 320 - 63, y = i * 17 % 180 - 31, scale = i % 3 == 0 ? 2 : 1;
  Color tint = i % 4 == 0 ? WHITE : (Color){201, i * 19, 155, 183};
  Rectangle rec = {0, 0, i % 5 ? 128 : -128, 64}, clip = {7, 5, 301, 163};
  if (oracle) {
    model(src, rec, x, y, scale, tint, clip);
    return;
  }
  BeginScissorMode(7, 5, 301, 163);
  DrawTexturePro(tex, rec, (Rectangle){x, y, 128 * scale, 64 * scale}, (Vector2){0}, 0,
                 tint);
  EndScissorMode();
}

static void batch(int mode) {
  Image src = pattern(128, 64, mode);
  Texture2D tex = LoadTextureFromImage(src);
  Color tint = mode == 2 ? (Color){201, 97, 155, 183} : WHITE;
  reset();
  for (int i = 0; i < 80; i++) {
    if (mode == 3) {
      mixed(src, tex, i, true);
      continue;
    }
    model(src, (Rectangle){0, 0, 128, 64}, i * 37 % 320 - 63, i * 17 % 180 - 31, 1,
          tint, (Rectangle){0, 0, 320, 180});
  }
#ifdef TEXTURE_TIMING
  int trials = 8;
#else
  int trials = 1;
#endif
  for (int trial = 0; trial < trials; trial++) {
    ClearBackground(background);
#ifdef TEXTURE_TIMING
    clock_t start = clock();
#endif
    for (int i = 0; i < 80; i++) {
      if (mode == 3) {
        mixed(src, tex, i, false);
        continue;
      }
      DrawTexture(tex, i * 37 % 320 - 63, i * 17 % 180 - 31, tint);
    }
#ifdef TEXTURE_TIMING
    double ms = (clock() - start) * 1000.0 / CLOCKS_PER_SEC;
    if (trial) {
      printf("%d %.3f\n", mode, ms);
    }
#endif
    check(mode);
  }
  // Cross both column-table boundaries with a reversed, repeated source.
  Rectangle rec = {-1, 0, -149, 64};
  DrawTexturePro(tex, rec, (Rectangle){5, 7, 298, 128}, (Vector2){0}, 0, tint);
  model(src, rec, 5, 7, 2, tint, (Rectangle){0, 0, 320, 180});
  check(33);
  UnloadTexture(tex);
  UnloadImage(src);
}
#endif

int main(void) {
  SetTraceLogLevel(LOG_NONE);
  edges();
  puts("texture edges passed");
#if defined(TEXTURE_TIMING) || defined(RAYLIB_REFERENCE)
  SetConfigFlags(FLAG_WINDOW_HIDDEN);
  InitWindow(320, 180, "Texture batches");
#ifdef RAYLIB_REFERENCE
  framebuffer = LoadRenderTexture(320, 180);
  BeginTextureMode(framebuffer);
#endif
  for (int i = 0; i < 4; i++) {
    batch(i);
  }
#ifdef RAYLIB_REFERENCE
  EndTextureMode();
  UnloadRenderTexture(framebuffer);
#endif
  CloseWindow();
#endif
  return 0;
}
