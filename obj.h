/* Wavefront text import. Split faces at object, group and material changes.
 * Expand each polygon into a triangle fan with independent UV and normal indices. */
static inline char *zr_obj_word(char **cursor) {
  char *p = *cursor;
  while (*p == ' ' || *p == '\t' || *p == '\r') {
    p++;
  }
  if (!*p || *p == '#') {
    return NULL;
  }
  char *word = p;
  while (*p && *p != ' ' && *p != '\t' && *p != '\r' && *p != '#') {
    p++;
  }
  if (*p == '#') {
    *p = 0;
  } else if (*p) {
    *p++ = 0;
  }
  *cursor = p;
  return word;
}

static inline char *zr_obj_path(const char *path, const char *leaf) {
  if (!path || !leaf) {
    return NULL;
  }
  const char *base = GetFileName(path);
  size_t n = IsPathAbsolute(leaf) ? 0 : (size_t)(base - path);
  char *p = malloc(n + strlen(leaf) + 1);
  if (p) {
    memcpy(p, path, n);
    strcpy(p + n, leaf);
  }
  return p;
}

static inline Material *zr_mtl(const char *path, int *count, char ***names) {
  *count = 0;
  char *text = LoadFileText(path);
  if (!text) {
    return NULL;
  }
  int lines = 0;
  char **list = LoadTextLines(text, &lines);
  UnloadFileText(text);
  Material *items = calloc(lines, sizeof(Material));
  if (names) {
    *names = calloc(lines, sizeof(char *));
  }
  bool ok = items && (!names || *names);
  for (int i = 0; i < lines && ok; i++) {
    char *cursor = list[i], *key = zr_obj_word(&cursor);
    if (!key) {
      continue;
    }
    if (!strcmp(key, "newmtl")) {
      char *name = zr_obj_word(&cursor);
      if (!name) {
        ok = false;
        break;
      }
      int j = (*count)++;
      items[j] = LoadMaterialDefault();
      if (!items[j].maps) {
        ok = false;
        break;
      }
      items[j].maps[MATERIAL_MAP_NORMAL].color = WHITE;
      items[j].maps[MATERIAL_MAP_DIFFUSE].color = BLACK;
      items[j].maps[MATERIAL_MAP_SPECULAR].color = BLACK;
      items[j].maps[MATERIAL_MAP_EMISSION].color = BLACK;
      if (names) {
        (*names)[j] = malloc(strlen(name) + 1);
        if (!(*names)[j]) {
          ok = false;
          break;
        }
        strcpy((*names)[j], name);
      }
    } else if (*count) {
      MaterialMap *maps = items[*count - 1].maps;
      if (!strcmp(key, "Kd") || !strcmp(key, "Ks") || !strcmp(key, "Ke")) {
        int slot = key[1] == 'd'   ? MATERIAL_MAP_DIFFUSE
                   : key[1] == 's' ? MATERIAL_MAP_SPECULAR
                                   : MATERIAL_MAP_EMISSION;
        Color c = BLACK;
        for (int k = 0; k < 3; k++) {
          ((unsigned char *)&c)[k] =
              zr_clamp(TextToFloat(zr_obj_word(&cursor)), 0, 1) * 255;
        }
        maps[slot].color = c;
      } else if (!strcmp(key, "Ns")) {
        maps[MATERIAL_MAP_NORMAL].value = TextToFloat(zr_obj_word(&cursor));
      } else {
        int slot = -1;
        if (!strcmp(key, "map_Kd")) {
          slot = MATERIAL_MAP_DIFFUSE;
        }
        if (!strcmp(key, "map_Ks")) {
          slot = MATERIAL_MAP_SPECULAR;
        }
        if (!strcmp(key, "bump") || !strcmp(key, "map_Bump")) {
          slot = MATERIAL_MAP_NORMAL;
        }
        if (!strcmp(key, "disp")) {
          slot = MATERIAL_MAP_HEIGHT;
        }
        if (slot < 0) {
          continue;
        }
        char *file = zr_obj_path(path, zr_obj_word(&cursor));
        if (!file) {
          ok = false;
          break;
        }
        if (maps[slot].texture.id > 1) {
          UnloadTexture(maps[slot].texture);
        }
        maps[slot].texture = LoadTexture(file);
        if (slot == MATERIAL_MAP_DIFFUSE) {
          maps[slot].color = WHITE;
        }
        free(file);
      }
    }
  }
  UnloadTextLines(list, lines);
  if (!ok || !*count) {
    for (int i = 0; i < *count; i++) {
      UnloadMaterial(items[i]);
      if (names) {
        free((*names)[i]);
      }
    }
    if (names) {
      free(*names);
      *names = NULL;
    }
    free(items);
    *count = 0;
    return NULL;
  }
  return items;
}

static inline Material *LoadMaterials(const char *path, int *count) {
  if (!count) {
    return NULL;
  }
  *count = 0;
  return path && IsFileExtension(path, ".mtl") ? zr_mtl(path, count, NULL) : NULL;
}

typedef struct zr_obj_index {
  int position, uv, normal;
} zr_obj_index;

static inline int zr_obj_ref(char *s, int count) {
  char *end;
  long value = strtol(s, &end, 10);
  if (end == s || *end || !value || value > count || value < -count) {
    return -1;
  }
  return value > 0 ? value - 1 : count + value;
}

static inline bool zr_obj_corner(char *s, int np, int nt, int nn, zr_obj_index *out) {
  char *uv = strchr(s, '/'), *normal = NULL;
  if (uv) {
    *uv++ = 0;
    normal = strchr(uv, '/');
    if (normal) {
      *normal++ = 0;
    }
  }
  out->position = zr_obj_ref(s, np);
  out->uv = -1;
  out->normal = -1;
  if (uv && *uv && (out->uv = zr_obj_ref(uv, nt)) < 0) {
    return false;
  }
  if (normal && *normal && (out->normal = zr_obj_ref(normal, nn)) < 0) {
    return false;
  }
  return out->position >= 0;
}

static inline Model LoadModel(const char *path) {
  if (path && IsFileExtension(path, ".iqm")) {
    return zr_load_iqm(path);
  }
  Model model = {0};
  if (!path || !IsFileExtension(path, ".obj")) {
    return model;
  }
  char *text = LoadFileText(path);
  if (!text) {
    return model;
  }
  int count = 0;
  char **lines = LoadTextLines(text, &count);
  UnloadFileText(text);
  int np = 0, nt = 0, nn = 0, groups = 0, triangles = 0;
  char **names = NULL;
  bool split = true;
  for (int i = 0; i < count; i++) {
    char *s = lines[i] + strspn(lines[i], " \t");
    if (*s == 'v' && (s[1] == ' ' || s[1] == '\t')) {
      np++;
    } else if (!strncmp(s, "vt", 2)) {
      nt++;
    } else if (!strncmp(s, "vn", 2)) {
      nn++;
    } else if (!strncmp(s, "mtllib ", 7) && !model.materials) {
      s += 7;
      char *file = zr_obj_path(path, zr_obj_word(&s));
      if (file) {
        model.materials = zr_mtl(file, &model.materialCount, &names);
        free(file);
      }
    } else if (*s == 'o' || *s == 'g' || !strncmp(s, "usemtl", 6)) {
      split = true;
    } else if (*s == 'f' && (s[1] == ' ' || s[1] == '\t')) {
      if (split) {
        groups++;
        split = false;
      }
      int n = 0;
      s++;
      while (*s) {
        s += strspn(s, " \t\r");
        if (!*s || *s == '#') {
          break;
        }
        n++;
        s += strcspn(s, " \t\r#");
      }
      if (n >= 3) {
        triangles += n - 2;
      }
    }
  }
  if (!model.materials) {
    model.materials = calloc(1, sizeof(Material));
    if (model.materials) {
      model.materials[0] = LoadMaterialDefault();
      model.materialCount = 1;
    }
  }
  model.transform = zr_MatrixIdentity();
  model.meshes = calloc(groups, sizeof(Mesh));
  model.meshMaterial = calloc(groups, sizeof(int));
  Vector3 *positions = calloc(np, sizeof(Vector3)),
          *normals = calloc(nn, sizeof(Vector3));
  Vector2 *uvs = calloc(nt, sizeof(Vector2));
  zr_obj_index *indices = triangles > 0 && triangles <= 2147483647 / 36
                              ? calloc(3 * triangles, sizeof(zr_obj_index))
                              : NULL;
  bool ok = indices && model.meshes && model.meshMaterial && model.materials &&
            model.materials[0].maps && positions && np && groups && (!nn || normals) &&
            (!nt || uvs);
  int positionsCount = np, uvCount = nt, normalsCount = nn;
  int vertices = 0, material = 0;
  np = nt = nn = 0;
  split = true;
  for (int i = 0; i < count && ok; i++) {
    char *s = lines[i], *key = zr_obj_word(&s);
    if (!key) {
      continue;
    }
    if (!strcmp(key, "v") || !strcmp(key, "vn") || !strcmp(key, "vt")) {
      char *xs = zr_obj_word(&s), *ys = zr_obj_word(&s);
      if (!xs || !ys ||
          (key[1] == 't'   ? nt >= uvCount
           : key[1] == 'n' ? nn >= normalsCount
                           : np >= positionsCount)) {
        ok = false;
        break;
      }
      float x = TextToFloat(xs), y = TextToFloat(ys);
      if (key[1] == 't') {
        uvs[nt++] = (Vector2){x, 1 - y};
      } else {
        char *zs = zr_obj_word(&s);
        if (!zs) {
          ok = false;
          break;
        }
        float z = TextToFloat(zs);
        if (key[1] == 'n') {
          normals[nn++] = (Vector3){x, y, z};
        } else {
          positions[np++] = (Vector3){x, y, z};
        }
      }
    } else if (!strcmp(key, "o") || !strcmp(key, "g")) {
      split = true;
    } else if (!strcmp(key, "usemtl")) {
      char *name = zr_obj_word(&s);
      for (int j = 0; names && name && j < model.materialCount; j++) {
        if (!strcmp(name, names[j])) {
          if (material != j) {
            split = true;
          }
          material = j;
          break;
        }
      }
    } else if (!strcmp(key, "f")) {
      if (split) {
        if (model.meshCount >= groups) {
          ok = false;
          break;
        }
        model.meshMaterial[model.meshCount++] = material;
        split = false;
      }
      zr_obj_index first = {0}, last = {0}, corner = {0};
      int n = 0;
      char *word;
      while ((word = zr_obj_word(&s))) {
        if (!zr_obj_corner(word, np, nt, nn, &corner)) {
          ok = false;
          break;
        }
        if (n == 0) {
          first = corner;
        }
        if (n >= 2) {
          if (vertices > 3 * triangles - 3) {
            ok = false;
            break;
          }
          indices[vertices++] = first;
          indices[vertices++] = last;
          indices[vertices++] = corner;
          model.meshes[model.meshCount - 1].triangleCount++;
        }
        last = corner;
        n++;
      }
      if (n < 3) {
        ok = false;
      }
    }
  }
  int at = 0;
  for (int i = 0; i < model.meshCount && ok; i++) {
    int n = model.meshes[i].triangleCount;
    Mesh mesh = zr_mesh(n * 3, n, false);
    if (!mesh.vertices) {
      ok = false;
      break;
    }
    if (!nt) {
      free(mesh.texcoords);
      mesh.texcoords = NULL;
    }
    for (int j = 0; j < mesh.vertexCount; j++) {
      zr_obj_index id = indices[at++];
      Vector3 normal = id.normal < 0 ? (Vector3){0, 1, 0} : normals[id.normal];
      memcpy(mesh.vertices + 3 * j, positions + id.position, sizeof(Vector3));
      memcpy(mesh.normals + 3 * j, &normal, sizeof(Vector3));
      if (id.uv >= 0) {
        memcpy(mesh.texcoords + 2 * j, uvs + id.uv, sizeof(Vector2));
      }
    }
    UploadMesh(&mesh, false);
    model.meshes[i] = mesh;
    if (!mesh.vaoId) {
      ok = false;
    }
  }
  if (names) {
    for (int i = 0; i < model.materialCount; i++) {
      free(names[i]);
    }
    free(names);
  }
  free(positions);
  free(normals);
  free(uvs);
  free(indices);
  UnloadTextLines(lines, count);
  if (!ok || !model.meshCount) {
    for (int i = 0; i < model.materialCount; i++) {
      UnloadMaterial(model.materials[i]);
      model.materials[i].maps = NULL;
    }
    UnloadModel(model);
    return (Model){0};
  }
  return model;
}
