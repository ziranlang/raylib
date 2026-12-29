/* A vertex shader needs the host's GPU. Its picture must join the 2D canvas.
 * Run on a display: ziran run modules/raylib/tests/gpu.c */
#include "../raylib.h"
#include <stdio.h>
#include <stdlib.h>

static const char *vertex =
    "#version 330\nin vec3 vertexPosition;\nin vec3 vertexNormal;\nuniform mat4 mvp;\n"
    "uniform float lift;\nout vec3 normal;\nvoid main() {\n  normal = vertexNormal;\n"
    "  gl_Position = mvp * vec4(vertexPosition + vec3(0.0, lift, 0.0), 1.0);\n}\n";
static const char *fragment =
    "#version 330\nin vec3 normal;\nuniform vec3 tone;\nout vec4 finalColor;\n"
    "void main() {\n  finalColor = vec4(tone * step(0.5, normal.y), 1.0);\n}\n";

static int near(Color c, int r, int g, int b) {
  return abs(c.r - r) < 3 && abs(c.g - g) < 3 && abs(c.b - b) < 3;
}

static int check(bool accelerated) {
  if (accelerated) {
    if (!ZrIsLinuxWindowHost() || !ZrInitWindowGPU2D(320, 240, "GPU canvas")) {
      return 1;
    }
  } else {
    InitWindow(320, 240, "gpu");
  }
  Shader shader = LoadShaderFromMemory(vertex, fragment);
  Shader broken =
      LoadShaderFromMemory("#version 330\nvoid main() { nothing(); }", fragment);
  Mesh mesh = GenMeshPlane(4, 4, 1, 1);
  Material material = LoadMaterialDefault();
  Shader plain = material.shader;
  material.shader = shader;
  Camera3D camera = {{0, 10, 0}, {0, 0, 0}, {0, 0, -1}, 45, CAMERA_PERSPECTIVE};
  float tone[] = {0, 1, 0}, low = 0, high = 100;
  Color middle[2], corner, over;
  SetShaderValue(shader, GetShaderLocation(shader, "tone"), tone, SHADER_UNIFORM_VEC3);
  for (int i = 0; i < 2; i++) {
    SetShaderValue(shader, GetShaderLocation(shader, "lift"), i ? &high : &low,
                   SHADER_UNIFORM_FLOAT);
    BeginDrawing();
    ClearBackground(BLUE);
    BeginMode3D(camera);
    DrawMesh(mesh, material, (Matrix){.m0 = 1, .m5 = 1, .m10 = 1, .m15 = 1});
    EndMode3D();
    DrawRectangle(150, 110, 5, 5, RED);
    Image image = LoadImageFromScreen();
    EndDrawing();
    middle[i] = GetImageColor(image, 165, 125);
    corner = GetImageColor(image, 5, 5);
    over = GetImageColor(image, 152, 112);
    UnloadImage(image);
  }
  int ok = shader.id && !broken.id && near(middle[0], 0, 255, 0) &&
           near(middle[1], BLUE.r, BLUE.g, BLUE.b) &&
           near(corner, BLUE.r, BLUE.g, BLUE.b) && near(over, RED.r, RED.g, RED.b);
  printf("%s: shader %d broken %d middle %d,%d,%d then %d,%d,%d\n",
         ok ? "gpu passed" : "gpu failed", (int)shader.id, (int)broken.id, middle[0].r,
         middle[0].g, middle[0].b, middle[1].r, middle[1].g, middle[1].b);
  material.shader = plain;
  UnloadMaterial(material);
  UnloadMesh(mesh);
  UnloadShader(shader);
  ok = ok && !ZrWindowGPUError() && (!accelerated || zr_remote);
  CloseWindow();
  return !ok;
}

int main(void) {
  return check(false) || check(true);
}
