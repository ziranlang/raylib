/* ziran run modules/raylib/tests/gpu2d.c on a private display */
#include "../raylib.h"
#include <assert.h>
#include <stdio.h>

int main(void) {
  assert(ZrIsLinuxWindowHost());
  assert(ZrInitWindowGPU2D(64, 64, "GPU window"));
  Image seed = GenImageColor(8, 8, RED);
  Texture2D t = LoadTextureFromImage(seed);
  UnloadImage(seed);
  BeginDrawing();
  ClearBackground(BLACK);
  DrawTexture(t, 2, 2, WHITE);
  Color blue = BLUE;
  UpdateTextureRec(t, (Rectangle){0, 0, 1, 1}, &blue);
  DrawTexture(t, 12, 2, WHITE);
  Image shot = LoadImageFromScreen();
  assert(shot.data && zr_remote);
  assert(GetImageColor(shot, 2, 2).r == RED.r &&
         GetImageColor(shot, 12, 2).b == BLUE.b);
  UnloadImage(shot);
  DrawRectangle(22, 2, 2, 2, GREEN);
  EndDrawing();
  shot = LoadImageFromScreen();
  assert(shot.data && GetImageColor(shot, 22, 2).g == GREEN.g);
  UnloadImage(shot);
  Color pair[] = {GREEN, BLUE};
  UpdateTextureRec(t, (Rectangle){1, 0, 1, 1}, pair);
  assert(ZrKeepTextureInWindow(t) && ZrKeepTextureInWindow(t));
  assert(!zr_find(t.id)->pixels.data && !ZrBeginTextureEdit(t).data &&
         !LoadImageFromTexture(t).data);
  BeginDrawing();
  ClearBackground(BLACK);
  DrawTexture(t, 2, 2, WHITE);
  UpdateTextureRec(t, (Rectangle){4, 5, 1, 2}, pair);
  DrawTexture(t, 12, 2, WHITE);
  shot = LoadImageFromScreen();
  assert(shot.data && GetImageColor(shot, 2, 2).b == BLUE.b &&
         GetImageColor(shot, 3, 2).g == GREEN.g &&
         GetImageColor(shot, 6, 8).r == RED.r &&
         GetImageColor(shot, 16, 7).g == GREEN.g &&
         GetImageColor(shot, 16, 8).b == BLUE.b &&
         GetImageColor(shot, 17, 8).r == RED.r);
  UnloadImage(shot);
  EndDrawing();
  assert(!WindowShouldClose() && !ZrWindowGPUError());
  UnloadTexture(t);
  BeginScissorMode(0, 0, 2, 2);
  ClearBackground(WHITE);
  EndScissorMode();
  assert(ZrWindowGPUError() && WindowShouldClose() && zr_remote);
  CloseWindow();
  assert(!ZrWindowGPUError());
  InitWindow(64, 64, "ordinary window");
  assert(IsWindowReady() && !ZrInitWindowGPU2D(64, 64, "already open"));
  CloseWindow();
  puts("GPU window texture patches, ordered readback, failure and reopen passed");
  return 0;
}
