/* Draw into the window through its host when that is possible. The host keeps
 * the textures and the canvas, and runs the same arithmetic as raster.h in
 * native code. A frame moves to the host at ClearBackground. A feature that the
 * host lacks brings the pixels back, and drawing goes on here until the next
 * clear. Headless and browser programs always draw here. */
#if defined(ZIRAN_STDIO_H) && !defined(ZIRAN_RAYLIB_OFFSCREEN)
enum { ZR_STATE_WORDS = 15, ZR_REMOTE_WORDS = 65536 };

static int *zr_words;
static int zr_word_count;
static int zr_sent_state[15];
static bool zr_remote, zr_state_sent, zr_gpu_open;
/* Whether the host draws: 0 is unknown, 1 yes and -1 no. */
static int zr_host_draws;

/* An even number of bytes for the host, as text units. Only one engine can make byte
 * strings, and a page could not run a program that contains them. */
static inline zx_value zr_bytes(const void *data, int size) {
  return zxv_units_from(data, (unsigned int)size / 2);
}

/* A requested GPU window must never silently switch to the CPU canvas. */
static inline void zr_gpu2d_fail(const char *reason) {
  if (!zr_gpu2d_error) {
    TraceLog(LOG_ERROR, "GPU window: %s", reason);
  }
  zr_gpu2d_error = true;
  CORE.Window.shouldClose = true;
}

static inline bool zr_run(bool show) {
  int count = zr_word_count;
  zr_word_count = 0;
  if (!count && !show) {
    return true;
  }
  bool ok =
      zx_truth(zr_window_request("drawRun", show, 0, zr_bytes(zr_words, count * 4)));
  if (!ok && zr_gpu2d_window) {
    zr_gpu2d_fail("draw submission failed");
  }
  return ok;
}

static inline void zr_remote_stop(void) {
  zr_gpu_open = false;
  zr_remote = false;
  zr_state_sent = false;
  zr_word_count = 0;
}

static inline void zr_remote_close(void) {
  zr_remote_stop();
  zr_host_draws = 0;
  free(zr_words);
  zr_words = NULL;
}

/* Bring the canvas back so that zr_screen is current again. */
static inline bool zr_read_canvas(void) {
  if (!zr_remote) {
    return false;
  }
  zr_gpu_close();
  if (!zr_run(false)) {
    return false;
  }
  zx_value reply = zr_window_query("drawPixels", 0, 0);
  int size = zr_screen.width * zr_screen.height * 4;
  if (zxv_is_string(reply) && zx_length(reply) == size) {
    char *pixels = zxv_utf8(reply);
    if (pixels) {
      memcpy(zr_screen.data, pixels, size);
      free(pixels);
      return true;
    }
  }
  if (zr_gpu2d_window) {
    zr_gpu2d_fail("canvas read failed");
  }
  return false;
}

static inline void zr_screen_local(void) {
  if (zr_gpu2d_window) {
    zr_gpu2d_fail("unsupported local drawing command");
    return;
  }
  if (zr_remote) {
    zr_read_canvas();
    zr_remote_stop();
  }
}

/* Pending draws still need the old host pixels. Merge successive edits until
 * the texture is sampled again, so hidden textures need no transfers. */
static inline void zr_texture_dirty(zr_surface *s, int x, int y, int w, int h) {
  if (!s->sent) {
    return;
  }
  if (zr_remote && !s->dirty_w) {
    zr_run(false);
  }
  if (s->dirty_w) {
    int right = x + w, bottom = y + h;
    if (right < s->dirty_x + s->dirty_w) {
      right = s->dirty_x + s->dirty_w;
    }
    if (bottom < s->dirty_y + s->dirty_h) {
      bottom = s->dirty_y + s->dirty_h;
    }
    if (x > s->dirty_x) {
      x = s->dirty_x;
    }
    if (y > s->dirty_y) {
      y = s->dirty_y;
    }
    w = right - x;
    h = bottom - y;
  }
  s->dirty_x = x;
  s->dirty_y = y;
  s->dirty_w = w;
  s->dirty_h = h;
}

static inline void zr_texture_changes(zr_surface *s) {
  zr_texture_dirty(s, 0, 0, s->pixels.width, s->pixels.height);
}

static inline void zr_texture_closes(zr_surface *s) {
  bool sent = s->sent;
  zr_texture_changes(s);
  if (sent && zr_host_window) {
    zr_state_sent = false;
    zr_window_request("drawTexture", (int)s->id, 0, zx_null());
  }
}

static inline bool zr_words_ready(void) {
  if (!zr_words) {
    zr_words = malloc(ZR_REMOTE_WORDS * sizeof(int));
  }
  return zr_words != NULL;
}

static inline int *zr_reserve(int count) {
  if (zr_word_count + count > ZR_REMOTE_WORDS) {
    zr_run(false);
  }
  int *at = zr_words + zr_word_count;
  zr_word_count += count;
  return at;
}

/* End the 3D pass, which lays it over the canvas. */
static inline void zr_gpu_close(void) {
  if (zr_gpu_open) {
    zr_reserve(1)[0] = 5;
    zr_gpu_open = false;
  }
}

static inline bool zr_remote_clear(Color c) {
  if (zr_gpu2d_window && !zr_active &&
      (zr_clipping || zr_screen.format != 7 || zr_host_draws < 0 ||
       !zr_words_ready())) {
    zr_gpu2d_fail("cannot clear GPU canvas");
    return true;
  }
  if (!zr_host_window || zr_active || zr_clipping || zr_screen.format != 7 ||
      zr_host_draws < 0) {
    return false;
  }
  if (!zr_words_ready()) {
    return false;
  }
  if (!zr_remote) {
    zr_remote_stop();
  }
  int *at = zr_reserve(4);
  at[0] = 1;
  memcpy(&at[1], &c, 4);
  at[2] = zr_screen.width;
  at[3] = zr_screen.height;
  if (!zr_host_draws) {
    zr_host_draws = zr_run(false) ? 1 : -1;
  }
  zr_remote = zr_host_draws > 0;
  return zr_remote || zr_gpu2d_window;
}

/* Replace part of a texture the window already has. The words waiting to be drawn
 * still need the old pixels. */
static inline bool zr_send_pixels(zr_surface *s, int x, int y, int w, int h,
                                  const void *pixels, int stride) {
  if (h <= 0 || w > (INT32_MAX - 8) / 4 / h) {
    return false;
  }
  int size = 8 + w * h * 4;
  int *patch = malloc(size);
  if (!patch) {
    return false;
  }
  if (!s->pixels.data && zr_remote) {
    zr_run(false);
  }
  patch[0] = x;
  patch[1] = y;
  const Color *src = pixels;
  for (int j = 0; j < h; j++) {
    memcpy(patch + 2 + j * w, src + j * stride, w * 4);
  }
  bool ok = zx_truth(
      zr_window_request("drawTextureRegion", (int)s->id, w, zr_bytes(patch, size)));
  free(patch);
  return ok;
}

static inline bool zr_send_region(zr_surface *s) {
  const Color *src = s->pixels.data;
  int stride = s->pixels.width;
  return zr_send_pixels(s, s->dirty_x, s->dirty_y, s->dirty_w, s->dirty_h,
                        src + s->dirty_y * stride + s->dirty_x, stride);
}

static inline bool zr_send_texture(zr_surface *s) {
  Image im = s->pixels;
  if (s->sent && !s->dirty_w) {
    return true;
  }
  if (s->sent && im.format == PIXELFORMAT_UNCOMPRESSED_R8G8B8A8 &&
      (s->dirty_w < im.width || s->dirty_h < im.height) && zr_send_region(s)) {
    s->dirty_w = 0;
    return true;
  }
  int count = im.width * im.height;
  Color *plain = NULL;
  if (im.format != 7) {
    plain = malloc(count * sizeof(Color));
    if (!plain) {
      return false;
    }
    for (int i = 0; i < count; i++) {
      plain[i] = GetImageColor(im, i % im.width, i / im.width);
    }
  }
  s->sent = zx_truth(zr_window_request("drawTexture", (int)s->id, im.width,
                                       zr_bytes(plain ? plain : im.data, count * 4)));
  s->dirty_w = 0;
  zr_state_sent = false;
  free(plain);
  return s->sent;
}

static inline bool zr_remote_state(zr_surface *tex) {
  int w[ZR_STATE_WORDS] = {0};
  if (tex) {
    w[0] = (int)tex->id;
    w[2] = tex->filter != TEXTURE_FILTER_POINT;
    w[3] = tex->wrap;
    w[4] = tex->target;
    /* Upload converts other formats to RGBA too. Only native RGBA sprites
     * use zr_rectangle's single coverage along a fractional diagonal. */
    w[13] = tex->pixels.format == PIXELFORMAT_UNCOMPRESSED_R8G8B8A8;
  }
  w[1] = zr_blend_mode;
  if (zr_blend_mode >= BLEND_CUSTOM) {
    zr_blend_rule c = zr_blending.rgb, a = zr_blending.alpha;
    w[5] = c.src | c.dst << 16;
    w[6] = c.equation | a.equation << 16;
    w[7] = a.src | a.dst << 16;
  }
  if (zr_clipping) {
    w[8] = 1;
    memcpy(&w[9], &zr_clip, sizeof(zr_clip));
  }
  if (zr_state_sent && !memcmp(w, zr_sent_state, sizeof(w))) {
    return true;
  }
  int *at = zr_reserve(1 + ZR_STATE_WORDS);
  at[0] = 2;
  memcpy(at + 1, w, sizeof(w));
  memcpy(zr_sent_state, w, sizeof(w));
  zr_state_sent = true;
  return true;
}

/* Record one line, triangle or quad for the window. */
static inline bool zr_remote_submit(const zr_vertex *vertices) {
  if (zr_gpu2d_window && !zr_active && !zr_remote) {
    zr_gpu2d_fail("clear the window before drawing");
    return true;
  }
  if (!zr_remote || zr_active) {
    return false;
  }
  zr_surface *tex = zr_mode == RL_LINES ? NULL : zr_find(zr_texture_id);
  if (zr_current_program || zr_depth_test || zr_space || zr_stereo ||
      (tex &&
       (tex->pixels.mipmaps > 1 || tex->anisotropy > 1 || !zr_send_texture(tex)))) {
    zr_screen_local();
    return zr_gpu2d_window;
  }
  zr_gpu_close();
  zr_remote_state(tex);
  int *at = zr_reserve(1 + 5 * zr_mode);
  at[0] = 3 | zr_mode << 8;
  /* The window consumes the first five words of each vertex. Leave the
   * local depth component behind and preserve the original float bits. */
  if (zr_mode == RL_QUADS) {
    memcpy(at + 1, vertices, 5 * sizeof(int));
    memcpy(at + 6, vertices + 1, 5 * sizeof(int));
    memcpy(at + 11, vertices + 2, 5 * sizeof(int));
    memcpy(at + 16, vertices + 3, 5 * sizeof(int));
  } else {
    for (int i = 0; i < zr_mode; i++) {
      memcpy(at + 1 + i * 5, vertices + i, 5 * sizeof(int));
    }
  }
  return true;
}

static inline void SwapScreenBuffer(void) {
  if (zr_remote) {
    zr_gpu_close();
    zr_run(true);
  } else if (zr_gpu2d_window) {
    zr_gpu2d_fail("missing GPU frame");
  } else if (zr_host_draws > 0 && zr_screen.format == 7) {
    zr_window_request("drawCanvas", zr_screen.width, zr_screen.height,
                      zr_bytes(zr_screen.data, zr_screen.width * zr_screen.height * 4));
  } else {
    zr_window_pixels("present", zr_screen);
  }
}
#else
static inline void zr_remote_stop(void) {
}

static inline void zr_remote_close(void) {
}

static inline void zr_screen_local(void) {
}

static inline bool zr_send_texture(zr_surface *s) {
  (void)s;
  return false;
}

static inline bool zr_send_pixels(zr_surface *s, int x, int y, int w, int h,
                                  const void *pixels, int stride) {
  (void)s;
  (void)x;
  (void)y;
  (void)w;
  (void)h;
  (void)pixels;
  (void)stride;
  return false;
}

static inline void zr_gpu_close(void) {
}

static inline void zr_texture_dirty(zr_surface *s, int x, int y, int w, int h) {
  (void)s;
  (void)x;
  (void)y;
  (void)w;
  (void)h;
}

static inline void zr_texture_changes(zr_surface *s) {
  (void)s;
}

static inline void zr_texture_closes(zr_surface *s) {
  (void)s;
}

static inline bool zr_remote_clear(Color c) {
  (void)c;
  return false;
}

static inline bool zr_remote_submit(const zr_vertex *vertices) {
  (void)vertices;
  return false;
}
#endif
