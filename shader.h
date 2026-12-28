/* Custom fragment programs use the same vertex and texture paths as the
 * built-in shader. Handle lookups never dereference a caller's old locs. */
#include "fragment.h"

typedef enum {
  SHADER_UNIFORM_FLOAT,
  SHADER_UNIFORM_VEC2,
  SHADER_UNIFORM_VEC3,
  SHADER_UNIFORM_VEC4,
  SHADER_UNIFORM_INT,
  SHADER_UNIFORM_IVEC2,
  SHADER_UNIFORM_IVEC3,
  SHADER_UNIFORM_IVEC4,
  SHADER_UNIFORM_UINT,
  SHADER_UNIFORM_UIVEC2,
  SHADER_UNIFORM_UIVEC3,
  SHADER_UNIFORM_UIVEC4,
  SHADER_UNIFORM_SAMPLER2D
} ShaderUniformDataType;

typedef enum {
  SHADER_ATTRIB_FLOAT = 0,
  SHADER_ATTRIB_VEC2,
  SHADER_ATTRIB_VEC3,
  SHADER_ATTRIB_VEC4
} ShaderAttributeDataType;

// Generic attributes supply missing components as (0, 0, 0, 1). The
// software vertex stage consumes color and UV when a stream is absent.
static inline void rlSetVertexAttributeDefault(int locIndex, const void *value,
                                               int attribType, int count) {
  if (!value || attribType < SHADER_ATTRIB_FLOAT || attribType > SHADER_ATTRIB_VEC4 ||
      count != attribType + 1) {
    return;
  }
  const float *v = value;
  if (locIndex == ZR_COLOR) {
    zr_attribute_color =
        (Color){zr_channel(v[0]), count > 1 ? zr_channel(v[1]) : 0,
                count > 2 ? zr_channel(v[2]) : 0, count > 3 ? zr_channel(v[3]) : 255};
  } else if (locIndex == ZR_TEXCOORD) {
    zr_attribute_uv = (Vector2){v[0], count > 1 ? v[1] : 0};
  }
}

static zr_program *zr_programs;
static unsigned int zr_next_program = 2;

static inline zr_program *zr_find_program(Shader shader) {
  for (zr_program *g = zr_programs; g; g = g->next) {
    if (g->shader.id == shader.id) {
      return g;
    }
  }
  return NULL;
}

#include "gpu.h"

static inline int zr_custom_location(Shader shader, const char *name, bool attribute) {
  if (zr_gpu_find(shader)) {
    return zr_gpu_location(shader, name, attribute);
  }
  zr_program *g = zr_find_program(shader);
  if (!g || !name) {
    return -1;
  }
  if (attribute) {
    if (!strcmp(name, "vertexPosition")) {
      return ZR_POSITION;
    }
    if (!strcmp(name, "vertexColor") && g->shader.locs[SHADER_LOC_VERTEX_COLOR] >= 0) {
      return ZR_COLOR;
    }
    if (!strcmp(name, "vertexTexCoord") &&
        g->shader.locs[SHADER_LOC_VERTEX_TEXCOORD01] >= 0) {
      return ZR_TEXCOORD;
    }
    return -1;
  }
  if (!strcmp(name, "mvp")) {
    return 0;
  }
  zr_parser p = {g, name};
  char base[64];
  if (!zr_identifier(&p, base)) {
    return -1;
  }
  zr_symbol *sym = zr_lookup(g, base);
  if (!sym || sym >= g->names + g->globals || g->reg[sym->first].op != ZR_UNIFORM) {
    return -1;
  }
  int offset = zr_accept(&p, "[") ? zr_element(&p) : 0;
  if (*p.source || offset < 0 || offset >= sym->count) {
    return -1;
  }
  for (int i = offset; i < sym->count; i++) {
    if (g->reg[sym->first + i].live) {
      return sym->first + offset;
    }
  }
  return -1;
}

static inline Shader LoadShaderFromMemory(const char *vsCode, const char *fsCode) {
  if (!vsCode && !fsCode) {
    return zr_texture_shader();
  }
  if (vsCode) {
    Shader shader = zr_gpu_load(vsCode, fsCode);
    if (shader.id) {
      return shader;
    }
  }
  int *locs = malloc(32 * sizeof(int));
  if (!locs) {
    return (Shader){0};
  }
  for (int i = 0; i < 32; i++) {
    locs[i] = -1;
  }
  zr_program *g = vsCode ? NULL : calloc(1, sizeof(zr_program));
  if (!g || !zr_compile_fragment(g, fsCode)) {
    free(g);
    Shader shader = vsCode ? (Shader){0} : zr_gpu_load(NULL, fsCode);
    if (shader.id) {
      free(locs);
      return shader;
    }
    TraceLog(LOG_WARNING, "Unsupported or invalid fragment shader");
    /* raylib returns an allocated all-minus-one table for a failed program. */
    return (Shader){0, locs};
  }
  g->shader = (Shader){zr_next_program++, locs};
  g->next = zr_programs;
  zr_programs = g;
  locs[SHADER_LOC_MATRIX_MVP] = 0;
  locs[SHADER_LOC_VERTEX_POSITION] = ZR_POSITION;
  for (int i = 1; i < g->used; i++) {
    if (!g->reg[i].live) {
      continue;
    }
    if (g->reg[i].op == ZR_UV) {
      locs[SHADER_LOC_VERTEX_TEXCOORD01] = ZR_TEXCOORD;
    }
    if (g->reg[i].op == ZR_TINT) {
      locs[SHADER_LOC_VERTEX_COLOR] = ZR_COLOR;
    }
  }
  locs[SHADER_LOC_MAP_ALBEDO] = zr_custom_location(g->shader, "texture0", false);
  locs[SHADER_LOC_MAP_METALNESS] = zr_custom_location(g->shader, "texture1", false);
  locs[SHADER_LOC_MAP_NORMAL] = zr_custom_location(g->shader, "texture2", false);
  int diffuse = zr_custom_location(g->shader, "colDiffuse", false);
  locs[SHADER_LOC_COLOR_DIFFUSE] = diffuse;
  if (diffuse > 0 && g->reg[diffuse].width == 4 && g->reg[diffuse].scalar == ZR_FLOAT) {
    zr_store_color(g->reg[diffuse].value, WHITE);
  }
  return g->shader;
}

static inline Shader LoadShader(const char *vsFileName, const char *fsFileName) {
  if (!vsFileName && !fsFileName) {
    return zr_texture_shader();
  }
  char *vertex = vsFileName ? LoadFileText(vsFileName) : NULL;
  char *source = fsFileName ? LoadFileText(fsFileName) : NULL;
  Shader shader = {0};
  if ((!vsFileName || vertex) && (!fsFileName || source)) {
    shader = LoadShaderFromMemory(vertex, source);
  }
  UnloadFileText(vertex);
  UnloadFileText(source);
  return shader;
}

static inline void BeginShaderMode(Shader shader) {
  zr_current_program = zr_find_program(shader);
}

static inline void EndShaderMode(void) {
  if (zr_current_program) {
    memset(zr_current_program->textures, 0, sizeof(zr_current_program->textures));
  }
  zr_current_program = NULL;
}

static inline void UnloadShader(Shader shader) {
  if (!shader.id) {
    free(shader.locs);
    return;
  }
  if (zr_gpu_unload(shader)) {
    return;
  }
  zr_program **link = &zr_programs;
  while (*link) {
    zr_program *g = *link;
    if (g->shader.id == shader.id) {
      if (zr_current_program == g) {
        EndShaderMode();
      }
      *link = g->next;
      free(g->shader.locs);
      free(g);
      return;
    }
    link = &g->next;
  }
}

static inline void zr_close_shaders(void) {
  zr_attribute_color = WHITE;
  zr_attribute_uv = (Vector2){0};
  while (zr_programs) {
    UnloadShader(zr_programs->shader);
  }
}

static inline zr_register *zr_uniform(Shader shader, int loc, int width) {
  zr_program *g = zr_find_program(shader);
  if (!g || loc <= 0 || loc >= g->used) {
    return NULL;
  }
  zr_register *r = &g->reg[loc];
  return r->op == ZR_UNIFORM && r->width == width ? r : NULL;
}

static inline void SetShaderValueV(Shader shader, int locIndex, const void *value,
                                   int uniformType, int count) {
  if (!value || count <= 0 || uniformType < SHADER_UNIFORM_FLOAT ||
      uniformType > SHADER_UNIFORM_SAMPLER2D) {
    return;
  }
  if (zr_gpu_find(shader)) {
    zr_gpu_value(shader, locIndex, value, uniformType, count);
    return;
  }
  if (uniformType == SHADER_UNIFORM_SAMPLER2D) {
    zr_register *samplers = zr_uniform(shader, locIndex, ZR_SAMPLER);
    if (!samplers || count > samplers->count) {
      return;
    }
    const int *units = value;
    for (int i = 0; i < count; i++) {
      if (units[i] < 0 || units[i] > ZR_TEXTURE_UNITS) {
        return;
      }
    }
    for (int i = 0; i < count; i++) {
      samplers[i].unit = units[i];
    }
    return;
  }
  // raylib groups the four widths of each scalar type consecutively.
  int width = uniformType % 4 + 1;
  int scalar = uniformType >= SHADER_UNIFORM_UINT  ? ZR_UNSIGNED
               : uniformType >= SHADER_UNIFORM_INT ? ZR_SIGNED
                                                   : ZR_FLOAT;
  zr_register *r = zr_uniform(shader, locIndex, width);
  if (!r || scalar != r->scalar || count > r->count) {
    return;
  }
  for (int i = 0; i < count; i++) {
    for (int j = 0; j < width; j++) {
      int k = i * width + j;
      if (scalar == ZR_SIGNED) {
        r[i].value[j] = (float)((const int *)value)[k];
      } else if (scalar == ZR_UNSIGNED) {
        r[i].value[j] = (float)((const unsigned int *)value)[k];
      } else {
        r[i].value[j] = ((const float *)value)[k];
      }
    }
  }
}

static inline void SetShaderValue(Shader shader, int locIndex, const void *value,
                                  int uniformType) {
  SetShaderValueV(shader, locIndex, value, uniformType, 1);
}

static inline void SetShaderValueMatrix(Shader shader, int locIndex, Matrix mat) {
  if (zr_gpu_find(shader)) {
    zr_gpu_matrix(shader, locIndex, mat);
    return;
  }
  zr_register *r = zr_uniform(shader, locIndex, ZR_MATRIX);
  if (r) {
    float rows[16] = {mat.m0, mat.m4,  mat.m8,  mat.m12, mat.m1,  mat.m5,
                      mat.m9, mat.m13, mat.m2,  mat.m6,  mat.m10, mat.m14,
                      mat.m3, mat.m7,  mat.m11, mat.m15};
    for (int i = 0; i < 16; i++) {
      r->value[i] = rows[i];
    }
  }
}

static inline void SetShaderValueTexture(Shader shader, int locIndex,
                                         Texture2D texture) {
  zr_register *r = zr_uniform(shader, locIndex, ZR_SAMPLER);
  if (!r || !zr_find(texture.id)) {
    return;
  }
  // Unit zero follows the current draw. rlgl reuses an already active
  // texture, then allocates the next free unit for this batch.
  zr_program *g = zr_find_program(shader);
  for (int i = 0; i < ZR_TEXTURE_UNITS; i++) {
    if (!g->textures[i] || g->textures[i] == texture.id) {
      g->textures[i] = texture.id;
      r->unit = i + 1;
      return;
    }
  }
}
