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
an owned font atlas for text. The default style uses the built-in Latin-1 font and
16×16 monochrome icon sheet. `GuiGetIcons()` exposes the active icon data.
Buttons, lists, text and value boxes, tabs, dialog boxes, scroll panels,
toggles, sliders, grids and color controls draw on the offscreen surface.
`GuiLoadStyle` reads property records from text and binary rGS styles.
`GuiLoadStyleFromMemory` reads binary rGS properties. Load fonts separately
with `GuiSetFont`. Use `GuiLoadIcons` or `GuiLoadIconsFromMemory` for rGI
files with 16×16 icons. When requesting names, free each returned name and
the pointer array with `MemFree`.

Feed input to `PlayAutomationEvent` and advance frames with `PollInputEvents`
or `EndDrawing`. Keep the UI in one translation unit. System clipboard paste
and embedded style fonts are unavailable. The typed ZX entry exposes style,
state, alpha, icon scale and locking operations directly and on `Raygui`.
The [button state example](https://git.waozi.xyz/ziran/ziran/src/branch/master/examples/raygui)
uses C, TypeScript, JavaScript, Lua, Java and Python callers with a shared
preview. Run `./ziran run examples/raygui/py.tsx` in the SDK or substitute
`c`, `ts`, `js`, `lua` or `java` for `py`.

Run `npm run coverage:raygui` in the Ziran checkout to compare control
results, state transitions, style data and selected pixels with raygui 5.0.
The report lists the cases measured for each public function. A passing case
covers only those inputs and observations.
