/* Check each framebuffer byte against a pixel-center reference. Define
 * RECT_TIMING for process CPU milliseconds per 96-draw batch. */
#define ZIRAN_RAYLIB_OFFSCREEN
#include "../raylib.h"
#ifdef RECT_TIMING
#include <time.h>
#endif

static Color expected[320 * 180];
static Color background = {29, 61, 157, 83};

static int channel(int src, int dst, double opacity) {
  return (int)round(src * opacity) + (int)round(dst * (1 - opacity));
}

static void reference(Rectangle r, Color color, Rectangle clip, int width, int height) {
  double opacity = color.a / 255.0;
  for (int y = 0; y < height; y++) {
    for (int x = 0; x < width; x++) {
      if (x < clip.x || x >= clip.x + clip.width || y < clip.y ||
          y >= clip.y + clip.height || x + .5 < r.x || x + .5 >= r.x + r.width ||
          y + .5 < r.y || y + .5 >= r.y + r.height) {
        continue;
      }
      Color *p = &expected[y * width + x];
      *p = (Color){channel(color.r, p->r, opacity), channel(color.g, p->g, opacity),
                   channel(color.b, p->b, opacity), channel(color.a, p->a, opacity)};
    }
  }
}

static void check(int step) {
  Image actual = LoadImageFromScreen();
  if (!actual.data || actual.width != GetScreenWidth() ||
      actual.height != GetScreenHeight()) {
    abort();
  }
  if (memcmp(actual.data, expected, actual.width * actual.height * 4)) {
    printf("rectangle mismatch at %d\n", step);
    printf("size %d %d\n", actual.width, actual.height);
    for (int i = 0; i < actual.width * actual.height * 4; i++) {
      if (((unsigned char *)actual.data)[i] != ((unsigned char *)expected)[i]) {
        printf("byte %d got %d expected %d\n", i, ((unsigned char *)actual.data)[i],
               ((unsigned char *)expected)[i]);
        break;
      }
    }
    fflush(stdout);
    abort();
  }
  UnloadImage(actual);
}

static void reset(int count) {
  ClearBackground(background);
  for (int i = 0; i < count; i++) {
    expected[i] = background;
  }
}

static void edges(void) {
  SetConfigFlags(FLAG_WINDOW_HIDDEN);
  InitWindow(19, 13, "Rectangle edges");
  reset(19 * 13);
  Rectangle cases[] = {{-4, -3, 30, 25},   {0, 0, 1, 1},       {18, 12, 1, 1},
                       {1.5f, 2.5f, 7, 5}, {8.5f, 2.5f, 6, 5}, {3, 4, 0, 2},
                       {19, 0, 2, 9},      {7, 5, -2, 1},      {2, 2, 11, 8}};
  for (int i = 0; i < 256; i++) {
    Rectangle r = cases[i % 9];
    Rectangle clip = {0, 0, 19, 13};
    if (i % 2) {
      clip = (Rectangle){i % 7 - 3, 1, i % 17, 10};
      BeginScissorMode(clip.x, clip.y, clip.width, clip.height);
    }
    Color c = {255 - i, i * 17, i * 31, i};
    DrawRectangleRec(r, c);
    EndScissorMode();
    reference(r, c, clip, 19, 13);
    check(i);
    // Include a nonempty span and a short tail for every source alpha.
    DrawRectangle(2, 1, 15, 11, c);
    reference((Rectangle){2, 1, 15, 11}, c, (Rectangle){0, 0, 19, 13}, 19, 13);
    check(i + 256);
  }
  CloseWindow();
}

#ifdef RECT_TIMING
static void batch(int mode, bool model) {
  Rectangle clip =
      mode == 2 ? (Rectangle){71, 47, 167, 81} : (Rectangle){0, 0, 320, 180};
  if (!model && mode == 2) {
    BeginScissorMode(71, 47, 167, 81);
  }
  for (int i = 0; i < 96; i++) {
    int x = i * 37 % 320 - 45, y = i * 11 % 180 - 22;
    Color c = {i * 17, i * 53, i * 91, mode ? 32 + i * 11 % 192 : 255};
    if (model) {
      reference((Rectangle){x, y, 152, 86}, c, clip, 320, 180);
    } else {
      DrawRectangle(x, y, 152, 86, c);
    }
  }
  if (!model && mode == 2) {
    EndScissorMode();
  }
}
#endif

int main(void) {
  SetTraceLogLevel(LOG_NONE);
  edges();
  puts("edges passed");
#ifdef RECT_TIMING
  SetConfigFlags(FLAG_WINDOW_HIDDEN);
  InitWindow(320, 180, "Rectangle batches");
  for (int mode = 0; mode < 3; mode++) {
    reset(320 * 180);
    batch(mode, true);
    for (int sample = 0; sample < 8; sample++) {
      ClearBackground(background);
      clock_t start = clock();
      batch(mode, false);
      double ms = (clock() - start) * 1000.0 / CLOCKS_PER_SEC;
      check(mode);
      if (sample) {
        printf("%d %.3f\n", mode, ms);
      }
    }
  }
  CloseWindow();
#endif
  return 0;
}
