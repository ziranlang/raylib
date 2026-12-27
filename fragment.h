/* Compile straight-line GLSL fragment expressions once, in evaluation order.
 * A register holds one scalar, vector, sampler or matrix. Locals name existing
 * registers and uniform array elements occupy adjacent registers. Register 0
 * is reserved for the vertex stage's mvp location. */
enum {
  ZR_CONSTANT = 256,
  ZR_UNIFORM,
  ZR_UV,
  ZR_TINT,
  ZR_PACK,
  ZR_SWIZZLE,
  ZR_SAMPLE,
  ZR_MIX,
  ZR_CLAMP,
  ZR_DOT,
  ZR_NEGATE,
  ZR_TRANSFORM,
  ZR_SAMPLER = 5,
  ZR_MATRIX = 16,
  ZR_REGISTERS = 128,
  ZR_TEXTURE_UNITS = 4,
  ZR_NAMES = 48
};

/* Integer inputs are only consumed by explicit floating-point constructors.
 * This keeps integer arithmetic out of the floating-point evaluator. */
enum { ZR_FLOAT, ZR_SIGNED, ZR_UNSIGNED };

typedef struct {
  int op, width, arg[4], lane[4], count, scalar;
  bool live;
  int unit;
  float value[16];
} zr_register;

typedef struct {
  char name[64];
  int first, count;
  bool array;
} zr_symbol;

struct zr_program {
  Shader shader;
  struct zr_program *next;
  unsigned int textures[ZR_TEXTURE_UNITS];
  zr_register reg[ZR_REGISTERS];
  zr_symbol names[ZR_NAMES];
  int used, named, globals, result;
};

typedef struct {
  zr_program *program;
  const char *source;
} zr_parser;

static inline bool zr_digit(char c) {
  return c >= '0' && c <= '9';
}

static inline bool zr_letter(char c) {
  return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_';
}

static inline void zr_space_comments(zr_parser *p) {
  const char *s = p->source;
  for (;;) {
    while (*s == ' ' || *s == '\t' || *s == '\r' || *s == '\n') {
      s++;
    }
    if (s[0] == '/' && s[1] == '/') {
      while (*s && *s != '\n') {
        s++;
      }
    } else if (s[0] == '/' && s[1] == '*') {
      const char *end = strstr(s + 2, "*/");
      if (!end) {
        break;
      }
      s = end + 2;
    } else {
      break;
    }
  }
  p->source = s;
}

static inline bool zr_accept(zr_parser *p, const char *token) {
  zr_space_comments(p);
  int n = strlen(token);
  if (strncmp(p->source, token, n)) {
    return false;
  }
  char next = p->source[n];
  if ((zr_letter(token[n - 1]) || zr_digit(token[n - 1])) &&
      (zr_letter(next) || zr_digit(next))) {
    return false;
  }
  p->source += n;
  return true;
}

static inline bool zr_identifier(zr_parser *p, char *out) {
  zr_space_comments(p);
  if (!zr_letter(*p->source)) {
    return false;
  }
  int n = 0;
  while (zr_letter(*p->source) || zr_digit(*p->source)) {
    if (n == 63) {
      return false;
    }
    out[n++] = *p->source++;
  }
  out[n] = 0;
  return true;
}

static inline int zr_element(zr_parser *p) {
  zr_space_comments(p);
  if (!zr_digit(*p->source)) {
    return -1;
  }
  int index = 0;
  while (zr_digit(*p->source)) {
    index = index * 10 + (*p->source++ - '0');
    if (index >= ZR_REGISTERS) {
      return -1;
    }
  }
  return zr_accept(p, "]") ? index : -1;
}

static inline int zr_vector_width(const char *name) {
  if (!strcmp(name, "float")) {
    return 1;
  }
  if (!strncmp(name, "vec", 3) && name[3] >= '2' && name[3] <= '4' && !name[4]) {
    return name[3] - '0';
  }
  return 0;
}

static inline zr_symbol *zr_lookup(zr_program *g, const char *name) {
  for (int i = 0; i < g->named; i++) {
    if (!strcmp(g->names[i].name, name)) {
      return &g->names[i];
    }
  }
  return NULL;
}

static inline bool zr_declare(zr_program *g, const char *name, int first, int count) {
  if (g->named >= ZR_NAMES || zr_lookup(g, name)) {
    return false;
  }
  zr_symbol *sym = &g->names[g->named++];
  strcpy(sym->name, name);
  sym->first = first;
  sym->count = count;
  return true;
}

static inline int zr_emit(zr_program *g, int op, int width) {
  if (g->used >= ZR_REGISTERS) {
    return 0;
  }
  int id = g->used++;
  g->reg[id].op = op;
  g->reg[id].width = width;
  return id;
}

static inline int zr_expression(zr_parser *p, int precedence, int depth);

static inline int zr_call(zr_parser *p, const char *name, int depth) {
  zr_program *g = p->program;
  int args[4] = {0}, n = 0;
  do {
    if (n == 4) {
      return 0;
    }
    int id = zr_expression(p, 0, depth + 1);
    if (!id) {
      return 0;
    }
    args[n++] = id;
  } while (zr_accept(p, ","));
  if (!zr_accept(p, ")")) {
    return 0;
  }
  int a = g->reg[args[0]].width, b = g->reg[args[1]].width, c = g->reg[args[2]].width;
  int width = zr_vector_width(name), op = 0;
  if (width) {
    int lanes = 0;
    for (int i = 0; i < n; i++) {
      lanes += g->reg[args[i]].width;
    }
    if (lanes != 1 && lanes != width) {
      return 0;
    }
    op = ZR_PACK;
  } else if (!strcmp(name, "texture") && n == 2 && a == ZR_SAMPLER && b == 2) {
    op = ZR_SAMPLE;
    width = 4;
  } else if (!strcmp(name, "dot") && n == 2 && a == b && a <= 4) {
    op = ZR_DOT;
    width = 1;
  } else if (!strcmp(name, "mix") && n == 3 && a == b && a <= 4 && (c == 1 || c == a)) {
    op = ZR_MIX;
    width = a;
  } else if (!strcmp(name, "clamp") && n == 3 && a <= 4 && b == c &&
             (b == 1 || b == a)) {
    op = ZR_CLAMP;
    width = a;
  } else {
    return 0;
  }
  for (int i = 0; i < n; i++) {
    if (op != ZR_PACK && g->reg[args[i]].scalar != ZR_FLOAT) {
      return 0;
    }
  }
  int id = zr_emit(g, op, width);
  if (!id) {
    return 0;
  }
  for (int i = 0; i < n; i++) {
    g->reg[id].arg[i] = args[i];
  }
  return id;
}

static inline int zr_primary(zr_parser *p, int depth) {
  zr_program *g = p->program;
  if (zr_accept(p, "(")) {
    int id = zr_expression(p, 0, depth + 1);
    return zr_accept(p, ")") ? id : 0;
  }
  if (zr_accept(p, "-")) {
    int a = zr_expression(p, 3, depth + 1);
    if (!a || g->reg[a].width > 4 || g->reg[a].scalar != ZR_FLOAT) {
      return 0;
    }
    int id = zr_emit(g, ZR_NEGATE, g->reg[a].width);
    if (id) {
      g->reg[id].arg[0] = a;
    }
    return id;
  }
  if (zr_digit(*p->source) || *p->source == '.') {
    const char *s = p->source;
    while (zr_digit(*s)) {
      s++;
    }
    if (*s == '.') {
      s++;
      if (s == p->source + 1 && !zr_digit(*s)) {
        return 0;
      }
      while (zr_digit(*s)) {
        s++;
      }
    }
    if (*s == 'e' || *s == 'E') {
      s++;
      if (*s == '+' || *s == '-') {
        s++;
      }
      if (!zr_digit(*s)) {
        return 0;
      }
      while (zr_digit(*s)) {
        s++;
      }
    }
    int id = zr_emit(g, ZR_CONSTANT, 1);
    if (id) {
      g->reg[id].value[0] = atof(p->source);
    }
    p->source = s;
    return id;
  }
  char name[64];
  if (!zr_identifier(p, name)) {
    return 0;
  }
  if (zr_accept(p, "(")) {
    return zr_call(p, name, depth);
  }
  zr_symbol *sym = zr_lookup(g, name);
  if (!sym) {
    return 0;
  }
  if (zr_accept(p, "[")) {
    int index = zr_element(p);
    if (sym->array) {
      return index >= 0 && index < sym->count ? sym->first + index : 0;
    }
    int width = g->reg[sym->first].width;
    if (width < 2 || width > 4 || index < 0 || index >= width) {
      return 0;
    }
    int id = zr_emit(g, ZR_SWIZZLE, 1);
    if (id) {
      g->reg[id].scalar = g->reg[sym->first].scalar;
      g->reg[id].arg[0] = sym->first;
      g->reg[id].lane[0] = index;
    }
    return id;
  }
  return sym->array ? 0 : sym->first;
}

static inline int zr_expression(zr_parser *p, int precedence, int depth) {
  if (depth > 24) {
    return 0;
  }
  zr_program *g = p->program;
  int lhs = zr_primary(p, depth);
  while (lhs && zr_accept(p, ".")) {
    char fields[64];
    if (!zr_identifier(p, fields) || strlen(fields) > 4 || g->reg[lhs].width > 4) {
      return 0;
    }
    int id = zr_emit(g, ZR_SWIZZLE, strlen(fields));
    if (!id) {
      return 0;
    }
    zr_register *r = &g->reg[id];
    const char *letters = strchr("rgba", fields[0]) ? "rgba" : "xyzw";
    for (int i = 0; i < r->width; i++) {
      const char *q = strchr(letters, fields[i]);
      if (!q || q - letters >= g->reg[lhs].width) {
        return 0;
      }
      r->lane[i] = q - letters;
    }
    r->scalar = g->reg[lhs].scalar;
    r->arg[0] = lhs;
    lhs = id;
  }
  while (lhs) {
    zr_space_comments(p);
    int op = *p->source;
    int level = (op == '+' || op == '-') ? 1 : (op == '*' || op == '/') ? 2 : 0;
    if (level <= precedence) {
      break;
    }
    p->source++;
    int rhs = zr_expression(p, level, depth + 1);
    if (!rhs || g->reg[lhs].scalar != ZR_FLOAT || g->reg[rhs].scalar != ZR_FLOAT) {
      return 0;
    }
    int a = g->reg[lhs].width, b = g->reg[rhs].width;
    if (op == '*' && a == ZR_MATRIX && b == 4) {
      op = ZR_TRANSFORM;
    } else if (a > 4 || b > 4 || (a != b && a != 1 && b != 1)) {
      return 0;
    }
    int id = zr_emit(g, op, a == 1 || op == ZR_TRANSFORM ? b : a);
    if (!id) {
      return 0;
    }
    g->reg[id].arg[0] = lhs;
    g->reg[id].arg[1] = rhs;
    lhs = id;
  }
  return lhs;
}

static inline bool zr_compile_fragment(zr_program *g, const char *source) {
  zr_parser parser = {g, source};
  zr_parser *p = &parser;
  g->used = 1;
  if (zr_accept(p, "#")) {
    if (!zr_accept(p, "version") || !zr_accept(p, "330")) {
      return false;
    }
    zr_accept(p, "core");
  }
  char output[64] = {0}, type[64], name[64];
  while (!zr_accept(p, "void")) {
    bool uniform = zr_accept(p, "uniform");
    bool input = !uniform && zr_accept(p, "in");
    if (!uniform && !input && !zr_accept(p, "out")) {
      return false;
    }
    if (!zr_identifier(p, type) || !zr_identifier(p, name) || !strcmp(name, output)) {
      return false;
    }
    int width = zr_vector_width(type), op = ZR_UNIFORM, count = 1;
    bool array = false;
    int scalar = ZR_FLOAT;
    if (uniform) {
      if (!strcmp(type, "int") || !strcmp(type, "uint")) {
        scalar = type[0] == 'i' ? ZR_SIGNED : ZR_UNSIGNED;
        width = 1;
      } else if ((type[0] == 'i' || type[0] == 'u') && type[1] == 'v') {
        scalar = type[0] == 'i' ? ZR_SIGNED : ZR_UNSIGNED;
        width = zr_vector_width(type + 1);
      }
      if (!strcmp(type, "sampler2D")) {
        width = ZR_SAMPLER;
      }
      if (!strcmp(type, "mat4")) {
        width = ZR_MATRIX;
      }
      if (!width || !strcmp(name, "mvp")) {
        return false;
      }
      if (zr_accept(p, "[")) {
        array = true;
        count = zr_element(p);
      }
    } else if (input) {
      if (width == 2 && !strcmp(name, "fragTexCoord")) {
        op = ZR_UV;
      } else if (width == 4 && !strcmp(name, "fragColor")) {
        op = ZR_TINT;
      } else {
        return false;
      }
    } else {
      if (width != 4 || *output || zr_lookup(g, name) || !zr_accept(p, ";")) {
        return false;
      }
      strcpy(output, name);
      continue;
    }
    if (count < 1 || !zr_accept(p, ";") || !zr_declare(g, name, g->used, count)) {
      return false;
    }
    g->names[g->named - 1].array = array;
    for (int i = 0; i < count; i++) {
      int id = zr_emit(g, op, width);
      if (!id) {
        return false;
      }
      g->reg[id].scalar = scalar;
      g->reg[id].count = count - i;
    }
  }
  g->globals = g->named;
  if (!*output || !zr_accept(p, "main") || !zr_accept(p, "(")) {
    return false;
  }
  zr_accept(p, "void");
  if (!zr_accept(p, ")") || !zr_accept(p, "{")) {
    return false;
  }
  while (!zr_accept(p, output)) {
    if (!zr_identifier(p, type) || !zr_identifier(p, name) || !strcmp(name, output) ||
        !zr_accept(p, "=")) {
      return false;
    }
    int id = zr_expression(p, 0, 0);
    if (!id || g->reg[id].scalar != ZR_FLOAT ||
        zr_vector_width(type) != g->reg[id].width || !zr_accept(p, ";") ||
        !zr_declare(g, name, id, 1)) {
      return false;
    }
  }
  if (!zr_accept(p, "=")) {
    return false;
  }
  g->result = zr_expression(p, 0, 0);
  if (!g->result || g->reg[g->result].scalar != ZR_FLOAT ||
      g->reg[g->result].width != 4 || !zr_accept(p, ";") || !zr_accept(p, "}")) {
    return false;
  }
  zr_space_comments(p);
  if (*p->source) {
    return false;
  }
  /* Only evaluate and expose inputs which contribute to the output. */
  g->reg[g->result].live = true;
  for (int i = g->used - 1; i > 0; i--) {
    zr_register *r = &g->reg[i];
    if (!r->live) {
      continue;
    }
    for (int j = 0; j < 4 && r->arg[j]; j++) {
      g->reg[r->arg[j]].live = true;
    }
  }
  return true;
}

static inline float zr_component(zr_register *r, int i) {
  return r->value[r->width == 1 ? 0 : i];
}

static inline void zr_store_color(float *v, Color color) {
  Vector4 c = ColorNormalize(color);
  v[0] = c.x;
  v[1] = c.y;
  v[2] = c.z;
  v[3] = c.w;
}

static inline unsigned char zr_channel(float v) {
  /* Normalized color attachments round ties to an even byte. */
  if (!(v > 0)) {
    return 0;
  }
  if (v >= 1) {
    return 255;
  }
  float scaled = v * 255;
  int whole = (int)scaled;
  float fraction = scaled - whole;
  return whole + (fraction > 0.5f || (fraction == 0.5f && (whole & 1)));
}

/* Reduce shader-generated coordinates before converting texels to integers.
 * Repeating modes have normalized periods of one and two respectively. */
static inline float zr_texture_coord(float t, int wrap) {
  if (wrap == TEXTURE_WRAP_REPEAT || wrap == TEXTURE_WRAP_MIRROR_REPEAT) {
    float period = wrap == TEXTURE_WRAP_REPEAT ? 1 : 2;
    return t >= -period && t <= period ? t : (float)fmod(t, period);
  }
  return zr_clamp(t, -1, 1);
}

static inline Color zr_shade(zr_program *g, zr_surface *tex, float u, float v,
                             const zr_footprint *fp, Color tint) {
  for (int i = 1; i < g->used; i++) {
    zr_register *r = &g->reg[i];
    if (!r->live || r->op == ZR_UNIFORM || r->op == ZR_CONSTANT) {
      continue;
    }
    zr_register *a = &g->reg[r->arg[0]], *b = &g->reg[r->arg[1]],
                *c = &g->reg[r->arg[2]];
    float *out = r->value;
    if (r->op == ZR_UV) {
      out[0] = u;
      out[1] = v;
    } else if (r->op == ZR_TINT) {
      zr_store_color(out, tint);
    } else if (r->op == ZR_SAMPLE) {
      zr_surface *surface = a->unit ? zr_find(g->textures[a->unit - 1]) : tex;
      Color sample = WHITE;
      if (surface) {
        float s = b->value[0], t = b->value[1];
        if (!isfinite(s) || !isfinite(t)) {
          return BLANK;
        }
        sample = zr_sample_texture(surface, zr_texture_coord(s, surface->wrap),
                                   zr_texture_coord(t, surface->wrap),
                                   surface == tex ? fp : NULL);
      } else if (a->unit) {
        return BLANK;
      }
      zr_store_color(out, sample);
    } else if (r->op == ZR_PACK) {
      int k = 0;
      for (int j = 0; j < 4 && r->arg[j]; j++) {
        zr_register *part = &g->reg[r->arg[j]];
        for (int l = 0; l < part->width; l++) {
          out[k++] = part->value[l];
        }
      }
      while (k < r->width) {
        out[k++] = out[0];
      }
    } else if (r->op == ZR_DOT) {
      out[0] = 0;
      for (int j = 0; j < a->width; j++) {
        out[0] += a->value[j] * b->value[j];
      }
    } else {
      for (int j = 0; j < r->width; j++) {
        float x = zr_component(a, j), y = zr_component(b, j), z = zr_component(c, j);
        switch (r->op) {
        case ZR_TRANSFORM:
          out[j] = 0;
          for (int k = 0; k < 4; k++) {
            out[j] += a->value[4 * j + k] * b->value[k];
          }
          break;
        case ZR_SWIZZLE:
          out[j] = a->value[r->lane[j]];
          break;
        case ZR_NEGATE:
          out[j] = -x;
          break;
        case ZR_MIX:
          out[j] = x * (1 - z) + y * z;
          break;
        case ZR_CLAMP:
          out[j] = zr_clamp(x, y, z);
          break;
        case '+':
          out[j] = x + y;
          break;
        case '-':
          out[j] = x - y;
          break;
        case '*':
          out[j] = x * y;
          break;
        case '/':
          out[j] = x / y;
          break;
        }
      }
    }
  }
  float *v4 = g->reg[g->result].value;
  return (Color){zr_channel(v4[0]), zr_channel(v4[1]), zr_channel(v4[2]),
                 zr_channel(v4[3])};
}
