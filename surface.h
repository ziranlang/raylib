/* Offscreen C99 drawing context. An image owns each texture's pixel storage.
   Render textures expose bottom-left coordinates when read back, as in raylib. */
typedef struct zr_surface {
  unsigned int id;
  Image pixels;
  bool target, sent;
  int dirty_x, dirty_y, dirty_w, dirty_h;
  int filter, wrap, anisotropy;
  float *depth;
  struct zr_surface *next;
} zr_surface;

/* One chain per bucket keeps per-primitive lookups independent of unrelated
 * textures. Storage stays bounded even when an app churns through many IDs. */
enum { ZR_SURFACE_BUCKETS = 1024 };

static zr_surface *zr_surfaces[ZR_SURFACE_BUCKETS], *zr_active;

static inline zr_surface **zr_bucket(unsigned int id) {
  return &zr_surfaces[id % ZR_SURFACE_BUCKETS];
}

/* The host may draw the window. See remote.h. */
static inline void zr_remote_stop(void);
static inline void zr_remote_close(void);
#if defined(ZIRAN_STDIO_H) && !defined(ZIRAN_RAYLIB_OFFSCREEN)
static inline bool zr_read_canvas(void);
#endif
static inline void zr_screen_local(void);
static inline void zr_texture_changes(zr_surface *s);
static inline void zr_texture_dirty(zr_surface *s, int x, int y, int w, int h);
static inline void zr_texture_closes(zr_surface *s);
static inline bool zr_send_texture(zr_surface *s);
static inline bool zr_send_pixels(zr_surface *s, int x, int y, int w, int h,
                                  const void *pixels, int stride);
static inline bool zr_remote_clear(Color c);
static inline void zr_gpu_close(void);

static unsigned int zr_next_id = 2;
static Image zr_screen;
static bool zr_gpu2d_window, zr_gpu2d_error;
static Rectangle zr_clip;
static bool zr_clipping, zr_camera, zr_space, zr_depth_test;
static bool zr_no_cull, zr_no_depth_write;
static float *zr_screen_depth;

static inline void zr_reset_screen_depth(void) {
  free(zr_screen_depth);
  zr_screen_depth = NULL;
}

static inline void rlEnableDepthTest(void) {
  zr_depth_test = true;
}

static inline void rlDisableDepthTest(void) {
  zr_depth_test = false;
}

static inline void rlEnableBackfaceCulling(void) {
  zr_no_cull = false;
}

static inline void rlDisableBackfaceCulling(void) {
  zr_no_cull = true;
}

static inline void rlEnableDepthMask(void) {
  zr_no_depth_write = false;
}

static inline void rlDisableDepthMask(void) {
  zr_no_depth_write = true;
}

static Camera2D zr_view;
static Camera3D zr_view3;
static int zr_log_level = LOG_INFO;

static inline void SetTraceLogLevel(int level) {
  zr_log_level = level;
}

typedef void (*TraceLogCallback)(int, const char *, va_list);
static TraceLogCallback zr_logger;

static inline void SetTraceLogCallback(TraceLogCallback callback) {
  zr_logger = callback;
}

static inline void TraceLog(int level, const char *format, ...) {
  if (level < zr_log_level) {
    return;
  }
  va_list args;
  va_start(args, format);
  if (zr_logger) {
    zr_logger(level, format, args);
  } else {
    vfprintf(stderr, format, args);
    fprintf(stderr, "\n");
  }
  va_end(args);
}

static inline zr_surface *zr_find(unsigned int id) {
  for (zr_surface *s = *zr_bucket(id); s; s = s->next) {
    if (s->id == id) {
      return s;
    }
  }
  return NULL;
}

static inline Image zr_canvas(void) {
  return zr_active ? zr_active->pixels : zr_screen;
}

static inline Texture2D zr_texture(Image im, bool target) {
  if (!IsImageValid(im)) {
    return (Texture2D){0};
  }
  zr_surface *s = calloc(1, sizeof(zr_surface));
  if (!s) {
    UnloadImage(im);
    return (Texture2D){0};
  }
  if (target) {
    s->depth = malloc(im.width * im.height * sizeof(float));
    if (!s->depth) {
      UnloadImage(im);
      free(s);
      return (Texture2D){0};
    }
    for (int i = 0; i < im.width * im.height; i++) {
      s->depth[i] = 1e30f;
    }
  }
  s->pixels = im;
  s->id = zr_next_id++;
  s->target = target;
  zr_surface **bucket = zr_bucket(s->id);
  s->next = *bucket;
  *bucket = s;
  return (Texture2D){s->id, im.width, im.height, im.mipmaps, im.format};
}

static inline Texture2D LoadTextureFromImage(Image im) {
  return zr_texture(ImageCopy(im), false);
}

typedef enum {
  CUBEMAP_LAYOUT_AUTO_DETECT = 0,
  CUBEMAP_LAYOUT_LINE_VERTICAL,
  CUBEMAP_LAYOUT_LINE_HORIZONTAL,
  CUBEMAP_LAYOUT_CROSS_THREE_BY_FOUR,
  CUBEMAP_LAYOUT_CROSS_FOUR_BY_THREE
} CubemapLayout;

/* Store faces in +X, -X, +Y, -Y, +Z, -Z order. Each cell index is
 * relative to the source grid, read left to right, top to bottom. */
static inline TextureCubemap LoadTextureCubemap(Image image, int layout) {
  static const int columns[] = {0, 1, 6, 3, 4};
  static const int rows[] = {0, 6, 1, 4, 3};
  static const int tall[] = {4, 10, 1, 7, 3, 5};
  static const int wide[] = {6, 4, 1, 9, 5, 7};
  if (!IsImageValid(image) ||
      !zr_uncompressed_size(image.width, image.height, image.format)) {
    return (TextureCubemap){0};
  }
  if (layout == CUBEMAP_LAYOUT_AUTO_DETECT) {
    for (int i = 1; i <= CUBEMAP_LAYOUT_CROSS_FOUR_BY_THREE; i++) {
      if (image.width % columns[i] == 0 && image.height % rows[i] == 0 &&
          image.width / columns[i] == image.height / rows[i]) {
        layout = i;
        break;
      }
    }
  }
  if (layout < CUBEMAP_LAYOUT_LINE_VERTICAL ||
      layout > CUBEMAP_LAYOUT_CROSS_FOUR_BY_THREE) {
    return (TextureCubemap){0};
  }
  int size = image.width / columns[layout];
  if (size <= 0 || image.width % columns[layout] || image.height % rows[layout] ||
      size != image.height / rows[layout]) {
    return (TextureCubemap){0};
  }
  int stride = GetPixelDataSize(size, 1, image.format);
  int pitch = stride * columns[layout];
  Image strip = {malloc(6 * size * stride), size, 6 * size, 1, image.format};
  if (!strip.data) {
    return (TextureCubemap){0};
  }
  for (int face = 0; face < 6; face++) {
    int cell = layout == CUBEMAP_LAYOUT_CROSS_THREE_BY_FOUR   ? tall[face]
               : layout == CUBEMAP_LAYOUT_CROSS_FOUR_BY_THREE ? wide[face]
                                                              : face;
    int offset =
        (cell / columns[layout]) * size * pitch + (cell % columns[layout]) * stride;
    for (int y = 0; y < size; y++) {
      memcpy((unsigned char *)strip.data + (face * size + y) * stride,
             (unsigned char *)image.data + offset + y * pitch, stride);
    }
  }
  if (image.mipmaps > 1) {
    ImageMipmaps(&strip);
  }
  TextureCubemap cube = zr_texture(strip, false);
  cube.height = cube.width;
  return cube;
}

static inline void SetTextureFilter(Texture2D texture, int filter) {
  zr_surface *s = zr_find(texture.id);
  if (s && filter >= TEXTURE_FILTER_POINT && filter <= TEXTURE_FILTER_TRILINEAR) {
    s->filter = filter;
  } else if (s && filter >= TEXTURE_FILTER_ANISOTROPIC_4X &&
             filter <= TEXTURE_FILTER_ANISOTROPIC_16X) {
    // Like rlgl, keep the magnification and mip filters independent.
    s->anisotropy = 4 << (filter - TEXTURE_FILTER_ANISOTROPIC_4X);
  }
}

static inline void SetTextureWrap(Texture2D texture, int wrap) {
  zr_surface *s = zr_find(texture.id);
  if (s && wrap >= TEXTURE_WRAP_REPEAT && wrap <= TEXTURE_WRAP_MIRROR_CLAMP) {
    s->wrap = wrap;
  }
}

static inline void GenTextureMipmaps(Texture2D *texture) {
  if (!texture) {
    return;
  }
  zr_surface *s = zr_find(texture->id);
  if (!s || !s->pixels.data) {
    return;
  }
  zr_texture_changes(s);
  ImageMipmaps(&s->pixels);
  texture->mipmaps = s->pixels.mipmaps;
}

static inline bool IsTextureValid(Texture2D t) {
  return t.id > 0 && t.width > 0 && t.height > 0 && t.format > 0 && t.mipmaps > 0;
}

static inline void UnloadTexture(Texture2D t) {
  zr_surface **p = zr_bucket(t.id);
  while (*p) {
    zr_surface *s = *p;
    if (s->id == t.id) {
      if (zr_active == s) {
        zr_active = NULL;
      }
      zr_texture_closes(s);
      *p = s->next;
      UnloadImage(s->pixels);
      free(s->depth);
      free(s);
      return;
    }
    p = &s->next;
  }
}

static inline Image LoadImageFromTexture(Texture2D t) {
  zr_surface *s = zr_find(t.id);
  if (!s || !s->pixels.data) {
    return (Image){0};
  }
  Image im = ImageCopy(s->pixels);
  if (s->target) {
    ImageFlipVertical(&im);
  }
  return im;
}

static inline RenderTexture2D LoadRenderTextureEx(int w, int h, int format) {
  RenderTexture2D r = {0};
  if (format < 1 || format > 7) {
    return r;
  }
  Image im = GenImageColor(w, h, BLANK);
  ImageFormat(&im, format);
  if (im.format != format) {
    UnloadImage(im);
    return r;
  }
  r.texture = zr_texture(im, true);
  if (r.texture.id) {
    r.id = r.texture.id;
    r.depth = (Texture2D){zr_next_id++, w, h, 1, 19};
  }
  return r;
}

static inline RenderTexture2D LoadRenderTexture(int w, int h) {
  return LoadRenderTextureEx(w, h, 7);
}

static inline bool IsRenderTextureValid(RenderTexture2D r) {
  return r.id && IsTextureValid(r.texture) && r.depth.id;
}

static inline void UnloadRenderTexture(RenderTexture2D r) {
  UnloadTexture(r.texture);
}

/* Ziran extension for CPU-generated textures. The texture owns this view.
 * Do not draw, resize, unload or replace it until the edit ends. */
static inline Image ZrBeginTextureEdit(Texture2D t) {
  zr_surface *s = zr_find(t.id);
  if (!s || s->target || s->pixels.mipmaps != 1 ||
      s->pixels.format != PIXELFORMAT_UNCOMPRESSED_R8G8B8A8) {
    return (Image){0};
  }
  return s->pixels;
}

static inline void ZrEndTextureEdit(Texture2D t, Rectangle changed) {
  zr_surface *s = zr_find(t.id);
  if (!s || !s->pixels.data) {
    return;
  }
  int x = changed.x, y = changed.y, w = changed.width, h = changed.height;
  if (x < 0 || y < 0 || w < 1 || h < 1 || w > s->pixels.width - x ||
      h > s->pixels.height - y) {
    zr_texture_changes(s);
  } else {
    zr_texture_dirty(s, x, y, w, h);
  }
}

/* Ziran extension. A GPU window holds its own copy of each texture it draws.
 * Free the one in memory once the window has it. The texture still draws and
 * takes UpdateTexture and UpdateTextureRec. It can no longer be edited in
 * place, read back or drawn into a render texture. False leaves the texture as
 * it was, which is what every other window does. */
static inline bool ZrKeepTextureInWindow(Texture2D t) {
  zr_surface *s = zr_find(t.id);
  if (!s || !zr_gpu2d_window || s->target || s->pixels.mipmaps != 1 ||
      s->pixels.format != PIXELFORMAT_UNCOMPRESSED_R8G8B8A8) {
    return false;
  }
  if (s->pixels.data) {
    if (!zr_send_texture(s)) {
      return false;
    }
    UnloadImage(s->pixels);
    s->pixels.data = NULL;
  }
  return true;
}

static inline void UpdateTextureRec(Texture2D t, Rectangle rec, const void *p) {
  zr_surface *s = zr_find(t.id);
  if (!s || !p) {
    return;
  }
  Image im = s->pixels;
  int x = rec.x, y = rec.y, w = rec.width, h = rec.height,
      step = GetPixelDataSize(1, 1, im.format);
  if (x < 0 || y < 0 || w < 1 || h < 1 || w > im.width - x || h > im.height - y) {
    return;
  }
  if (!im.data) {
    if (!zr_send_pixels(s, x, y, w, h, p, w)) {
      TraceLog(LOG_ERROR, "Could not update a texture of the window");
    }
    return;
  }
  if (s->target || im.format != PIXELFORMAT_UNCOMPRESSED_R8G8B8A8) {
    zr_texture_changes(s);
  } else {
    zr_texture_dirty(s, x, y, w, h);
  }
  if (!s->target && w == im.width) {
    memcpy((unsigned char *)im.data + y * w * step, p, w * h * step);
    return;
  }
  for (int j = 0; j < h; j++) {
    int row = s->target ? im.height - y - j - 1 : y + j;
    memcpy((unsigned char *)im.data + (row * im.width + x) * step,
           (const unsigned char *)p + j * w * step, w * step);
  }
}

static inline void UpdateTexture(Texture2D t, const void *pixels) {
  UpdateTextureRec(t, (Rectangle){0, 0, t.width, t.height}, pixels);
}

static inline void BeginTextureMode(RenderTexture2D r) {
  zr_surface *s = zr_find(r.texture.id);
  if (s && s->target) {
    zr_texture_changes(s);
    zr_active = s;
  }
}

static inline void EndTextureMode(void) {
  zr_active = NULL;
}

static inline void BeginScissorMode(int x, int y, int w, int h) {
  zr_clip = (Rectangle){x, y, w, h};
  zr_clipping = true;
}

static inline void EndScissorMode(void) {
  zr_clipping = false;
}

static inline void BeginMode2D(Camera2D camera) {
  zr_view = camera;
  zr_camera = true;
}

static inline void EndMode2D(void) {
  zr_camera = false;
}

/* Stereo projection is applied after the camera transform. Each eye uses
 * half the active framebuffer and its own view offset and frustum. */
static bool zr_stereo;
static VrStereoConfig zr_eyes;

// The configuration owns no allocations. The pinned API reports this through
// the trace callback and preserves both the caller's value and any active copy.
static inline void UnloadVrStereoConfig(VrStereoConfig config) {
  (void)config;
  TraceLog(LOG_INFO, "UnloadVrStereoConfig not implemented in rcore.c");
}

static inline void BeginVrStereoMode(VrStereoConfig config) {
  zr_eyes = config;
  zr_stereo = true;
}

static inline void EndVrStereoMode(void) {
  zr_stereo = false;
}

static inline void BeginMode3D(Camera3D camera) {
  zr_view3 = camera;
  zr_space = true;
  rlEnableDepthTest();
}

static inline void EndMode3D(void) {
  zr_gpu_close();
  zr_space = false;
  rlDisableDepthTest();
}

static inline void ClearBackground(Color c) {
  Image im = zr_canvas();
  if (zr_remote_clear(c)) {
    /* The host holds this canvas. */
  } else if (!zr_clipping && im.format == 7) {
    ImageClearBackground(&im, c);
  } else {
    if (!zr_active) {
      zr_screen_local();
    }
    for (int y = 0; y < im.height; y++) {
      for (int x = 0; x < im.width; x++) {
        if (!zr_clipping || CheckCollisionPointRec((Vector2){x, y}, zr_clip)) {
          SetPixelColor((unsigned char *)im.data +
                            (y * im.width + x) * GetPixelDataSize(1, 1, im.format),
                        c, im.format);
        }
      }
    }
  }
  float *depth = zr_active ? zr_active->depth : zr_screen_depth;
  if (depth) {
    for (int i = 0; i < im.width * im.height; i++) {
      depth[i] = 1e30f;
    }
  }
}

static inline void SetConfigFlags(unsigned int flags) {
  CORE.Window.flags |= flags;
}

static inline bool IsWindowState(unsigned int flag) {
  return (CORE.Window.flags & flag) == flag;
}

static inline bool IsWindowHidden(void) {
  return IsWindowState(FLAG_WINDOW_HIDDEN);
}

static inline bool IsWindowFullscreen(void) {
  return IsWindowState(FLAG_FULLSCREEN_MODE);
}

static inline bool IsWindowMinimized(void) {
  return IsWindowState(FLAG_WINDOW_MINIMIZED);
}

static inline bool IsWindowMaximized(void) {
  return IsWindowState(FLAG_WINDOW_MAXIMIZED);
}

static inline bool IsWindowFocused(void) {
  return !IsWindowState(FLAG_WINDOW_UNFOCUSED);
}

static inline bool IsWindowReady(void) {
  return CORE.Window.ready;
}

static inline bool WindowShouldClose(void) {
  return CORE.Window.shouldClose || !IsWindowReady();
}

static inline int GetScreenWidth(void) {
  return zr_screen.width;
}

static inline int GetScreenHeight(void) {
  return zr_screen.height;
}

static inline int GetRenderWidth(void) {
  return zr_canvas().width;
}

static inline int GetRenderHeight(void) {
  return zr_canvas().height;
}

static inline bool IsWindowResized(void) {
  return CORE.Window.resizedLastFrame;
}

#if defined(ZIRAN_STDIO_H) && !defined(ZIRAN_RAYLIB_OFFSCREEN)
#include "window.h"
#include "gamepad.h"
#endif

static inline void SetWindowSize(int width, int height) {
  if (!IsWindowReady()) {
    return;
  }
  Image next = GenImageColor(width, height, BLACK);
  if (!next.data) {
    return;
  }
#if defined(ZIRAN_STDIO_H) && !defined(ZIRAN_RAYLIB_OFFSCREEN)
  if (zr_host_window && !zr_window_command("size", width, height)) {
    UnloadImage(next);
    return;
  }
#endif
  zr_reset_screen_depth();
  zr_remote_stop();
  zr_replace_image(&zr_screen, next);
  CORE.Window.resizedLastFrame = true;
}

static inline void zr_init_window(int width, int height, const char *title,
                                  bool gpu2d) {
  if (gpu2d && IsWindowHidden()) {
    return;
  }
  if (IsWindowReady()) {
    return;
  }
#if !defined(ZIRAN_STDIO_H) || defined(ZIRAN_RAYLIB_OFFSCREEN)
  if (!IsWindowHidden()) {
    TraceLog(LOG_ERROR, "ZX requires FLAG_WINDOW_HIDDEN for an offscreen surface");
    return;
  }
#endif
  zr_screen = GenImageColor(width, height, BLACK);
  if (!IsImageValid(zr_screen)) {
    return;
  }
#if defined(ZIRAN_STDIO_H) && !defined(ZIRAN_RAYLIB_OFFSCREEN)
  if (!IsWindowHidden()) {
    zr_host_window = zx_truth(zr_window_request(
        gpu2d ? "openGPU2D" : "open", width, height, zxv_string(title ? title : "")));
    if (!zr_host_window) {
      UnloadImage(zr_screen);
      zr_screen = (Image){0};
      TraceLog(LOG_ERROR, "Could not open a host window");
      return;
    }
    zr_gpu2d_window = gpu2d;
    unsigned int flags = CORE.Window.flags;
    CORE.Window.flags = 0;
    SetWindowState(flags);
  }
#endif
  CORE.Window.ready = IsImageValid(zr_screen);
  CORE.Time.base = zr_seconds();
  CORE.Window.title = title;
  CORE.Window.shouldClose = false;
  CORE.Input.Mouse.scale = (Vector2){1, 1};
  CORE.Input.Mouse.currentPosition = (Vector2){width / 2, height / 2};
  CORE.Input.Keyboard.exitKey = KEY_ESCAPE;
  GESTURES.enabledFlags = 0xffffffffU;
}

static inline void InitWindow(int width, int height, const char *title) {
  zr_init_window(width, height, title, false);
}

static inline bool ZrInitWindowGPU2D(int width, int height, const char *title) {
  zr_init_window(width, height, title, true);
  return zr_gpu2d_window && IsWindowReady() && !zr_gpu2d_error;
}

static inline bool ZrWindowGPUError(void) {
  return zr_gpu2d_error;
}

static inline bool ZrIsLinuxWindowHost(void) {
#if defined(ZIRAN_STDIO_H) && !defined(ZIRAN_RAYLIB_OFFSCREEN)
  char platform[32];
  return zr_window_string(zr_window_request("gamepadPlatform", 0, 0, zx_null()),
                          platform, sizeof platform) &&
         !strcmp(platform, "Linux");
#else
  return false;
#endif
}

static inline void zr_close_default_font(void);
static inline void zr_close_shaders(void);
static inline void zr_gpu_close_programs(void);

static inline void CloseWindow(void) {
#if defined(ZIRAN_STDIO_H) && !defined(ZIRAN_RAYLIB_OFFSCREEN)
  zr_clear_mappings();
  zr_gpu_close_programs();
  zr_x11_window = 0;
  free(zr_clipboard_text);
  zr_clipboard_text = NULL;
  if (zr_host_window) {
    zr_held_event.waiting = false;
    zr_clear_pending_drop();
    UnloadDroppedFiles(zr_dropped);
    zr_window_command("close", 0, 0);
    zr_remote_close();
    for (int i = 0; i < ZR_SURFACE_BUCKETS; i++) {
      for (zr_surface *s = zr_surfaces[i]; s; s = s->next) {
        s->sent = false;
      }
    }
    zr_host_window = false;
  }
#endif
  zr_gpu2d_window = zr_gpu2d_error = false;
  zr_close_default_font();
  zr_close_shaders();
  for (int i = 0; i < ZR_SURFACE_BUCKETS; i++) {
    while (zr_surfaces[i]) {
      Texture2D t = {0};
      t.id = zr_surfaces[i]->id;
      UnloadTexture(t);
    }
  }
  zr_reset_screen_depth();
  UnloadImage(zr_screen);
  zr_screen = (Image){0};
  memset(&CORE, 0, sizeof(CORE));
  zr_clipping = false;
  zr_camera = false;
  zr_space = false;
  rlDisableDepthTest();
  zr_stereo = false;
  EndBlendMode();
  zr_custom = (zr_blend_pair){0};
  zr_separate = (zr_blend_pair){0};
  GESTURES.current = 0;
  zr_touch = (zr_gesture_state){0};
}

static inline Image LoadImageFromScreen(void) {
#if defined(ZIRAN_STDIO_H) && !defined(ZIRAN_RAYLIB_OFFSCREEN)
  if (zr_gpu2d_window) {
    return zr_read_canvas() ? ImageCopy(zr_screen) : (Image){0};
  }
#endif
  zr_screen_local();
  return ImageCopy(zr_screen);
}

static inline Vector2 GetWorldToScreen(Vector3 p, Camera camera) {
  return GetWorldToScreenEx(p, camera, GetScreenWidth(), GetScreenHeight());
}

static inline Ray GetScreenToWorldRay(Vector2 p, Camera camera) {
  return GetScreenToWorldRayEx(p, camera, GetScreenWidth(), GetScreenHeight());
}

static inline void SetGesturesEnabled(unsigned int flags) {
  GESTURES.enabledFlags = flags;
}

static inline int GetGestureDetected(void) {
  return GESTURES.current & GESTURES.enabledFlags;
}

static inline bool IsGestureDetected(unsigned int gesture) {
  return (unsigned int)GetGestureDetected() == gesture;
}

static inline void SetMousePosition(int x, int y) {
#if defined(ZIRAN_STDIO_H) && !defined(ZIRAN_RAYLIB_OFFSCREEN)
  if (zr_host_window) {
    zr_window_command("warp", x, y);
  }
#endif
  CORE.Input.Mouse.currentPosition = (Vector2){x, y};
}

static inline void PollInputEvents(void) {
  if (zr_pump_audio) {
    zr_pump_audio();
  }
  CORE.Window.resizedLastFrame = false;
  CORE.Input.Keyboard.keyPressedQueueCount = 0;
  CORE.Input.Keyboard.charPressedQueueCount = 0;
  memcpy(CORE.Input.Keyboard.previousKeyState, CORE.Input.Keyboard.currentKeyState,
         sizeof(CORE.Input.Keyboard.currentKeyState));
  memset(CORE.Input.Keyboard.keyRepeatInFrame, 0,
         sizeof(CORE.Input.Keyboard.keyRepeatInFrame));
  memcpy(CORE.Input.Mouse.previousButtonState, CORE.Input.Mouse.currentButtonState,
         sizeof(CORE.Input.Mouse.currentButtonState));
  CORE.Input.Mouse.previousPosition = CORE.Input.Mouse.currentPosition;
  CORE.Input.Mouse.previousWheelMove = CORE.Input.Mouse.currentWheelMove;
  CORE.Input.Mouse.currentWheelMove = (Vector2){0};
  memcpy(CORE.Input.Touch.previousTouchState, CORE.Input.Touch.currentTouchState,
         sizeof(CORE.Input.Touch.currentTouchState));
  memset(CORE.Input.Gamepad.ready, 0, sizeof(CORE.Input.Gamepad.ready));
  memcpy(CORE.Input.Touch.previousPosition, CORE.Input.Touch.position,
         sizeof(CORE.Input.Touch.position));
#if defined(ZIRAN_STDIO_H) && !defined(ZIRAN_RAYLIB_OFFSCREEN)
  zr_poll_gamepads();
  zr_poll_window();
#endif
  CORE.Input.Touch.position[0] = CORE.Input.Mouse.currentPosition;
  UpdateGestures();
}

static inline void BeginDrawing(void) {
  CORE.Time.current = GetTime();
  CORE.Time.update = CORE.Time.current - CORE.Time.previous;
  CORE.Time.previous = CORE.Time.current;
  zr_camera = false;
  zr_space = false;
  rlDisableDepthTest();
  zr_active = NULL;
}

static inline void EndDrawing(void) {
  zr_record_input();
#if defined(ZIRAN_STDIO_H) && !defined(ZIRAN_RAYLIB_OFFSCREEN)
  if (zr_host_window) {
    SwapScreenBuffer();
  }
#endif
  CORE.Time.current = GetTime();
  CORE.Time.draw = CORE.Time.current - CORE.Time.previous;
  CORE.Time.frame = CORE.Time.update + CORE.Time.draw;
  if (CORE.Time.frame < CORE.Time.target) {
    WaitTime(CORE.Time.target - CORE.Time.frame);
    double finished = GetTime();
    CORE.Time.frame += finished - CORE.Time.current;
    CORE.Time.current = finished;
  }
  CORE.Time.previous = CORE.Time.current;
  CORE.Time.frameCounter++;
  PollInputEvents();
}
