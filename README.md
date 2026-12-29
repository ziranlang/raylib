# raylib for Ziran

Portable C99 implementations of a subset of the [raylib 6.2 API](https://github.com/raysan5/raylib/releases/tag/6.2).
The separate [raygui C99 module](RAYGUI.md) provides immediate-mode controls.
Include `<raylib.h>` from a Ziran C program or add this directory to a C99
compiler's include path and link the math library. Keep the `audio`, `bytes`, `crypto`, `host`, `raster` and `zip`
modules alongside `raylib` at the revisions declared in `zx-package.json`.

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
camera movement, stereo projections, collision queries, UTF-8, bitmap fonts,
file callbacks, checksums, seeded random sequences, RIFF/WAVE files and
recorded input. `GetPixelDataSize` also reports compressed DXT, ETC, PVRT and
ASTC storage sizes. The CPU renderer does not decode those blocks into pixels.
Mesh generation covers polygons, planes, cubes, heightmaps,
cubic maps, spheres, hemispheres, cylinders, cones, tori and trefoil knots.
The parametric surface equations are adapted from `par_shapes` under
`PAR-SHAPES-LICENSE`.
Use `GenMeshTangents` to derive tangent space and `ExportMesh` to save OBJ
geometry with normals and texture coordinates. Use
`GetMeshBoundingBox` and `GetRayCollisionMesh` with CPU vertex data, then
free generated geometry with `UnloadMesh`. Source adapted from
raylib is marked and distributed under `RAYLIB-LICENSE`.

`UploadMesh` copies vertex streams into the software renderer. Change them
with `UpdateMeshBuffer`. For missing color and texture coordinate streams,
`rlSetVertexAttributeDefault` supplies one to four floating-point components.
`LoadModelFromMesh` takes ownership of a mesh.
`LoadModel` reads Wavefront OBJ geometry and MTL materials. Draw solid or
wireframe models with the built-in texture and color pipeline. Inspect the
shader from `LoadMaterialDefault` with `IsShaderValid`, `GetShaderLocation`
and `GetShaderLocationAttrib`. Its vertex inputs are `vertexPosition`,
`vertexTexCoord` and `vertexColor`. Its uniforms are `mvp`, `texture0` and
`colDiffuse`. Unused locations are −1.
`UnloadModel` releases mesh storage and material maps. Unload shared textures
separately.
`LoadModel` also reads skinned IQM v2 meshes with float positions, UVs and
normals, byte joint indices and weights, and optional tangents and colors.
The loader reuses the IQM animation reader for joint transforms and the
mesh upload path for drawing. It uses the default material. Joint names,
parents and the bone count live on `model.skeleton`.
`LoadModelAnimations` reads IQM v2 animation clips. `UpdateModelAnimationEx`
blends two clips on a supplied skeleton and applies vertex skinning.

## Texture filtering

`SetTextureFilter` accepts 4×, 8× and 16× anisotropy. The CPU renderer derives
the texture footprint from each triangle, chooses a mip level from the short
axis and averages samples along the long axis. It reuses the point, bilinear
or trilinear sampler and wrap mode for each sample. Use `GenTextureMipmaps`
and select `TEXTURE_FILTER_TRILINEAR` before setting the anisotropy limit for
smooth transitions between levels. Sampling patterns can vary across GPUs.

## Custom blending

Call `rlSetBlendFactors` before `BeginBlendMode(BLEND_CUSTOM)` or use
`rlSetBlendFactorsSeparate` with `BLEND_CUSTOM_SEPARATE` to control RGB and
alpha independently. The software renderer supports addition, subtraction,
reverse subtraction, minimum and maximum. The constant color is transparent
black. `EndBlendMode` restores standard alpha blending.

## Vertex shaders

`LoadShader` and `LoadShaderFromMemory` compile a program with a vertex shader
on the GPU of a Linux X11 window. Use it as a material's shader. `DrawMesh`
between `BeginMode3D` and `EndMode3D` then draws on the GPU, and the finished
pass is laid over the canvas, so 2D drawing before and after it keeps its order.
The attributes are `vertexPosition`, `vertexTexCoord`, `vertexNormal` and
`vertexColor`. raylib sets `mvp`, `matModel`, `colDiffuse` and `texture0`. A
fragment shader outside the subset below is compiled this way too. In browsers
and headless programs loading fails, and `IsShaderValid` returns false.

## Fragment shaders

`LoadShader(NULL, file)` and `LoadShaderFromMemory(NULL, source)` compile a
subset of GLSL 330 into operations for the software rasterizer. The built-in
vertex stage supplies `fragTexCoord` and `fragColor`. For example, the following
shader swaps red and blue while preserving the texture's alpha and draw tint.

```c
Shader swap = LoadShaderFromMemory(
    NULL, "#version 330\nin vec2 fragTexCoord; in vec4 fragColor;\n"
          "uniform sampler2D texture0; out vec4 pixel;\n"
          "void main() { pixel = texture(texture0, fragTexCoord).bgra * fragColor; }");
if (IsShaderValid(swap)) {
  BeginShaderMode(swap);
  DrawTexture(texture, 0, 0, WHITE);
  EndShaderMode();
}
UnloadShader(swap);
```

Use `GetShaderLocation` and `SetShaderValue` for `float`, `int`, `uint` and
vectors with two to four components (`vec`, `ivec` and `uvec` types).
`SetShaderValueV` writes consecutive elements of an array. Match the declared
width and scalar type. Convert integer inputs to floating point before
arithmetic, for example `vec3(rgb) / 255.0` for a `uvec3` uniform named `rgb`.
Use `SetShaderValueMatrix` for a `mat4` multiplied by a `vec4` and
`SetShaderValueTexture` for an additional `sampler2D`. Each shader batch
binds up to four additional textures in first-use order. Assign a
`SHADER_UNIFORM_SAMPLER2D` integer to select unit zero for the drawn texture
or units one through four for those bindings. `UnloadMaterial` owns
and releases a custom shader assigned to a material. Release a standalone
shader with `UnloadShader`, even when compilation fails.

The fragment stage accepts initialized local values followed by one `vec4`
output assignment. It supports arithmetic, constant array indices, vector
constructors, channel selection, `texture`, `mix`, `dot` and `clamp`. Limits
are 48 names, 63 characters per name, 127 registers and 24 nested expressions.
Custom vertex stages, integer arithmetic, branches, loops and user functions
are unsupported. Check `IsShaderValid` before drawing.

`ImageDrawTextPro` rotates a tinted text image around the requested origin,
placing that origin at the destination position. This extends the empty
implementation in raylib 6.2. Stereo configurations contain matrices and
vectors by value. `UnloadVrStereoConfig` preserves the active copy and sends
the same informational diagnostic as 6.2 through the trace callback. There is
no allocation to free.

## Windows, offscreen drawing and input

ZX applications use `InitWindow` to create a window on Linux or a canvas in
an active browser document. `EndDrawing` presents the software framebuffer
and polls input. Use `SwapScreenBuffer` for explicit presentation. On Linux
the window service draws 2D primitives in native code with the same pixels.
Shaders, mipmaps, depth tests and 3D draw in the portable rasterizer until the
next `ClearBackground`. The Linux provider needs SDL2, X11 and XRandR. In a browser, yield to the event loop
between frames. A synchronous loop prevents keyboard and pointer events from
arriving. Browser positions are canvas offsets in the page. Pointer lock is
asynchronous and requires activation. Browser display names and enumeration
require Window Management permission before startup. `GetMonitorName` returns
an empty string for invalid indices and unavailable labels. Browser screens
omit physical dimensions and refresh rate.

Use `ZrIsLinuxWindowHost()` to identify the Linux window provider before
startup. `ZrInitWindowGPU2D(width, height, title)` requests an OpenGL ES 3
window and returns false if it cannot open. Begin each frame with an unclipped
`ClearBackground`. The window batches 2D primitives and composites GLSL mesh
passes on the GPU. `LoadImageFromScreen` reads back the canvas on demand.
Unsupported screen operations, including software shaders and mipmapped
sprites, set `ZrWindowGPUError()` and request window closure. Check the error
before `CloseWindow`. Explicit image and render texture edits still use CPU
memory. Hardware rasterization can round edge pixels and colors differently.

On X11, `GetWindowHandle()` returns the address of an `unsigned long` holding
the current window ID. Use it only while the window is open. A browser has no
native window handle and returns `NULL`. On X11, physical dimensions and refresh
rate come from the selected output and active mode. Missing values return zero.

`EnableEventWaiting()` makes the first input poll of a frame wait for an event
on Linux and in packaged browsers. In a browser the runtime suspends the caller
while the queue is empty. `DisableEventWaiting()` restores ordinary polling.

`GetClipboardText()` returns borrowed UTF-8 text until the next read or
`CloseWindow()`. `SetClipboardText()` completes the transfer before returning.
`GetClipboardImage()` decodes `image/png` with the same decoder as
`LoadImageFromMemory`. Release each independently owned result with
`UnloadImage`. Denied or unavailable reads return `NULL` or an empty image.
PNG transfers are limited to 16 MiB and X11 transfers time out after one
second. Browser transfers require a secure context and clipboard permission.
They resume the same ZX call when the Clipboard API completes.

After `InitWindow`, use `SetGamepadMappings` to load newline-separated SDL
controller mappings. The last matching record for a GUID takes effect on the
next `PollInputEvents`. `CloseWindow` releases the mappings. Linux uses SDL
joystick data. Browsers expose up to four slots through the Gamepad API and
may withhold identifiers. A custom browser mapping requires vendor and product
IDs and a USB GUID with version zero. Use `platform:Web` for browser-only
records or omit `platform` for a mapping shared with Linux.

Use `SetGamepadVibration` after polling a connected controller. Motor strengths
are clamped to 0–1 and positive durations to two seconds. Linux sends the
left motor to SDL's low-frequency channel and the right to its high-frequency
channel. The web adapter follows raylib's browser ordering, with the left
motor on the weak actuator and the right on the strong actuator. Browser
support and permission depend on the controller and context.

`SetWindowIcons` accepts an array of RGBA8 images and replaces the X11 window
icon list or the browser canvas's favicon links. The combined list including
two size fields per image must fit in 4,194,304 words. `SetExitKey` changes
which key asks the application to close when events are polled.
`OpenURL` accepts HTTP and HTTPS links without single quotes. Invoke it from a
user action in a browser. The API does not report whether navigation succeeds.
After `PollInputEvents`, check `IsFileDropped()` and call `LoadDroppedFiles()`
to borrow the current `FilePathList`. Linux provides file paths. Browsers
provide names only. These events do not import file contents into ZX storage.
Call `UnloadDroppedFiles(files)` to release the list and clear the drop flag.
The next completed drop or `CloseWindow()` also invalidates the list.

Use `FLAG_WINDOW_RESIZABLE` to allow `MaximizeWindow`. `MinimizeWindow`
asks the window manager to minimize the client. Poll events before checking
`IsWindowMinimized` or calling `RestoreWindow`. In browsers these operations
change the canvas layout within the page. `ToggleFullscreen` and
`ToggleBorderlessWindowed` both require user activation in browsers. Yield
and poll input to observe the granted mode or an exit. The browser controls
screen resolution. Only Linux supports display mode changes. 

The immediate renderer reuses its C99 fragment and render-target depth buffers
for `rlEnableDepthTest` and `rlDisableDepthTest`. As in the zlib-licensed raylib
`rlgl.h` implementation, equal depths pass. In 2D, positive Z is nearer.
`ClearBackground` resets depth. The screen allocates depth on first use.
`rlDrawRenderBatchActive` ends the current batch since complete primitives
are already drawn on submission. No GPU library is required.

For a headless build, define `ZIRAN_RAYLIB_OFFSCREEN` before including
`<raylib.h>` to omit the host window service. Set `FLAG_WINDOW_HIDDEN` with
`SetConfigFlags` before `InitWindow` for offscreen rendering. This also works
in the standalone C99 header. Use `PlayAutomationEvent` to inject events and
`PollInputEvents` to advance the frame. Keep drawing and state in one C
translation unit. The software renderer uses pixel centers and interpolated
colors. Edge pixels and float rounding may differ from OpenGL. Use RGBA8
for drawing, transformations and texture readback. `ImageResize` uses bilinear
interpolation. Free owned images, textures and render textures with their
matching unload functions. `LoadTextureCubemap` reads horizontal or vertical
strips and both cross layouts. The software texture stores the six square
faces in +X, −X, +Y, −Y, +Z, −Z order. `GenImagePerlinNoise` creates a
six-octave grayscale image with an offset and scale.

## Files, images and fonts

C stdio uses the ZX image's file namespace. Its application directory is
the image root. Use `MakeDirectory` and `ChangeDirectory` to manage paths inside
that image. `LoadDirectoryFilesEx` accepts extension lists, `*.*`, `FILES*`
and `DIRS*`. Release its result with `UnloadDirectoryFiles`. Standalone Linux
programs use the process working directory and filesystem.

`LoadImage` and `LoadImageFromMemory` read non-interlaced 8-bit PNG images
and GIFs. `LoadImageAnim` and `LoadImageAnimFromMemory` return the frame count
and consecutive composited RGBA8 frames for GIFs.
`ExportImageToMemory` writes PNG and `ExportImage` also writes BMP, TGA and raw
pixels. `LoadFont` reads PNG sprite sheets with magenta separators. Use
`LoadFontFromImage` for custom separators and starting codepoints.

`LoadFont`, `LoadFontEx` and `LoadFontFromMemory` also read `.ttf` and `.otf`
files with TrueType `glyf` outlines. The raster decoder supports Unicode cmap
formats 0, 4 and 12, quadratic curves and transformed components with XY
placement. It does not support CFF outlines, point-matched composites or
hinting. `LoadFontData` returns available glyphs in request order. Free them
with `UnloadFontData`. Bitmap mode applies a threshold to the grayscale mask.
Signed distance fields use flattened curves. `GenImageFontAtlas` supports row
and skyline packing. Free the returned rectangles with `MemFree` and release
the atlas with `UnloadImage`. `ExportFontAsCode` writes a C header with a
compressed atlas and a loader. Release each loaded font with `UnloadFont`.

## Gestures and stereo rendering

Feed normalized one- or two-point `GestureEvent` samples to `ProcessGestureEvent`.
`PollInputEvents` advances tap, hold and swipe state. The drag and pinch getters
report vectors and angles in degrees. Use `BeginVrStereoMode` with a
`VrStereoConfig` before drawing a 3D scene into a render texture. Each eye
uses half the target width. `EndVrStereoMode` restores the full viewport.
The software renderer clips triangles and lines to each eye’s frustum.

## Data and audio

`CompressData` and `DecompressData` handle raw DEFLATE streams.

`LoadWave` and `LoadWaveFromMemory` decode little-endian WAV files with
8-, 16-, 24- or 32-bit integer PCM or 32-bit IEEE float samples to signed
16-bit PCM. `WaveFormat` converts mono and stereo samples with linear
resampling. `ExportWave` writes WAV or raw samples. Release waves with
`UnloadWave`.

ZX programs use the shared audio service on native hosts and in packaged
web builds. Call `InitAudioDevice` and check `IsAudioDeviceReady` before
loading sounds. Browsers require user activation for playback. The standalone
C99 header supports offline wave operations without a playback service.

- `LoadSound` and `LoadSoundFromWave` upload 48 kHz stereo float samples.
  Aliases share samples and have independent playback, pitch, pan and volume.
  Call `UnloadSoundAlias` on each alias before `UnloadSound` on the original.
- Use `PlayAudioStream` and refill each of the two blocks with `UpdateAudioStream`
  when `IsAudioStreamProcessed` returns true. Use mono or stereo 8-bit unsigned,
  16-bit signed or 32-bit float samples. Release with `UnloadAudioStream`.
- `SetAudioStreamCallback` fills new blocks in the requested source format.
  The callback runs on the ZX application thread at playback start, on resume
  and during `PollInputEvents`, `EndDrawing`, `WaitTime` or `IsAudioStreamPlaying`.
  Keep pumping during playback. Long gaps can drain both queued blocks.
  Pass `NULL` to resume manual submission. Changes apply to future blocks.
- `AttachAudioStreamProcessor` processes converted 48 kHz interleaved stereo
  floats in attachment order before submission. `DetachAudioStreamProcessor`
  removes every matching registration. Use these on streams and music.
  Keep callbacks limited to sample processing and make changes to the stream
  outside the callback.
- `LoadMusicStream` and `LoadMusicStreamFromMemory` retain uncompressed WAV
  samples in memory. Call `UpdateMusicStream` regularly after `PlayMusicStream`
  to queue audio. Release with `UnloadMusicStream` before `CloseAudioDevice`.
  Compressed music is unsupported.
- `AttachAudioMixedProcessor` runs callbacks in order on the combined stereo
  float samples at 48 kHz, including silence, before master volume. Attach
  outside a callback. `DetachAudioMixedProcessor` removes every matching
  registration. On Linux, call `EndDrawing`, `PollInputEvents` or `WaitTime`
  regularly so the application thread processes the mix within the 40 ms
  queue window. If a block misses its deadline, output stops and the next
  pump or detach logs an error. Close and reopen the device to recover. In
  the browser, yield to the event loop for Web Audio callbacks.

## Automation and language bindings

Automation lists use text `c` and `e` records. Set a list and base frame
before recording. `EndDrawing` records input and advances the frame. Stop
recording before replaying events.

The typed ZX entry publishes `CheckCollisionRecs`, `ColorLerpRGBA`,
`ColorBrightnessRGBA` and `ColorContrastRGBA` individually and on `Raylib`.
Colors are unsigned packed RGBA values. The [palette example](https://git.waozi.xyz/ziran/ziran/src/branch/master/examples/raylib)
uses the same C implementation from C, TypeScript, JavaScript, Lua, Java and
Python. In the SDK, run `./ziran run examples/raylib/java.tsx` or substitute
`c`, `ts`, `js`, `lua` or `py` for `java` to choose a different caller.
Each launcher passes the selected sample to the shared preview.

Run `npm run coverage:raylib` in the Ziran checkout to compare the C interface
with upstream. The report counts all public functions in the pinned header.
