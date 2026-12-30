/* Only the optional host service touches an OS window. Hidden surfaces remain
 * usable with no display, service or event loop. */
#include <zx.h>
#include <limits.h>
static bool zr_host_window;

static inline zx_value zr_window_request(const char *operation, int x, int y,
                                         zx_value data) {
  zx_value request = zx_array();
  zx_set(request, 0, zxv_string(operation));
  zx_set(request, 1, x);
  zx_set(request, 2, y);
  zx_set(request, 3, data);
  return zxv_call1(zxv_value_service("host"), request);
}

static inline zx_value zr_window_query(const char *operation, int x, int y) {
  if (!zr_host_window) {
    return zx_undefined();
  }
  return zr_window_request(operation, x, y, zx_null());
}

static inline void zr_window_sleep(double seconds) {
  /* Milliseconds and the microseconds after them. */
  int us = seconds < 1 ? (int)(seconds * 1e6) : 1000000;
  if (zr_host_window && us) {
    zr_window_request("sleep", us / 1000, us % 1000, zx_null());
  }
}

static inline bool zr_window_command(const char *operation, int x, int y) {
  return zx_truth(zr_window_query(operation, x, y));
}

static inline int zr_window_number(zx_value value) {
  return zxv_is_number(value) ? (int)zx_number(value) : 0;
}

static inline Vector2 zr_window_vector(zx_value value) {
  if (!zxv_is_array(value)) {
    return (Vector2){0};
  }
  return (Vector2){zx_number(zx_get(value, 0)), zx_number(zx_get(value, 1))};
}

static inline const char *zr_window_string(zx_value value, char *out, int capacity) {
  if (!zxv_is_string(value)) {
    return NULL;
  }
  int length = 0;
  for (int i = 0; i < zx_length(value); i++) {
    int cp = zx_char_code(value, i);
    if (cp >= 0xd800 && cp < 0xdc00 && i + 1 < zx_length(value)) {
      int low = zx_char_code(value, i + 1);
      if (low >= 0xdc00 && low <= 0xdfff) {
        cp = 0x10000 + (cp - 0xd800) * 1024 + low - 0xdc00;
        i++;
      }
    }
    int bytes = 0;
    const char *p = CodepointToUTF8(cp, &bytes);
    if (length + bytes >= capacity) {
      break;
    }
    memcpy(out + length, p, bytes);
    length += bytes;
  }
  out[length] = 0;
  return out;
}

static inline void zr_pack_pixels(zx_value pixels, int start, Image image) {
  for (int y = 0; y < image.height; y++) {
    for (int x = 0; x < image.width; x++) {
      Color c = GetImageColor(image, x, y);
      zx_set(pixels, start + y * image.width + x, (double)(unsigned int)ColorToInt(c));
    }
  }
}

static inline void zr_window_pixels(const char *operation, Image image) {
  if (!zr_host_window || !IsImageValid(image)) {
    return;
  }
  zx_value pixels = zx_array();
  zr_pack_pixels(pixels, 0, image);
  if (!zx_truth(zr_window_request(operation, image.width, image.height, pixels))) {
    TraceLog(LOG_WARNING, "Could not submit window pixels");
  }
}

static inline void SwapScreenBuffer(void);

static inline void SetWindowIcon(Image icon) {
  zr_window_pixels("icon", icon);
}

static inline void SetWindowIcons(Image *images, int count) {
  if (!zr_host_window || !images || count <= 0) {
    return;
  }
  zx_value pixels = zx_array();
  int offset = 0;
  for (int i = 0; i < count; i++) {
    Image icon = images[i];
    if (!IsImageValid(icon) || icon.format != PIXELFORMAT_UNCOMPRESSED_R8G8B8A8 ||
        icon.width > (4194304 - offset - 2) / icon.height) {
      TraceLog(LOG_WARNING, "Invalid window icon list");
      return;
    }
    zx_set(pixels, offset, icon.width);
    zx_set(pixels, offset + 1, icon.height);
    zr_pack_pixels(pixels, offset + 2, icon);
    offset += 2 + icon.width * icon.height;
  }
  if (!zx_truth(zr_window_request("icons", 0, 0, pixels))) {
    TraceLog(LOG_WARNING, "Could not submit window icon list");
  }
}

static unsigned long zr_x11_window;

static inline void *GetWindowHandle(void) {
  // The GLFW X11 interface returns the address of a Window, not an XID cast
  // to a pointer. No native address crosses the provider boundary.
  zr_x11_window = 0;
  zx_value handle = zr_window_query("x11Window", 0, 0);
  if (!zxv_is_number(handle)) {
    return NULL;
  }
  zr_x11_window = (unsigned long)zx_number(handle);
  return zr_x11_window ? &zr_x11_window : NULL;
}

static char *zr_clipboard_text;

static inline const char *GetClipboardText(void) {
  free(zr_clipboard_text);
  zr_clipboard_text = NULL;
  zx_value text = zr_window_query("clipboardRead", 0, 0);
  if (!zxv_is_string(text) || zx_length(text) > (INT_MAX - 1) / 3) {
    return NULL;
  }
  int size = 3 * (int)zx_length(text) + 1;
  zr_clipboard_text = malloc(size);
  return zr_clipboard_text ? zr_window_string(text, zr_clipboard_text, size) : NULL;
}

static inline void SetClipboardText(const char *text) {
  if (text && zr_host_window) {
    zx_value result = zr_window_request("clipboardWrite", 0, 0, zxv_string(text));
    if (zxv_equal(result, zxv_boolean(0))) {
      TraceLog(LOG_WARNING, "Could not write clipboard text");
    }
  }
}

static inline void OpenURL(const char *url) {
  if (url && !strchr(url, '\'')) {
    zr_window_request("openURL", 0, 0, zxv_string(url));
  }
}

static inline void SetWindowTitle(const char *title) {
  if (title && zr_host_window) {
    zr_window_request("title", 0, 0, zxv_string(title));
  }
}

static inline void SetWindowPosition(int x, int y) {
  zr_window_command("position", x, y);
}

static inline Vector2 GetWindowPosition(void) {
  return zr_window_vector(zr_window_query("getPosition", 0, 0));
}

static inline void SetWindowMinSize(int width, int height) {
  zr_window_command("minSize", width, height);
}

static inline void SetWindowMaxSize(int width, int height) {
  zr_window_command("maxSize", width, height);
}

static inline void SetWindowOpacity(float opacity) {
  if (isfinite(opacity)) {
    zr_window_command("opacity", (int)round(zr_clamp(opacity, 0, 1) * 1000), 0);
  }
}

static inline void SetWindowFocused(void) {
  zr_window_command("focus", 0, 0);
}

static inline Vector2 GetWindowScaleDPI(void) {
  return zr_window_vector(zr_window_query("scale", 0, 0));
}

static inline int GetMonitorCount(void) {
  return zr_window_number(zr_window_query("monitorCount", 0, 0));
}

static inline int GetCurrentMonitor(void) {
  return zr_window_number(zr_window_query("monitorIndex", 0, 0));
}

static inline int zr_monitor_number(int monitor, int field) {
  zx_value info = zr_window_query("monitor", monitor, 0);
  return zxv_is_array(info) ? zr_window_number(zx_get(info, field)) : 0;
}

static inline Vector2 GetMonitorPosition(int monitor) {
  return zr_window_vector(zr_window_query("monitor", monitor, 0));
}

static inline int GetMonitorWidth(int monitor) {
  return zr_monitor_number(monitor, 2);
}

static inline int GetMonitorHeight(int monitor) {
  return zr_monitor_number(monitor, 3);
}

static inline int GetMonitorPhysicalWidth(int monitor) {
  return zr_monitor_number(monitor, 4);
}

static inline int GetMonitorPhysicalHeight(int monitor) {
  return zr_monitor_number(monitor, 5);
}

static inline int GetMonitorRefreshRate(int monitor) {
  return zr_monitor_number(monitor, 6);
}

static inline const char *GetMonitorName(int monitor) {
  static char name[256];
  zx_value info = zr_window_query("monitor", monitor, 0);
  const char *label =
      zxv_is_array(info) ? zr_window_string(zx_get(info, 7), name, sizeof name) : NULL;
  return label ? label : "";
}

static inline void SetWindowMonitor(int monitor) {
  if (monitor >= 0 && monitor < GetMonitorCount()) {
    Vector2 at = GetMonitorPosition(monitor);
    SetWindowPosition(at.x + (GetMonitorWidth(monitor) - zr_screen.width) / 2,
                      at.y + (GetMonitorHeight(monitor) - zr_screen.height) / 2);
  }
}

static inline void zr_window_flag(unsigned flag, bool enabled) {
  if (enabled) {
    CORE.Window.flags |= flag;
  } else {
    CORE.Window.flags &= ~flag;
  }
}

static inline void MaximizeWindow(void) {
  if (IsWindowState(FLAG_WINDOW_RESIZABLE) && zr_window_command("maximize", 0, 0)) {
    zr_window_flag(FLAG_WINDOW_MAXIMIZED, true);
    zr_window_flag(FLAG_WINDOW_MINIMIZED, false);
  }
}

static inline void MinimizeWindow(void) {
  /* The window manager acknowledges minimization asynchronously. SDL may
   * ignore a restore request issued before it has seen the minimize event. */
  zr_window_command("minimize", 0, 0);
}

static inline void RestoreWindow(void) {
  if (zr_window_command("restore", 0, 0)) {
    zr_window_flag(FLAG_WINDOW_MAXIMIZED | FLAG_WINDOW_MINIMIZED, false);
  }
}

static inline void zr_fullscreen(unsigned flag, int mode) {
  bool enabled = !IsWindowState(flag);
  if (zr_window_command("fullscreen", enabled ? mode : 0, 0)) {
    zr_window_flag(FLAG_FULLSCREEN_MODE | FLAG_BORDERLESS_WINDOWED_MODE, false);
    zr_window_flag(flag, enabled);
  }
}

static inline void ToggleFullscreen(void) {
  zr_fullscreen(FLAG_FULLSCREEN_MODE, 1);
}

static inline void ToggleBorderlessWindowed(void) {
  zr_fullscreen(FLAG_BORDERLESS_WINDOWED_MODE, 2);
}

static inline void zr_change_flags(unsigned flags, bool enabled) {
  if ((flags & FLAG_WINDOW_HIDDEN) && zr_window_command("visible", !enabled, 0)) {
    zr_window_flag(FLAG_WINDOW_HIDDEN, enabled);
  }
  if ((flags & FLAG_WINDOW_RESIZABLE) && zr_window_command("resizable", enabled, 0)) {
    zr_window_flag(FLAG_WINDOW_RESIZABLE, enabled);
  }
  if ((flags & FLAG_WINDOW_UNDECORATED) &&
      zr_window_command("decorated", !enabled, 0)) {
    zr_window_flag(FLAG_WINDOW_UNDECORATED, enabled);
  }
  if ((flags & FLAG_WINDOW_TOPMOST) && zr_window_command("topmost", enabled, 0)) {
    zr_window_flag(FLAG_WINDOW_TOPMOST, enabled);
  }
  if ((flags & FLAG_FULLSCREEN_MODE) && IsWindowFullscreen() != enabled) {
    ToggleFullscreen();
  }
  if ((flags & FLAG_BORDERLESS_WINDOWED_MODE) &&
      IsWindowState(FLAG_BORDERLESS_WINDOWED_MODE) != enabled) {
    ToggleBorderlessWindowed();
  }
  if (enabled) {
    if (flags & FLAG_WINDOW_MINIMIZED) {
      MinimizeWindow();
    }
    if (flags & FLAG_WINDOW_MAXIMIZED) {
      MaximizeWindow();
    }
  } else if (flags & CORE.Window.flags &
             (FLAG_WINDOW_MINIMIZED | FLAG_WINDOW_MAXIMIZED)) {
    RestoreWindow();
  }
  zr_window_flag(flags & FLAG_WINDOW_ALWAYS_RUN, enabled);
}

static inline void SetWindowState(unsigned int flags) {
  zr_change_flags(flags, true);
}

static inline void ClearWindowState(unsigned int flags) {
  zr_change_flags(flags, false);
}

static inline void EnableEventWaiting(void) {
  CORE.Window.eventWaiting = true;
}

static inline void DisableEventWaiting(void) {
  CORE.Window.eventWaiting = false;
}

static inline void ShowCursor(void) {
  if (zr_window_command("cursorVisible", 1, 0)) {
    CORE.Input.Mouse.cursorHidden = false;
  }
}

static inline void HideCursor(void) {
  if (zr_window_command("cursorVisible", 0, 0)) {
    CORE.Input.Mouse.cursorHidden = true;
  }
}

static inline bool IsCursorHidden(void) {
  return CORE.Input.Mouse.cursorHidden;
}

static inline bool IsCursorOnScreen(void) {
  return CORE.Input.Mouse.cursorOnScreen;
}

static inline void SetMouseCursor(int cursor) {
  static const int ids[] = {0, 0, 1, 3, 11, 7, 8, 5, 6, 9, 10};
  if (cursor >= 0 && cursor <= MOUSE_CURSOR_NOT_ALLOWED &&
      zr_window_command("cursor", ids[cursor], 0)) {
    CORE.Input.Mouse.cursor = cursor;
  }
}

static inline void SetMousePosition(int x, int y);

static inline void zr_lock_cursor(bool lock) {
  if (zr_window_command("cursorLocked", lock, 0)) {
    CORE.Input.Mouse.cursorLocked = lock;
    if (lock) {
      HideCursor();
    } else {
      ShowCursor();
    }
    SetMousePosition(zr_screen.width / 2, zr_screen.height / 2);
    CORE.Input.Mouse.previousPosition = CORE.Input.Mouse.currentPosition;
  }
}

static inline void EnableCursor(void) {
  zr_lock_cursor(false);
}

static inline void DisableCursor(void) {
  zr_lock_cursor(true);
}

/* USB keyboard usage IDs are layout independent. Text labels come from the
 * active keyboard layout supplied by the host. */
static inline int zr_usage_key(int usage) {
  static const int special[] = {
      KEY_ENTER,  KEY_ESCAPE,    KEY_BACKSPACE,    KEY_TAB,           KEY_SPACE,
      KEY_MINUS,  KEY_EQUAL,     KEY_LEFT_BRACKET, KEY_RIGHT_BRACKET, KEY_BACKSLASH,
      0,          KEY_SEMICOLON, KEY_APOSTROPHE,   KEY_GRAVE,         KEY_COMMA,
      KEY_PERIOD, KEY_SLASH,     KEY_CAPS_LOCK};
  static const int navigation[] = {
      KEY_PRINT_SCREEN, KEY_SCROLL_LOCK, KEY_PAUSE,  KEY_INSERT,    KEY_HOME,
      KEY_PAGE_UP,      KEY_DELETE,      KEY_END,    KEY_PAGE_DOWN, KEY_RIGHT,
      KEY_LEFT,         KEY_DOWN,        KEY_UP,     KEY_NUM_LOCK,  KEY_KP_DIVIDE,
      KEY_KP_MULTIPLY,  KEY_KP_SUBTRACT, KEY_KP_ADD, KEY_KP_ENTER,  KEY_KP_1,
      KEY_KP_2,         KEY_KP_3,        KEY_KP_4,   KEY_KP_5,      KEY_KP_6,
      KEY_KP_7,         KEY_KP_8,        KEY_KP_9,   KEY_KP_0,      KEY_KP_DECIMAL};
  if (usage >= 4 && usage <= 29) {
    return KEY_A + usage - 4;
  }
  if (usage >= 30 && usage <= 39) {
    return KEY_ZERO + (usage - 29) % 10;
  }
  if (usage >= 40 && usage <= 57) {
    return special[usage - 40];
  }
  if (usage >= 58 && usage <= 69) {
    return KEY_F1 + usage - 58;
  }
  if (usage >= 70 && usage <= 99) {
    return navigation[usage - 70];
  }
  static const int modifiers[] = {KEY_LEFT_CONTROL, KEY_LEFT_SHIFT,    KEY_LEFT_ALT,
                                  KEY_LEFT_SUPER,   KEY_RIGHT_CONTROL, KEY_RIGHT_SHIFT,
                                  KEY_RIGHT_ALT,    KEY_RIGHT_SUPER};
  if (usage >= 224 && usage <= 231) {
    return modifiers[usage - 224];
  }
  return KEY_NULL;
}

static inline const char *GetKeyName(int key) {
  static char label[16];
  if (key <= 0) {
    return NULL;
  }
  for (int i = 4; i < 100; i++) {
    if (zr_usage_key(i) == key) {
      return zr_window_string(zr_window_query("keyName", i, 0), label, 16);
    }
  }
  return NULL;
}

/* Publish a drop only once the whole batch has arrived. The returned list is
 * borrowed until unload, the next completed drop or window close. */
static FilePathList zr_dropped;
static zr_listing zr_pending_drop;

static inline bool IsFileDropped(void) {
  return zr_dropped.count != 0;
}

static inline FilePathList LoadDroppedFiles(void) {
  return zr_dropped;
}

static inline void UnloadDroppedFiles(FilePathList files) {
  if (files.paths && files.paths == zr_dropped.paths) {
    UnloadDirectoryFiles(zr_dropped);
    zr_dropped = (FilePathList){0};
  }
}

static inline void zr_clear_pending_drop(void) {
  UnloadDirectoryFiles(zr_pending_drop.list);
  zr_pending_drop = (zr_listing){0};
}

static inline void zr_drop_event(int phase, zx_value value) {
  if (phase == 0) {
    zr_clear_pending_drop();
    zr_pending_drop.collect = true;
  } else if (phase == 1 && zr_pending_drop.collect) {
    /* Each UTF-16 unit needs at most three UTF-8 bytes. */
    int units = zxv_is_string(value) ? zx_length(value) : 0;
    int size = units > 0 && units <= (INT_MAX - 1) / 3 ? 3 * units + 1 : 0;
    char *path = size ? malloc(size) : NULL;
    if (!path || !zr_window_string(value, path, size) ||
        !zr_list_add(&zr_pending_drop, path, false)) {
      zr_clear_pending_drop();
      TraceLog(LOG_WARNING, "Could not receive dropped file paths");
    }
    free(path);
  } else if (phase == 2 && zr_pending_drop.list.count) {
    UnloadDroppedFiles(zr_dropped);
    zr_dropped = zr_pending_drop.list;
    zr_pending_drop = (zr_listing){0};
  }
}

/* An event kept for the next frame. */
static struct {
  bool waiting;
  int kind, x, y;
} zr_held_event;

/* A program looks at the buttons and keys once a frame. When a press and its
 * release arrive together, the release has to wait, or the click is lost. The
 * pointer waits as well, so that a click is seen where it happened. */
static inline bool zr_event_waits(int kind, int x, int y, bool clicked) {
  if (kind == 5) {
    return clicked && (x != CORE.Input.Mouse.currentPosition.x ||
                       y != CORE.Input.Mouse.currentPosition.y);
  }
  if (kind == 6 && x >= 0 && x < 8) {
    int button = x == 1 ? 2 : x == 2 ? 1 : x;
    int now = CORE.Input.Mouse.currentButtonState[button];
    if (now == y) {
      return false;
    }
    /* Give a drag its last position while the button is still down. */
    return now != CORE.Input.Mouse.previousButtonState[button] ||
           (now && (CORE.Input.Mouse.currentPosition.x !=
                        CORE.Input.Mouse.previousPosition.x ||
                    CORE.Input.Mouse.currentPosition.y !=
                        CORE.Input.Mouse.previousPosition.y));
  }
  if (kind == 7) {
    int key = zr_usage_key(x);
    if (key > 0 && key < 512) {
      bool now = CORE.Input.Keyboard.currentKeyState[key] != 0;
      return now != (CORE.Input.Keyboard.previousKeyState[key] != 0) && now != (y != 0);
    }
  }
  return false;
}

static inline void zr_poll_window(void) {
  if (!zr_host_window) {
    return;
  }
  bool clicked = false;
  bool wait = CORE.Window.eventWaiting ||
              (IsWindowMinimized() && !IsWindowState(FLAG_WINDOW_ALWAYS_RUN));
  for (int i = 0; i < 1024; i++) {
    bool held = zr_held_event.waiting;
    int kind = zr_held_event.kind, x = zr_held_event.x, y = zr_held_event.y;
    zx_value event =
        held ? zx_undefined() : zr_window_query("event", wait && i == 0, 0);
    zr_held_event.waiting = false;
    if (!held) {
      if (!zxv_is_array(event)) {
        break;
      }
      kind = zr_window_number(zx_get(event, 0));
      x = zr_window_number(zx_get(event, 1));
      y = zr_window_number(zx_get(event, 2));
      if (zr_event_waits(kind, x, y, clicked)) {
        zr_held_event.waiting = true;
        zr_held_event.kind = kind;
        zr_held_event.x = x;
        zr_held_event.y = y;
        break;
      }
    }
    if (kind == 1) {
      CORE.Window.shouldClose = true;
    } else if (kind == 2 && x > 0 && y > 0 &&
               (x != zr_screen.width || y != zr_screen.height)) {
      Image next = GenImageColor(x, y, BLACK);
      if (next.data) {
        zr_reset_screen_depth();
        zr_remote_stop();
        zr_replace_image(&zr_screen, next);
        CORE.Window.resizedLastFrame = true;
      }
    } else if (kind == 3) {
      CORE.Input.Mouse.cursorOnScreen = x != 0;
    } else if (kind == 4) {
      zr_window_flag(FLAG_WINDOW_UNFOCUSED, !x);
    } else if (kind == 5) {
      CORE.Input.Mouse.currentPosition = (Vector2){x, y};
    } else if (kind == 6 && x >= 0 && x < 8) {
      CORE.Input.Mouse.currentButtonState[x == 1 ? 2 : x == 2 ? 1 : x] = y;
      clicked = true;
    } else if (kind == 7) {
      int key = zr_usage_key(x);
      if (key > 0 && key < 512) {
        CORE.Input.Keyboard.currentKeyState[key] = y != 0;
        CORE.Input.Keyboard.keyRepeatInFrame[key] = y == 2;
        if (y == 1) {
          if (key == CORE.Input.Keyboard.exitKey) {
            CORE.Window.shouldClose = true;
          }
          if (CORE.Input.Keyboard.keyPressedQueueCount < 16) {
            CORE.Input.Keyboard
                .keyPressedQueue[CORE.Input.Keyboard.keyPressedQueueCount++] = key;
          }
        }
      }
    } else if (kind == 12) {
      zr_window_flag(FLAG_FULLSCREEN_MODE, x == 1);
      zr_window_flag(FLAG_BORDERLESS_WINDOWED_MODE, x == 2);
    } else if (kind == 11) {
      zr_window_flag(FLAG_WINDOW_MINIMIZED, x != 0);
      zr_window_flag(FLAG_WINDOW_MAXIMIZED, y != 0);
    } else if (kind == 10) {
      zr_drop_event(x, zx_get(event, 2));
    } else if (kind == 9) {
      CORE.Input.Mouse.cursorLocked = false;
      ShowCursor();
    } else if (kind == 8) {
      CORE.Input.Mouse.currentWheelMove.x += x;
      CORE.Input.Mouse.currentWheelMove.y += y;
    }
  }
}
