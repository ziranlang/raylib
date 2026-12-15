# raylib for Ziran

Portable C99 implementations of a subset of the [raylib 6.2 API](https://github.com/raysan5/raylib/releases/tag/6.2).
The separate [raygui C99 module](RAYGUI.md) provides immediate-mode controls.
Include `<raylib.h>` from a Ziran C program or add this directory to a C99
compiler's include path and link the math library.

```c
#include <raylib.h>
#include <stdio.h>

int main(void) {
  Image tiles = GenImageChecked(8, 8, 2, 2, BLUE, WHITE);
  ImageDrawLine(&tiles, 0, 0, 7, 7, RED);
  Color pixel = GetImageColor(tiles, 2, 2);
  printf("%d %d %d\n", pixel.r, pixel.g, pixel.b);
  UnloadImage(tiles);
  return 0;
}
```

The C99 header supports CPU images, texture readback, 2D and 3D primitives,
camera transforms, collision queries, UTF-8, caller-supplied font atlases,
files, checksums, PCM wave data and replayed input. Source adapted from
raylib is marked and distributed under `RAYLIB-LICENSE`.

Use `SetConfigFlags(FLAG_WINDOW_HIDDEN)` before `InitWindow` to allocate a
software framebuffer. Visible windows, hardware input, GPU shaders and audio
playback are unavailable. Use `PlayAutomationEvent` to inject events and
`PollInputEvents` to advance the frame. Keep drawing and state in one C
translation unit. The software renderer uses pixel centers and interpolated
colors. Edge pixels and float rounding may differ from OpenGL. Use RGBA8
for drawing, transformations and texture readback. `ImageResize` uses bilinear
interpolation. Free owned images, textures and render textures with their
matching unload functions. C stdio uses the ZX image's file namespace.

The typed ZX entry exposes `CheckCollisionRecs` and `ColorLerpRGBA` for
cross-language callers. The latter takes two unsigned packed RGBA values and
an interpolation factor.

Run `npm run coverage:raylib` in the Ziran checkout to compare the C interface
with upstream. The report counts all public functions in the pinned header.
