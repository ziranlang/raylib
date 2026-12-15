# raylib for Ziran

Portable C99 implementations of a subset of the [raylib 6.2 API](https://github.com/raysan5/raylib/releases/tag/6.2).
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

The header provides geometry, camera transforms, splines, colors, in-memory
RGBA8 images, byte-oriented text helpers and POSIX path operations. Free owned
images with `UnloadImage` and pixel copies with `UnloadImageColors`. Text case
and substring helpers use 1024-byte scratch buffers. The module has no window,
GPU, input or audio provider. The typed ZX entry exposes `CheckCollisionRecs`
and `ColorLerpRGBA` for cross-language callers. The latter takes two unsigned
packed RGBA values and an interpolation factor.

Run `npm run coverage:raylib` in the Ziran checkout to compare the C interface
with upstream. The report counts all public functions in the pinned header.
