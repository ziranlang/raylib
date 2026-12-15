# raygui for ZX

This C99 module adapts [raygui 5.0](https://github.com/raysan5/raygui/releases/tag/5.0)
to the portable [raylib module](https://git.waozi.xyz/ziran/raylib). Include
`<raygui.h>` in a C program compiled to ZX. The header supplies the implementation.

```c
#include <raygui.h>

int main(void) {
  SetConfigFlags(FLAG_WINDOW_HIDDEN);
  InitWindow(160, 80, "Progress");
  float progress = 0.75f;
  BeginDrawing();
  ClearBackground(RAYWHITE);
  GuiProgressBar((Rectangle){10, 25, 140, 30}, NULL, NULL, &progress, 0, 1);
  EndDrawing();
  Image result = LoadImageFromScreen();
  UnloadImage(result);
  CloseWindow();
  return 0;
}
```

Use `GuiLoadStyleDefault` before configuring controls. Call `GuiSetFont` with
an owned font atlas for text. Supply 16×16 monochrome icons in `GuiGetIcons()`
when using icons. This port does not bundle the default font or icon sheet.
Buttons, toggles, checkboxes, sliders, progress bars, panels, grids and color
controls draw on the current offscreen surface. Feed input to `PlayAutomationEvent`
and advance frames with `PollInputEvents` or `EndDrawing`. Keep the UI in one
translation unit. The typed ZX entry exposes `GuiSetStyle` and `GuiGetStyle`.

Use `npm run coverage:raygui` from the Ziran source checkout to compare the
measured subset against upstream. All public declarations stay in the inventory.
