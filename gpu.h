/* GLSL programs that the software rasterizer cannot run, such as every custom
 * vertex shader, are drawn on the GPU by the window host. They apply to meshes
 * between BeginMode3D and EndMode3D. Without a host GPU loading them fails. */
#if defined(ZIRAN_STDIO_H) && !defined(ZIRAN_RAYLIB_OFFSCREEN)
typedef struct zr_gpu_program {
  Shader shader;
  char names[64][32];
  int used;
  struct zr_gpu_program *next;
} zr_gpu_program;

static zr_gpu_program *zr_gpu_programs;

static inline zr_gpu_program *zr_gpu_find(Shader shader) {
  for (zr_gpu_program *g = zr_gpu_programs; g; g = g->next) {
    if (g->shader.id == shader.id) {
      return g;
    }
  }
  return NULL;
}

static inline int zr_gpu_location(Shader shader, const char *name, bool attribute) {
  static const char *attributes[] = {"vertexPosition", "vertexTexCoord", "vertexNormal",
                                     "vertexColor"};
  zr_gpu_program *g = zr_gpu_find(shader);
  if (!g || !name) {
    return -1;
  }
  if (attribute) {
    for (int i = 0; i < 4; i++) {
      if (!strcmp(name, attributes[i])) {
        return i;
      }
    }
    return -1;
  }
  int size = (int)strlen(name) + 1;
  if (size > 32) {
    return -1;
  }
  for (int i = 0; i < g->used; i++) {
    if (!strcmp(name, g->names[i])) {
      return i;
    }
  }
  char padded[32] = {0};
  memcpy(padded, name, size);
  if (g->used == 64 || !zx_truth(zr_window_request("gpuName", (int)shader.id, 0,
                                                   zr_bytes(padded, sizeof(padded))))) {
    return -1;
  }
  strcpy(g->names[g->used], name);
  return g->used++;
}

static inline Shader zr_gpu_load(const char *vsCode, const char *fsCode) {
  static const char *vertex = "in vec3 vertexPosition;\nin vec2 vertexTexCoord;\n"
                              "in vec4 vertexColor;\nout vec2 fragTexCoord;\n"
                              "out vec4 fragColor;\nuniform mat4 mvp;\nvoid main() {\n"
                              "  fragTexCoord = vertexTexCoord;\n"
                              "  fragColor = vertexColor;\n"
                              "  gl_Position = mvp * vec4(vertexPosition, 1.0);\n}\n";
  static const char *fragment =
      "in vec2 fragTexCoord;\nin vec4 fragColor;\nout vec4 finalColor;\n"
      "uniform sampler2D texture0;\nuniform vec4 colDiffuse;\nvoid main() {\n"
      "  finalColor = texture(texture0, fragTexCoord) * colDiffuse * fragColor;\n}\n";
  if (!zr_host_window) {
    return (Shader){0};
  }
  vsCode = vsCode ? vsCode : vertex;
  fsCode = fsCode ? fsCode : fragment;
  size_t first = strlen(vsCode) + 1, second = strlen(fsCode);
  int *locs = malloc(32 * sizeof(int));
  zr_gpu_program *g = calloc(1, sizeof(zr_gpu_program));
  char *source = malloc(first + second + 1);
  if (!locs || !g || !source) {
    free(locs);
    free(g);
    free(source);
    return (Shader){0};
  }
  memcpy(source, vsCode, first);
  memcpy(source + first, fsCode, second);
  source[first + second] = '\n';
  int id = (int)zr_next_program;
  zx_value reply = zr_window_request("gpuProgram", id, 0,
                                     zr_bytes(source, (int)(first + second + 1)));
  free(source);
  if (zxv_is_string(reply) || !zx_truth(reply)) {
    if (zxv_is_string(reply)) {
      char *log = zxv_utf8(reply);
      TraceLog(LOG_WARNING, "SHADER: %s", log ? log : "invalid program");
      free(log);
    }
    free(locs);
    free(g);
    return (Shader){0};
  }
  zr_next_program++;
  for (int i = 0; i < 32; i++) {
    locs[i] = -1;
  }
  g->shader = (Shader){(unsigned)id, locs};
  g->next = zr_gpu_programs;
  zr_gpu_programs = g;
  locs[SHADER_LOC_VERTEX_POSITION] = 0;
  locs[SHADER_LOC_VERTEX_TEXCOORD01] = 1;
  locs[SHADER_LOC_VERTEX_NORMAL] = 2;
  locs[SHADER_LOC_VERTEX_COLOR] = 3;
  locs[SHADER_LOC_MATRIX_MVP] = zr_gpu_location(g->shader, "mvp", false);
  locs[SHADER_LOC_MATRIX_MODEL] = zr_gpu_location(g->shader, "matModel", false);
  locs[SHADER_LOC_COLOR_DIFFUSE] = zr_gpu_location(g->shader, "colDiffuse", false);
  locs[SHADER_LOC_MAP_ALBEDO] = zr_gpu_location(g->shader, "texture0", false);
  return g->shader;
}

static inline bool zr_gpu_unload(Shader shader) {
  zr_gpu_program **link = &zr_gpu_programs;
  while (*link) {
    zr_gpu_program *g = *link;
    if (g->shader.id == shader.id) {
      if (zr_remote) {
        zr_run(false);
      }
      zr_window_request("gpuProgram", (int)shader.id, 0, zx_null());
      *link = g->next;
      free(g->shader.locs);
      free(g);
      return true;
    }
    link = &g->next;
  }
  return false;
}

static inline void zr_gpu_close_programs(void) {
  while (zr_gpu_programs) {
    zr_gpu_unload(zr_gpu_programs->shader);
  }
}

/* Values stay in the program until they change, as in OpenGL. */
static inline void zr_gpu_value(Shader shader, int loc, const void *value, int type,
                                int count) {
  zr_gpu_program *g = zr_gpu_find(shader);
  int width = type == 16 ? 16 : type % 4 + 1;
  if (!g || loc < 0 || loc >= g->used || count < 1 || count > 1024 ||
      (type > SHADER_UNIFORM_IVEC4 && type != 16) || !zr_words_ready()) {
    return;
  }
  int name = (int)strlen(g->names[loc]) / 4 + 1, words = 4 + name + width * count;
  int *at = zr_reserve(1 + words);
  at[0] = 7 | words << 8;
  at[1] = (int)shader.id;
  at[2] = type;
  at[3] = count;
  at[4] = name;
  memset(at + 5, 0, name * sizeof(int));
  strcpy((char *)(at + 5), g->names[loc]);
  memcpy(at + 5 + name, value, width * count * sizeof(int));
  if (!zr_remote) {
    /* No frame is being recorded, so the program takes the value now. */
    zr_run(false);
  }
}

static inline void zr_gpu_matrix(Shader shader, int loc, Matrix m) {
  float v[16] = {m.m0, m.m1, m.m2,  m.m3,  m.m4,  m.m5,  m.m6,  m.m7,
                 m.m8, m.m9, m.m10, m.m11, m.m12, m.m13, m.m14, m.m15};
  zr_gpu_value(shader, loc, v, 16, 1);
}

/* The host copies a mesh at its first draw. */
static inline void zr_gpu_mesh_changes(zr_mesh_storage *p) {
  if (p->sent) {
    if (zr_remote) {
      zr_run(false);
    }
    p->sent = false;
  }
}

static inline void zr_gpu_mesh_closes(zr_mesh_storage *p) {
  bool sent = p->sent;
  zr_gpu_mesh_changes(p);
  if (sent && zr_host_window) {
    zr_window_request("gpuMesh", (int)p->id, 0, zx_null());
  }
}

static inline bool zr_gpu_send_mesh(zr_mesh_storage *p) {
  if (p->sent) {
    return true;
  }
  int parts[] = {0, 1, 2, 3, 6}, size = 12, mask = 0;
  for (int i = 0; i < 5; i++) {
    size += p->sizes[parts[i]];
    mask |= i < 4 && p->sizes[i] ? 1 << i : 0;
  }
  char *bytes = malloc(size);
  if (!bytes) {
    return false;
  }
  int head[] = {p->mesh.vertexCount, p->sizes[6] / 2, mask}, at = 12;
  memcpy(bytes, head, 12);
  for (int i = 0; i < 5; i++) {
    int length = p->sizes[parts[i]];
    if (length) {
      memcpy(bytes + at, zr_mesh_attr(p->mesh, parts[i]), length);
      at += length;
    }
  }
  p->sent =
      zx_truth(zr_window_request("gpuMesh", (int)p->id, 0, zr_bytes(bytes, size)));
  free(bytes);
  return p->sent;
}

static inline bool zr_gpu_mesh(zr_mesh_storage *p, Material material, Matrix transform,
                               Color tint) {
  zr_gpu_program *g = zr_gpu_find(material.shader);
  if (!g || !zr_remote || !zr_space || zr_active || !zr_gpu_send_mesh(p)) {
    return false;
  }
  zr_surface *tex = NULL;
  int *locs = g->shader.locs;
  if (locs[SHADER_LOC_MAP_ALBEDO] >= 0) {
    tex = zr_find(material.maps[MATERIAL_MAP_ALBEDO].texture.id);
    if (tex && !zr_send_texture(tex)) {
      return false;
    }
  }
  if (!zr_gpu_open) {
    zr_reserve(1)[0] = 4;
    zr_gpu_open = true;
  }
  if (locs[SHADER_LOC_MATRIX_MVP] >= 0) {
    double aspect = (double)zr_screen.width / zr_screen.height;
    double top = zr_view3.fovy / 2.0;
    Matrix projection = zr_view3.projection == CAMERA_ORTHOGRAPHIC
                            ? zr_MatrixOrtho(-top * aspect, top * aspect, -top, top,
                                             ZR_CULL_NEAR, ZR_CULL_FAR)
                            : zr_MatrixPerspective(zr_view3.fovy * DEG2RAD, aspect,
                                                   ZR_CULL_NEAR, ZR_CULL_FAR);
    zr_gpu_matrix(
        g->shader, locs[SHADER_LOC_MATRIX_MVP],
        zr_MatrixMultiply(zr_MatrixMultiply(transform, GetCameraMatrix(zr_view3)),
                          projection));
  }
  if (locs[SHADER_LOC_MATRIX_MODEL] >= 0) {
    zr_gpu_matrix(g->shader, locs[SHADER_LOC_MATRIX_MODEL], transform);
  }
  if (locs[SHADER_LOC_COLOR_DIFFUSE] >= 0) {
    float color[] = {tint.r / 255.0f, tint.g / 255.0f, tint.b / 255.0f,
                     tint.a / 255.0f};
    zr_gpu_value(g->shader, locs[SHADER_LOC_COLOR_DIFFUSE], color, SHADER_UNIFORM_VEC4,
                 1);
  }
  int *at = zr_reserve(8);
  at[0] = 6 | 7 << 8;
  at[1] = (int)g->shader.id;
  at[2] = (int)p->id;
  at[3] = tex ? (int)tex->id : 0;
  at[4] = tex && tex->filter != TEXTURE_FILTER_POINT;
  at[5] = tex ? tex->wrap : 0;
  at[6] = !zr_no_cull;
  at[7] = !zr_no_depth_write;
  return true;
}
#else
static inline bool zr_gpu_find(Shader shader) {
  (void)shader;
  return false;
}

static inline int zr_gpu_location(Shader shader, const char *name, bool attribute) {
  (void)shader;
  (void)name;
  (void)attribute;
  return -1;
}

static inline Shader zr_gpu_load(const char *vsCode, const char *fsCode) {
  (void)vsCode;
  (void)fsCode;
  return (Shader){0};
}

static inline bool zr_gpu_unload(Shader shader) {
  (void)shader;
  return false;
}

static inline void zr_gpu_close_programs(void) {
}

static inline void zr_gpu_value(Shader shader, int loc, const void *value, int type,
                                int count) {
  (void)shader;
  (void)loc;
  (void)value;
  (void)type;
  (void)count;
}

static inline void zr_gpu_matrix(Shader shader, int loc, Matrix m) {
  (void)shader;
  (void)loc;
  (void)m;
}

static inline void zr_gpu_mesh_changes(zr_mesh_storage *p) {
  (void)p;
}

static inline void zr_gpu_mesh_closes(zr_mesh_storage *p) {
  (void)p;
}

static inline bool zr_gpu_mesh(zr_mesh_storage *p, Material material, Matrix transform,
                               Color tint) {
  (void)p;
  (void)material;
  (void)transform;
  (void)tint;
  return false;
}
#endif
