#define ZIRAN_RAYLIB_OFFSCREEN
#include <raylib.h>
#include <stdio.h>

static void triangle(float z, Color c) {
  rlBegin(RL_TRIANGLES);
  rlColor4ub(c.r, c.g, c.b, c.a);
  rlVertex3f(0, 0, z);
  rlVertex3f(0, 8, z);
  rlVertex3f(8, 0, z);
  rlEnd();
  rlDrawRenderBatchActive();
}

static int screen(Color expected) {
  Image image = LoadImageFromScreen();
  int ok = ColorIsEqual(GetImageColor(image, 1, 1), expected);
  UnloadImage(image);
  return ok;
}

int main(void) {
  SetConfigFlags(FLAG_WINDOW_HIDDEN);
  InitWindow(8, 8, "depth");
  BeginDrawing();
  ClearBackground(BLACK);
  rlEnableDepthTest();
  triangle(0.5f, RED);
  triangle(0, GREEN);
  if (!screen(RED)) {
    return 1;
  }
  triangle(0.5f, BLUE);
  if (!screen(BLUE)) {
    return 2;
  }
  RenderTexture2D target = LoadRenderTexture(8, 8);
  BeginTextureMode(target);
  ClearBackground(BLACK);
  triangle(0, GREEN);
  triangle(-0.5f, RED);
  EndTextureMode();
  Image image = LoadImageFromTexture(target.texture);
  int ok = ColorIsEqual(GetImageColor(image, 1, 6), GREEN);
  UnloadImage(image);
  UnloadRenderTexture(target);
  triangle(0, RED);
  if (!ok || !screen(BLUE)) {
    return 3;
  }
  ClearBackground(BLACK);
  triangle(0, RED);
  if (!screen(RED)) {
    return 4;
  }
  rlDisableDepthTest();
  triangle(-0.5f, GREEN);
  if (!screen(GREEN)) {
    return 5;
  }
  EndDrawing();
  CloseWindow();
  puts("screen and render texture depth passed");
  return 0;
}
