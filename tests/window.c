/* The window host must draw the same pixels as the portable rasterizer.
 * Run on a display: ziran run modules/raylib/tests/window.c */
#include "../raylib.h"
#include <stdio.h>
#include <string.h>

enum { W = 320, H = 240 };

static unsigned int seed;

static int pick(int n) {
  seed = seed * 1103515245u + 12345u;
  return (int)((seed >> 16) % (unsigned)n);
}

static float place(int n) {
  return pick(n * 8) / 8.0f - n / 4;
}

static Color color(void) {
  int alpha = pick(3);
  return (Color){pick(256), pick(256), pick(256),
                 alpha == 0   ? 255
                 : alpha == 1 ? 0
                              : pick(256)};
}

static void scene(int start, Texture2D *textures, bool local) {
  seed = start;
  ClearBackground(color());
  if (local) {
    /* A clipped clear is drawn here, and so is the rest of the frame. */
    BeginScissorMode(0, 0, 0, 0);
    ClearBackground(BLACK);
    EndScissorMode();
  }
  for (int i = 0; i < 40; i++) {
    int mode = pick(8);
    if (mode == BLEND_CUSTOM) {
      rlSetBlendFactors(RL_DST_COLOR, RL_ONE_MINUS_SRC_ALPHA, RL_FUNC_ADD);
    } else if (mode == BLEND_CUSTOM_SEPARATE) {
      rlSetBlendFactorsSeparate(RL_ZERO, RL_SRC_COLOR, RL_ONE, RL_ONE, RL_FUNC_ADD,
                                RL_MAX);
    }
    BeginBlendMode(pick(2) ? BLEND_ALPHA : mode);
    if (!pick(4)) {
      BeginScissorMode(pick(W), pick(H), pick(W), pick(H));
    }
    Texture2D t = textures[pick(3)];
    SetTextureFilter(t, pick(2));
    SetTextureWrap(t, pick(4));
    Rectangle from = {place(32), place(32), pick(64) - 32, pick(64) - 32};
    Rectangle to = {place(W), place(H), place(W), place(H)};
    switch (pick(7)) {
    case 0:
      DrawRectangle(pick(W), pick(H), pick(W), pick(H), color());
      break;
    case 1:
      DrawLine(pick(W), pick(H), pick(W), pick(H), color());
      break;
    case 2:
      DrawTexturePro(t, from, to, (Vector2){place(20), place(20)}, pick(360), color());
      break;
    case 3:
      DrawText("Same pixels", pick(W), pick(H), 10 + pick(20), color());
      break;
    case 4:
      DrawRectangleGradientEx(to, color(), color(), color(), color());
      break;
    case 5:
      UpdateTextureRec(textures[2], (Rectangle){pick(8), pick(8), 2, 1},
                       (Color[]){color(), color()});
      break;
    default:
      DrawTexturePro(t, from, to, (Vector2){0}, 0, pick(2) ? WHITE : color());
      break;
    }
    EndScissorMode();
    EndBlendMode();
  }
}

static bool edited_texture(void) {
  Image original = GenImageColor(8, 8, RED);
  Texture2D texture = LoadTextureFromImage(original);
  UnloadImage(original);
  BeginDrawing();
  ClearBackground(BLACK);
  DrawTexture(texture, 0, 0, WHITE);
  Image view = ZrBeginTextureEdit(texture);
  if (!view.data || !zr_remote) {
    return false;
  }
  ((Color *)view.data)[2 * 8 + 3] = BLANK;
  ZrEndTextureEdit(texture, (Rectangle){3, 2, 1, 1});
  Color pair[] = {BLUE, GREEN};
  UpdateTextureRec(texture, (Rectangle){5, 4, 1, 2}, pair);
  zr_surface *s = zr_find(texture.id);
  bool merged =
      s->dirty_x == 3 && s->dirty_y == 2 && s->dirty_w == 3 && s->dirty_h == 4;
  DrawTexture(texture, 8, 0, WHITE);
  Image shot = LoadImageFromScreen();
  EndDrawing();
  bool ok = merged && !s->dirty_w && ColorIsEqual(GetImageColor(shot, 3, 2), RED) &&
            ColorIsEqual(GetImageColor(shot, 11, 2), BLACK) &&
            ColorIsEqual(GetImageColor(shot, 12, 3), RED) &&
            ColorIsEqual(GetImageColor(shot, 13, 4), BLUE) &&
            ColorIsEqual(GetImageColor(shot, 13, 5), GREEN);
  UnloadImage(shot);
  UnloadTexture(texture);
  return ok;
}

int main(void) {
  InitWindow(W, H, "Window pixels");
  if (!IsWindowReady()) {
    return 1;
  }
  if (!edited_texture()) {
    puts("merged texture update failed");
    return 1;
  }
  int bad = 0, drawn = 0;
  for (int start = 1; start <= 40; start++) {
    Image shots[2];
    for (int local = 0; local < 2; local++) {
      Image gray = GenImageGradientLinear(16, 16, 45, WHITE, BLACK);
      ImageFormat(&gray, PIXELFORMAT_UNCOMPRESSED_GRAY_ALPHA);
      Image checks = GenImageChecked(32, 24, 3, 5, RED, (Color){0, 80, 255, 120});
      Image plain = GenImageColor(16, 16, GOLD);
      Texture2D textures[] = {LoadTextureFromImage(gray), LoadTextureFromImage(checks),
                              LoadTextureFromImage(plain)};
      UnloadImage(gray);
      UnloadImage(checks);
      UnloadImage(plain);
      BeginDrawing();
      scene(start, textures, local);
      drawn += zr_remote == !local;
      shots[local] = LoadImageFromScreen();
      EndDrawing();
      for (int i = 0; i < 3; i++) {
        UnloadTexture(textures[i]);
      }
    }
    int count = 0;
    for (int i = 0; i < W * H; i++) {
      count += memcmp((Color *)shots[0].data + i, (Color *)shots[1].data + i, 4) != 0;
    }
    if (count) {
      printf("scene %d: %d pixels differ\n", start, count);
      bad++;
    }
    UnloadImage(shots[0]);
    UnloadImage(shots[1]);
  }
  CloseWindow();
  if (drawn != 80) {
    printf("the host drew %d of 80 frames as expected\n", drawn);
    return 1;
  }
  printf("%d of 40 scenes match\n", 40 - bad);
  return bad != 0;
}
