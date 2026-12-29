/* Exercise lookups with more live textures than buckets, including removals
 * from the middle of a chain and a second drawing context. */
#define ZIRAN_RAYLIB_OFFSCREEN
#include "../raylib.h"

static Texture2D textures[2051];

int main(void) {
  SetConfigFlags(FLAG_WINDOW_HIDDEN);
  InitWindow(8, 8, "textures");
  int count = sizeof textures / sizeof textures[0];
  for (int i = 0; i < count; i++) {
    Image image = GenImageColor(1, 1, (Color){i & 255, i >> 8, 0, 255});
    textures[i] = LoadTextureFromImage(image);
    UnloadImage(image);
    if (!textures[i].id) {
      return 1;
    }
  }
  double start = GetTime();
  unsigned int sum = 0;
  for (int i = 0; i < 200000; i++) {
    zr_surface *s = zr_find(textures[i % 128].id);
    if (!s) {
      return 2;
    }
    sum += s->id;
  }
  printf("200000 texture lookups in %.3f s (%u)\n", GetTime() - start, sum);
  for (int i = 1; i < count; i += 3) {
    UnloadTexture(textures[i]);
  }
  for (int i = 0; i < count; i++) {
    Image im = LoadImageFromTexture(textures[i]);
    if (i % 3 == 1) {
      if (im.data) {
        return 3;
      }
    } else {
      if (!im.data ||
          !ColorIsEqual(GetImageColor(im, 0, 0), (Color){i & 255, i >> 8, 0, 255})) {
        return 4;
      }
      UnloadImage(im);
    }
  }
  CloseWindow();
  SetConfigFlags(FLAG_WINDOW_HIDDEN);
  InitWindow(8, 8, "reopen");
  for (int i = 0; i < count; i++) {
    if (zr_find(textures[i].id)) {
      return 5;
    }
  }
  CloseWindow();
  puts("texture lookup and cleanup passed");
  return 0;
}
