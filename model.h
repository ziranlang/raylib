/* Model layout and transform order adapted from raylib 6.2. The software
 * renderer owns its own draw buffers. See RAYLIB-LICENSE. */
typedef struct Shader {
  unsigned int id;
  int *locs;
} Shader;

typedef enum {
  SHADER_LOC_VERTEX_POSITION = 0,
  SHADER_LOC_VERTEX_TEXCOORD01,
  SHADER_LOC_VERTEX_TEXCOORD02,
  SHADER_LOC_VERTEX_NORMAL,
  SHADER_LOC_VERTEX_TANGENT,
  SHADER_LOC_VERTEX_COLOR,
  SHADER_LOC_MATRIX_MVP,
  SHADER_LOC_MATRIX_VIEW,
  SHADER_LOC_MATRIX_PROJECTION,
  SHADER_LOC_MATRIX_MODEL,
  SHADER_LOC_MATRIX_NORMAL,
  SHADER_LOC_VECTOR_VIEW,
  SHADER_LOC_COLOR_DIFFUSE,
  SHADER_LOC_COLOR_SPECULAR,
  SHADER_LOC_COLOR_AMBIENT,
  SHADER_LOC_MAP_ALBEDO,
  SHADER_LOC_MAP_METALNESS,
  SHADER_LOC_MAP_NORMAL,
  SHADER_LOC_MAP_ROUGHNESS,
  SHADER_LOC_MAP_OCCLUSION,
  SHADER_LOC_MAP_EMISSION,
  SHADER_LOC_MAP_HEIGHT,
  SHADER_LOC_MAP_CUBEMAP,
  SHADER_LOC_MAP_IRRADIANCE,
  SHADER_LOC_MAP_PREFILTER,
  SHADER_LOC_MAP_BRDF,
  SHADER_LOC_VERTEX_BONEIDS,
  SHADER_LOC_VERTEX_BONEWEIGHTS,
  SHADER_LOC_MATRIX_BONETRANSFORMS,
  SHADER_LOC_VERTEX_INSTANCETRANSFORM
} ShaderLocationIndex;

#define SHADER_LOC_MAP_DIFFUSE SHADER_LOC_MAP_ALBEDO
#define SHADER_LOC_MAP_SPECULAR SHADER_LOC_MAP_METALNESS

typedef struct MaterialMap {
  Texture2D texture;
  Color color;
  float value;
} MaterialMap;

typedef struct Material {
  Shader shader;
  MaterialMap *maps;
  float params[4];
} Material;

typedef struct Transform {
  Vector3 translation;
  Quaternion rotation;
  Vector3 scale;
} Transform;

typedef Transform *ModelAnimPose;

typedef struct BoneInfo {
  char name[32];
  int parent;
} BoneInfo;

typedef struct ModelSkeleton {
  unsigned int boneCount;
  BoneInfo *bones;
  ModelAnimPose bindPose;
} ModelSkeleton;

typedef struct Model {
  Matrix transform;
  int meshCount;
  int materialCount;
  Mesh *meshes;
  Material *materials;
  int *meshMaterial;
  ModelSkeleton skeleton;
  ModelAnimPose currentPose;
  Matrix *boneMatrices;
} Model;

typedef struct ModelAnimation {
  char name[32];
  unsigned int boneCount;
  int keyframeCount;
  ModelAnimPose *keyframePoses;
} ModelAnimation;

typedef enum {
  MATERIAL_MAP_ALBEDO = 0,
  MATERIAL_MAP_METALNESS,
  MATERIAL_MAP_NORMAL,
  MATERIAL_MAP_ROUGHNESS,
  MATERIAL_MAP_OCCLUSION,
  MATERIAL_MAP_EMISSION,
  MATERIAL_MAP_HEIGHT,
  MATERIAL_MAP_CUBEMAP,
  MATERIAL_MAP_IRRADIANCE,
  MATERIAL_MAP_PREFILTER,
  MATERIAL_MAP_BRDF
} MaterialMapIndex;

#define MATERIAL_MAP_DIFFUSE MATERIAL_MAP_ALBEDO
#define MATERIAL_MAP_SPECULAR MATERIAL_MAP_METALNESS

/* An uploaded mesh owns a separate copy of each vertex stream. Updates and
 * draws address this storage, leaving the caller's CPU arrays unchanged. */
typedef struct zr_mesh_storage {
  unsigned int id;
  Mesh mesh;
  int sizes[9];
  bool sent;
  struct zr_mesh_storage *next;
} zr_mesh_storage;

static zr_mesh_storage *zr_mesh_buffers;
static unsigned int zr_buffer_serial;

static inline void zr_gpu_mesh_changes(zr_mesh_storage *p);
static inline void zr_gpu_mesh_closes(zr_mesh_storage *p);
static inline bool zr_gpu_mesh(zr_mesh_storage *p, Material material, Matrix transform,
                               Color tint);

static inline zr_mesh_storage *zr_find_mesh(unsigned int id) {
  for (zr_mesh_storage *p = zr_mesh_buffers; p; p = p->next) {
    if (p->id == id) {
      return p;
    }
  }
  return NULL;
}

static inline void zr_dispose_mesh(unsigned int id) {
  zr_mesh_storage **link = &zr_mesh_buffers;
  while (*link) {
    zr_mesh_storage *p = *link;
    if (p->id == id) {
      *link = p->next;
      zr_gpu_mesh_closes(p);
      zr_free_mesh_arrays(p->mesh);
      free(p);
      return;
    }
    link = &p->next;
  }
}

/* The default program consumes the same attribute slots as UploadMesh.
 * Uniform locations belong to a separate namespace. */
enum { ZR_POSITION = 0, ZR_TEXCOORD = 1, ZR_COLOR = 3 };

static Color zr_attribute_color = {255, 255, 255, 255};
static Vector2 zr_attribute_uv;

static inline void *zr_mesh_attr(Mesh m, int slot) {
  switch (slot) {
  case ZR_POSITION:
    return m.vertices;
  case ZR_TEXCOORD:
    return m.texcoords;
  case 2:
    return m.normals;
  case ZR_COLOR:
    return m.colors;
  case 4:
    return m.tangents;
  case 5:
    return m.texcoords2;
  case 6:
    return m.indices;
  case 7:
    return m.boneIndices;
  case 8:
    return m.boneWeights;
  }
  return NULL;
}

static inline void UploadMesh(Mesh *mesh, bool dynamic) {
  /* The CPU storage allows updates for both usage hints. */
  (void)dynamic;
  if (!mesh || mesh->vaoId || !zr_mesh_indices_valid(*mesh) ||
      mesh->vertexCount > 2147483647 / 16 || mesh->triangleCount > 2147483647 / 6) {
    return;
  }
  zr_mesh_storage *p = calloc(1, sizeof(zr_mesh_storage));
  if (!p) {
    return;
  }
  unsigned *ids = calloc(9, sizeof(unsigned));
  if (!ids) {
    free(p);
    return;
  }
  int sizes[] = {12, 8, 12, 4, 16, 8, 6, 4, 16};
  p->mesh.vertexCount = mesh->vertexCount;
  p->mesh.triangleCount = mesh->triangleCount;
  for (int i = 0; i < 9; i++) {
    void *src = zr_mesh_attr(*mesh, i);
    if (!src) {
      continue;
    }
    int bytes = sizes[i] * (i == 6 ? mesh->triangleCount : mesh->vertexCount);
    void *dst = malloc(bytes);
    if (!dst) {
      zr_free_mesh_arrays(p->mesh);
      free(ids);
      free(p);
      return;
    }
    memcpy(dst, src, bytes);
    p->sizes[i] = bytes;
    ids[i] = ++zr_buffer_serial;
    switch (i) {
    case ZR_POSITION:
      p->mesh.vertices = dst;
      break;
    case ZR_TEXCOORD:
      p->mesh.texcoords = dst;
      break;
    case 2:
      p->mesh.normals = dst;
      break;
    case ZR_COLOR:
      p->mesh.colors = dst;
      break;
    case 4:
      p->mesh.tangents = dst;
      break;
    case 5:
      p->mesh.texcoords2 = dst;
      break;
    case 6:
      p->mesh.indices = dst;
      break;
    case 7:
      p->mesh.boneIndices = dst;
      break;
    case 8:
      p->mesh.boneWeights = dst;
      break;
    }
  }
  p->id = ++zr_buffer_serial;
  p->next = zr_mesh_buffers;
  zr_mesh_buffers = p;
  if (!mesh->colors) {
    zr_attribute_color = WHITE;
  }
  if (!mesh->texcoords) {
    zr_attribute_uv = (Vector2){0};
  }
  mesh->vaoId = p->id;
  mesh->vboId = ids;
}

static inline void zr_update_tangents(Mesh *mesh) {
  zr_mesh_storage *p = zr_find_mesh(mesh->vaoId);
  if (!p || !mesh->vboId || mesh->vertexCount != p->mesh.vertexCount) {
    return;
  }
  int bytes = mesh->vertexCount * 16;
  float *next = realloc(p->mesh.tangents, bytes);
  if (!next) {
    return;
  }
  memcpy(next, mesh->tangents, bytes);
  p->mesh.tangents = next;
  p->sizes[4] = bytes;
  if (!mesh->vboId[4]) {
    mesh->vboId[4] = ++zr_buffer_serial;
  }
}

static inline void UpdateMeshBuffer(Mesh mesh, int index, const void *data,
                                    int dataSize, int offset) {
  zr_mesh_storage *p = zr_find_mesh(mesh.vaoId);
  if (!p || !data || index < 0 || index > 8 || offset < 0 || dataSize <= 0 ||
      offset > p->sizes[index] - dataSize) {
    return;
  }
  zr_gpu_mesh_changes(p);
  memcpy((unsigned char *)zr_mesh_attr(p->mesh, index) + offset, data, dataSize);
}

/* Shader 1 is the built-in modulated texture pipeline in raster.h. */
enum { ZR_TEXTURE_PROGRAM = 1, ZR_MATERIAL_MAPS = 12 };

typedef struct zr_binding {
  const char *name;
  int index, location;
} zr_binding;

static const zr_binding zr_bindings[] = {
    {"vertexPosition", SHADER_LOC_VERTEX_POSITION, ZR_POSITION},
    {"vertexTexCoord", SHADER_LOC_VERTEX_TEXCOORD01, ZR_TEXCOORD},
    {"vertexColor", SHADER_LOC_VERTEX_COLOR, ZR_COLOR},
    {"mvp", SHADER_LOC_MATRIX_MVP, 0},
    {"texture0", SHADER_LOC_MAP_ALBEDO, 1},
    {"colDiffuse", SHADER_LOC_COLOR_DIFFUSE, 2},
};

static inline Shader zr_texture_shader(void) {
  static int locations[32];
  static bool initialized;
  if (!initialized) {
    for (int i = 0; i < 32; i++) {
      locations[i] = -1;
    }
    for (unsigned i = 0; i < sizeof(zr_bindings) / sizeof(zr_bindings[0]); i++) {
      locations[zr_bindings[i].index] = zr_bindings[i].location;
    }
    initialized = true;
  }
  return (Shader){ZR_TEXTURE_PROGRAM, locations};
}

static inline bool IsShaderValid(Shader shader) {
  return shader.id > 0 && shader.locs != NULL;
}

#include "shader.h"

static inline int zr_shader_location(Shader shader, const char *name, bool attribute) {
  if (shader.id != ZR_TEXTURE_PROGRAM) {
    return zr_custom_location(shader, name, attribute);
  }
  if (!name) {
    return -1;
  }
  for (unsigned i = 0; i < sizeof(zr_bindings) / sizeof(zr_bindings[0]); i++) {
    const zr_binding *b = &zr_bindings[i];
    if (attribute != (b->index <= SHADER_LOC_VERTEX_COLOR)) {
      continue;
    }
    if (!strcmp(name, b->name)) {
      return b->location;
    }
    if (!attribute) {
      size_t n = strlen(b->name);
      if (!strncmp(name, b->name, n) && !strcmp(name + n, "[0]")) {
        return b->location;
      }
    }
  }
  return -1;
}

static inline int GetShaderLocation(Shader shader, const char *uniformName) {
  return zr_shader_location(shader, uniformName, false);
}

static inline int GetShaderLocationAttrib(Shader shader, const char *attribName) {
  return zr_shader_location(shader, attribName, true);
}

static inline Material LoadMaterialDefault(void) {
  Material m = {0};
  m.maps = calloc(ZR_MATERIAL_MAPS, sizeof(MaterialMap));
  if (!m.maps) {
    return m;
  }
  m.shader = zr_texture_shader();
  m.maps[MATERIAL_MAP_ALBEDO].color = WHITE;
  m.maps[MATERIAL_MAP_ALBEDO].texture =
      (Texture2D){1, 1, 1, 1, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8};
  m.maps[MATERIAL_MAP_SPECULAR].color = WHITE;
  return m;
}

static inline bool IsMaterialValid(Material material) {
  return material.maps && material.shader.id > 0;
}

static inline void SetMaterialTexture(Material *material, int mapType,
                                      Texture2D texture) {
  if (material && material->maps && mapType >= 0 && mapType < ZR_MATERIAL_MAPS) {
    material->maps[mapType].texture = texture;
  }
}

static inline void UnloadMaterial(Material material) {
  if (material.shader.id != ZR_TEXTURE_PROGRAM) {
    UnloadShader(material.shader);
  }
  if (!material.maps) {
    return;
  }
  for (int i = 0; i < ZR_MATERIAL_MAPS; i++) {
    if (material.maps[i].texture.id > 1) {
      UnloadTexture(material.maps[i].texture);
    }
  }
  free(material.maps);
}

static inline Model LoadModelFromMesh(Mesh mesh) {
  Model model = {0};
  model.meshes = calloc(1, sizeof(Mesh));
  model.materials = calloc(1, sizeof(Material));
  model.meshMaterial = calloc(1, sizeof(int));
  if (model.materials) {
    model.materials[0] = LoadMaterialDefault();
  }
  if (!model.meshes || !model.materials || !model.meshMaterial ||
      !model.materials[0].maps) {
    if (model.materials) {
      UnloadMaterial(model.materials[0]);
    }
    free(model.meshes);
    free(model.materials);
    free(model.meshMaterial);
    return (Model){0};
  }
  model.meshCount = model.materialCount = 1;
  model.meshes[0] = mesh;
  model.transform = zr_MatrixIdentity();
  return model;
}

static inline bool IsModelValid(Model model) {
  if (!model.meshes || !model.materials || !model.meshMaterial ||
      model.meshCount <= 0 || model.materialCount <= 0) {
    return false;
  }
  for (int i = 0; i < model.meshCount; i++) {
    Mesh m = model.meshes[i];
    if (!zr_find_mesh(m.vaoId) || !m.vboId) {
      return false;
    }
    for (int j = 0; j < 7; j++) {
      if (zr_mesh_attr(m, j) && !m.vboId[j]) {
        return false;
      }
    }
  }
  return true;
}

static inline void UnloadModel(Model model) {
  for (int i = 0; i < model.meshCount; i++) {
    UnloadMesh(model.meshes[i]);
  }
  for (int i = 0; i < model.materialCount; i++) {
    free(model.materials[i].maps);
  }
  free(model.meshes);
  free(model.materials);
  free(model.meshMaterial);
  free(model.skeleton.bones);
  free(model.skeleton.bindPose);
  free(model.currentPose);
  free(model.boneMatrices);
}

static inline void SetModelMeshMaterial(Model *model, int meshId, int materialId) {
  if (model && model->meshMaterial && meshId >= 0 && meshId < model->meshCount &&
      materialId >= 0 && materialId < model->materialCount) {
    model->meshMaterial[meshId] = materialId;
  }
}

static inline BoundingBox GetModelBoundingBox(Model model) {
  BoundingBox bounds = {0};
  if (model.meshCount > 0 && model.meshes) {
    bounds = GetMeshBoundingBox(model.meshes[0]);
    for (int i = 1; i < model.meshCount; i++) {
      BoundingBox b = GetMeshBoundingBox(model.meshes[i]);
      bounds.min = (Vector3){fmin(bounds.min.x, b.min.x), fmin(bounds.min.y, b.min.y),
                             fmin(bounds.min.z, b.min.z)};
      bounds.max = (Vector3){fmax(bounds.max.x, b.max.x), fmax(bounds.max.y, b.max.y),
                             fmax(bounds.max.z, b.max.z)};
    }
  }
  bounds.min = zr_Vector3Transform(bounds.min, model.transform);
  bounds.max = zr_Vector3Transform(bounds.max, model.transform);
  return bounds;
}

static inline void zr_draw_mesh(Mesh mesh, Material material, Matrix transform,
                                Color tint, bool wires) {
  zr_mesh_storage *storage = zr_find_mesh(mesh.vaoId);
  if (!storage || !IsMaterialValid(material) || !zr_mesh_indices_valid(storage->mesh)) {
    return;
  }
  Mesh m = storage->mesh;
  MaterialMap map = material.maps[MATERIAL_MAP_DIFFUSE];
  Color base = ColorTint(map.color, tint);
  zr_program *previous = zr_current_program;
  zr_program *program = zr_find_program(material.shader);
  if (material.shader.id != ZR_TEXTURE_PROGRAM && !program) {
    zr_gpu_mesh(storage, material, transform, base);
    return;
  }
  zr_current_program = program;
  if (zr_current_program) {
    int loc = zr_current_program->shader.locs[SHADER_LOC_COLOR_DIFFUSE];
    zr_register *diffuse = zr_uniform(material.shader, loc, 4);
    if (diffuse) {
      zr_store_color(diffuse->value, base);
    }
    base = WHITE;
  }
  rlSetTexture(map.texture.id);
  rlBegin(wires ? RL_LINES : RL_TRIANGLES);
  for (int i = 0; i < m.triangleCount; i++) {
    int index[3];
    Vector3 v[3];
    for (int k = 0; k < 3; k++) {
      int j = 3 * i + k;
      index[k] = m.indices ? m.indices[j] : j;
      v[k] = zr_Vector3Transform(zr_mesh_point(m, index[k]), transform);
    }
    if (zr_space) {
      Vector3 normal = zr_Vector3CrossProduct(zr_Vector3Subtract(v[1], v[0]),
                                              zr_Vector3Subtract(v[2], v[0]));
      Vector3 view = zr_Vector3Subtract(
          zr_view3.position,
          zr_view3.projection == CAMERA_ORTHOGRAPHIC ? zr_view3.target : v[0]);
      if (!zr_no_cull && zr_Vector3DotProduct(normal, view) <= 0) {
        continue;
      }
    }
    for (int j = 0; j < (wires ? 6 : 3); j++) {
      int k = wires ? ((j + 1) / 2) % 3 : j, id = index[k];
      Color color =
          ColorTint(m.colors ? ((Color *)m.colors)[id] : zr_attribute_color, base);
      rlColor4ub(color.r, color.g, color.b, color.a);
      if (m.texcoords) {
        rlTexCoord2f(m.texcoords[id * 2], m.texcoords[id * 2 + 1]);
      } else {
        rlTexCoord2f(zr_attribute_uv.x, zr_attribute_uv.y);
      }
      rlVertex3f(v[k].x, v[k].y, v[k].z);
    }
  }
  rlEnd();
  rlSetTexture(0);
  zr_current_program = previous;
}

static inline void DrawMesh(Mesh mesh, Material material, Matrix transform) {
  zr_draw_mesh(mesh, material, transform, WHITE, false);
}

static inline void DrawMeshInstanced(Mesh mesh, Material material,
                                     const Matrix *transforms, int instances) {
  if (transforms) {
    for (int i = 0; i < instances; i++) {
      DrawMesh(mesh, material, transforms[i]);
    }
  }
}

static inline void zr_draw_model(Model model, Vector3 position, Vector3 axis,
                                 float angle, Vector3 scale, Color tint, bool wires) {
  Matrix sr = zr_MatrixMultiply(zr_MatrixScale(scale.x, scale.y, scale.z),
                                zr_MatrixRotate(axis, angle * DEG2RAD));
  Matrix transform = zr_MatrixMultiply(
      model.transform,
      zr_MatrixMultiply(sr, zr_MatrixTranslate(position.x, position.y, position.z)));
  for (int i = 0; i < model.meshCount; i++) {
    int index = model.meshMaterial[i];
    if (index >= 0 && index < model.materialCount) {
      zr_draw_mesh(model.meshes[i], model.materials[index], transform, tint, wires);
    }
  }
}

static inline void DrawModelEx(Model model, Vector3 position, Vector3 axis, float angle,
                               Vector3 scale, Color tint) {
  zr_draw_model(model, position, axis, angle, scale, tint, false);
}

static inline void DrawModel(Model model, Vector3 position, float scale, Color tint) {
  DrawModelEx(model, position, (Vector3){0, 1, 0}, 0, (Vector3){scale, scale, scale},
              tint);
}

static inline void DrawModelWiresEx(Model model, Vector3 position, Vector3 axis,
                                    float angle, Vector3 scale, Color tint) {
  zr_draw_model(model, position, axis, angle, scale, tint, true);
}

static inline void DrawModelWires(Model model, Vector3 position, float scale,
                                  Color tint) {
  DrawModelWiresEx(model, position, (Vector3){0, 1, 0}, 0,
                   (Vector3){scale, scale, scale}, tint);
}

static inline bool IsModelAnimationValid(Model model, ModelAnimation animation) {
  return model.skeleton.boneCount == animation.boneCount;
}

static inline void UnloadModelAnimations(ModelAnimation *animations, int count) {
  if (!animations) {
    return;
  }
  for (int i = 0; i < count; i++) {
    if (animations[i].keyframePoses) {
      for (int k = 0; k < animations[i].keyframeCount; k++) {
        free(animations[i].keyframePoses[k]);
      }
    }
    free(animations[i].keyframePoses);
  }
  free(animations);
}

static inline Quaternion zr_slerp(Quaternion a, Quaternion b, float t) {
  float dot = a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w;
  if (dot < 0) {
    dot = -dot;
    b = (Quaternion){-b.x, -b.y, -b.z, -b.w};
  }
  if (dot >= 1) {
    return a;
  }
  float u = 1 - t, v = t;
  if (dot < 0.95f) {
    float angle = acos(dot), s = sin(angle);
    u = sin(u * angle) / s;
    v = sin(v * angle) / s;
  }
  Quaternion q = {a.x * u + b.x * v, a.y * u + b.y * v, a.z * u + b.z * v,
                  a.w * u + b.w * v};
  float length = sqrt(q.x * q.x + q.y * q.y + q.z * q.z + q.w * q.w);
  if (length > 0) {
    q = (Quaternion){q.x / length, q.y / length, q.z / length, q.w / length};
  }
  return q;
}

static inline Transform zr_blend_pose(Transform a, Transform b, float t) {
  return (Transform){zr_Vector3Lerp(a.translation, b.translation, t),
                     zr_slerp(a.rotation, b.rotation, t),
                     zr_Vector3Lerp(a.scale, b.scale, t)};
}

static inline Transform zr_get_pose(ModelAnimation anim, float frame, unsigned bone) {
  int i = (int)frame % anim.keyframeCount, j = (i + 1) % anim.keyframeCount;
  return zr_blend_pose(anim.keyframePoses[i][bone], anim.keyframePoses[j][bone],
                       frame - floor(frame));
}

static inline Matrix zr_pose_matrix(Transform t) {
  Quaternion q = t.rotation;
  Matrix m = zr_MatrixIdentity();
  m.m0 = 1 - 2 * (q.y * q.y + q.z * q.z);
  m.m1 = 2 * (q.x * q.y + q.w * q.z);
  m.m2 = 2 * (q.x * q.z - q.w * q.y);
  m.m4 = 2 * (q.x * q.y - q.w * q.z);
  m.m5 = 1 - 2 * (q.x * q.x + q.z * q.z);
  m.m6 = 2 * (q.y * q.z + q.w * q.x);
  m.m8 = 2 * (q.x * q.z + q.w * q.y);
  m.m9 = 2 * (q.y * q.z - q.w * q.x);
  m.m10 = 1 - 2 * (q.x * q.x + q.y * q.y);
  m.m12 = t.translation.x;
  m.m13 = t.translation.y;
  m.m14 = t.translation.z;
  return zr_MatrixMultiply(zr_MatrixScale(t.scale.x, t.scale.y, t.scale.z), m);
}

/* Reciprocal basis of an affine transform. Skin normals use the inverse
 * transpose of the linear part, independent of the bone translation. */
static inline Matrix zr_inverse_pose(Matrix m, bool normals) {
  Vector3 x = {m.m0, m.m1, m.m2}, y = {m.m4, m.m5, m.m6}, z = {m.m8, m.m9, m.m10};
  Vector3 a = zr_Vector3CrossProduct(y, z), b = zr_Vector3CrossProduct(z, x),
          c = zr_Vector3CrossProduct(x, y);
  float det = zr_Vector3DotProduct(x, a);
  if (!det) {
    return (Matrix){0};
  }
  a = zr_Vector3Scale(a, 1 / det);
  b = zr_Vector3Scale(b, 1 / det);
  c = zr_Vector3Scale(c, 1 / det);
  if (normals) {
    return (Matrix){a.x, b.x, c.x, 0, a.y, b.y, c.y, 0, a.z, b.z, c.z, 0, 0, 0, 0, 1};
  }
  Vector3 pos = {m.m12, m.m13, m.m14};
  return (Matrix){a.x, a.y, a.z, -zr_Vector3DotProduct(a, pos),
                  b.x, b.y, b.z, -zr_Vector3DotProduct(b, pos),
                  c.x, c.y, c.z, -zr_Vector3DotProduct(c, pos),
                  0,   0,   0,   1};
}

static inline void zr_skin(Model model) {
  for (int i = 0; i < model.meshCount; i++) {
    Mesh *m = model.meshes + i;
    if (!m->boneWeights || !m->boneIndices || !m->vertices || m->vertexCount < 1 ||
        m->vertexCount > 2147483647 / 16) {
      continue;
    }
    int size = m->vertexCount * 3 * sizeof(float);
    if (!m->animVertices) {
      m->animVertices = malloc(size);
    }
    if (m->normals && !m->animNormals) {
      m->animNormals = malloc(size);
    }
    if (!m->animVertices || (m->normals && !m->animNormals)) {
      continue;
    }
    for (int j = 0; j < m->vertexCount; j++) {
      Vector3 v = {0}, n = {0};
      for (int k = 0; k < 4; k++) {
        unsigned bone = m->boneIndices[4 * j + k];
        float weight = m->boneWeights[4 * j + k];
        if (!weight || bone >= model.skeleton.boneCount) {
          continue;
        }
        Matrix mat = model.boneMatrices[bone];
        Vector3 moved = zr_Vector3Transform(zr_mesh_point(*m, j), mat);
        v = zr_Vector3Add(v, zr_Vector3Scale(moved, weight));
        if (m->normals) {
          float *p = m->normals + 3 * j;
          Vector3 rotated = zr_Vector3Transform((Vector3){p[0], p[1], p[2]},
                                                zr_inverse_pose(mat, true));
          n = zr_Vector3Add(n, zr_Vector3Scale(rotated, weight));
        }
      }
      memcpy(m->animVertices + 3 * j, &v, sizeof(Vector3));
      if (m->normals) {
        memcpy(m->animNormals + 3 * j, &n, sizeof(Vector3));
      }
    }
    UpdateMeshBuffer(*m, 0, m->animVertices, size, 0);
    if (m->normals) {
      UpdateMeshBuffer(*m, 2, m->animNormals, size, 0);
    }
  }
}

static inline void UpdateModelAnimationEx(Model model, ModelAnimation a, float frameA,
                                          ModelAnimation b, float frameB, float blend) {
  if (!model.boneMatrices || !model.currentPose || !model.skeleton.bindPose ||
      !IsModelAnimationValid(model, a) || !IsModelAnimationValid(model, b) ||
      a.keyframeCount <= 0 || b.keyframeCount <= 0 || !a.keyframePoses ||
      !b.keyframePoses || frameA < 0 || frameB < 0 || blend < 0 || blend > 1) {
    return;
  }
  for (unsigned i = 0; i < model.skeleton.boneCount; i++) {
    Transform pose =
        zr_blend_pose(zr_get_pose(a, frameA, i), zr_get_pose(b, frameB, i), blend);
    model.currentPose[i] = pose;
    Matrix inverse = zr_inverse_pose(zr_pose_matrix(model.skeleton.bindPose[i]), false);
    model.boneMatrices[i] = zr_MatrixMultiply(inverse, zr_pose_matrix(pose));
  }
  zr_skin(model);
}

static inline void UpdateModelAnimation(Model model, ModelAnimation anim, float frame) {
  if (model.skeleton.bones) {
    UpdateModelAnimationEx(model, anim, frame, anim, frame, 0);
  }
}
