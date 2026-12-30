/* Exercise lookups with more live textures than buckets, including removals
 * from the middle of a chain and a second drawing context. */
#define ZIRAN_RAYLIB_OFFSCREEN
#include "../raylib.h"

static Texture2D textures[2051];

static bool check_updates(void) {
  Image im = GenImageColor(3, 4, BLACK);
  Texture2D texture = LoadTextureFromImage(im);
  UnloadImage(im);
  Color rows[] = {RED, BLUE, GREEN, PINK, BLACK, WHITE};
  UpdateTextureRec(texture, (Rectangle){0, 1, 3, 2}, rows);
  UpdateTextureRec(texture, (Rectangle){1, 1, 1, 2}, rows);
  Image view = ZrBeginTextureEdit(texture);
  if (!view.data) {
    return false;
  }
  ((Color *)view.data)[11] = BLUE;
  ZrEndTextureEdit(texture, (Rectangle){2, 3, 1, 1});
  if (ZrKeepTextureInWindow(texture)) {
    return false; /* there is no window to hold it */
  }
  im = LoadImageFromTexture(texture);
  UnloadTexture(texture);
  Color expected[] = {BLACK, BLACK, BLACK, RED,   RED,   GREEN,
                      PINK,  BLUE,  WHITE, BLACK, BLACK, BLUE};
  bool ok = im.data && !memcmp(im.data, expected, sizeof expected);
  UnloadImage(im);
  return ok;
}

static bool check_fills(void) {
  Color colors[] = {BLANK, WHITE, {93, 93, 93, 93}, {10, 50, 80, 10}, BLACK};
  for (int i = 0; i < 5; i++) {
    Image im = GenImageColor(73, 11, colors[i]);
    if (!im.data) {
      return false;
    }
    for (int j = 0; j < im.width * im.height; j++) {
      if (!ColorIsEqual(((Color *)im.data)[j], colors[i])) {
        UnloadImage(im);
        return false;
      }
    }
    UnloadImage(im);
  }
  double start = GetTime();
  for (int i = 0; i < 16; i++) {
    Color color = i % 2 ? BLANK : WHITE;
    Image im = GenImageColor(640, 800, color);
    bool valid = im.data && ColorIsEqual(GetImageColor(im, 639, 799), color);
    UnloadImage(im);
    if (!valid) {
      return false;
    }
  }
  printf("16 uniform 640x800 images in %.3f s\n", GetTime() - start);
  return true;
}

int main(void) {
  SetConfigFlags(FLAG_WINDOW_HIDDEN);
  InitWindow(8, 8, "textures");
  if (!check_fills() || !check_updates()) {
    return 6;
  }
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
