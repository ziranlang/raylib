/* IQM v2 shares one set of vertex streams between meshes. Decode their
 * little-endian components with the same readers as the animation tracks.
 * Keep joint and triangle indices local to the arrays they will address. */
static inline bool zr_iqm_skeleton(Model *model, const unsigned char *data,
                                   unsigned size) {
  unsigned names = zr_iqm_word(data + 28), text = zr_iqm_word(data + 32);
  unsigned count = zr_iqm_word(data + 68), offset = zr_iqm_word(data + 72);
  if (!count || count > 256 || !zr_iqm_range(size, offset, count, 48) ||
      !zr_iqm_range(size, text, names, 1)) {
    return false;
  }
  ModelSkeleton *s = &model->skeleton;
  s->boneCount = count;
  s->bones = calloc(count, sizeof(BoneInfo));
  s->bindPose = calloc(count, sizeof(Transform));
  model->currentPose = calloc(count, sizeof(Transform));
  model->boneMatrices = calloc(count, sizeof(Matrix));
  if (!s->bones || !s->bindPose || !model->currentPose || !model->boneMatrices) {
    return false;
  }
  for (unsigned i = 0; i < count; i++) {
    const unsigned char *joint = data + offset + 48 * i;
    unsigned name = zr_iqm_word(joint);
    int parent = (int)zr_iqm_word(joint + 4);
    if (name >= names || parent < -1 || parent >= (int)i) {
      return false;
    }
    BoneInfo *bone = s->bones + i;
    bone->parent = parent;
    for (unsigned j = 0;
         j < sizeof(bone->name) - 1 && name + j < names && data[text + name + j]; j++) {
      bone->name[j] = data[text + name + j];
    }
    float values[10];
    for (int j = 0; j < 10; j++) {
      values[j] = zr_read_float(joint + 8 + j * 4);
    }
    s->bindPose[i] = zr_iqm_pose(values, parent < 0 ? NULL : s->bindPose + parent);
    model->currentPose[i] = s->bindPose[i];
    model->boneMatrices[i] = zr_MatrixIdentity();
  }
  return true;
}

static inline bool zr_iqm_streams(const unsigned char *data, unsigned size,
                                  unsigned vertices, const unsigned char **streams) {
  unsigned count = zr_iqm_word(data + 44), offset = zr_iqm_word(data + 52);
  if (!zr_iqm_range(size, offset, count, 20)) {
    return false;
  }
  // Position, UV, normal, tangent, blend indices and weights, vertex color.
  int widths[] = {3, 2, 3, 4, 4, 4, 4};
  for (unsigned i = 0; i < count; i++) {
    const unsigned char *a = data + offset + 20 * i;
    unsigned type = zr_iqm_word(a), format = zr_iqm_word(a + 8);
    unsigned width = zr_iqm_word(a + 12), start = zr_iqm_word(a + 16);
    if (type > 6) {
      continue;
    }
    if (streams[type] || width != (unsigned)widths[type] ||
        format != (type < 4 ? 7 : 1) ||
        !zr_iqm_range(size, start, vertices, width * (type < 4 ? 4 : 1))) {
      return false;
    }
    streams[type] = data + start;
  }
  return streams[0] && streams[1] && streams[2] && streams[4] && streams[5];
}

static inline bool zr_iqm_mesh(Mesh *mesh, const unsigned char *info,
                               const unsigned char **streams, unsigned vertices,
                               const unsigned char *indices, unsigned triangles,
                               unsigned bones) {
  unsigned first = zr_iqm_word(info + 8), n = zr_iqm_word(info + 12);
  unsigned start = zr_iqm_word(info + 16), faces = zr_iqm_word(info + 20);
  if (!n || n > 65536 || !faces || !zr_iqm_range(vertices, first, n, 1) ||
      !zr_iqm_range(triangles, start, faces, 1)) {
    return false;
  }
  *mesh = zr_mesh(n, faces, true);
  if (!mesh->vertices) {
    return false;
  }
  // The 6.2 IQM loader stores the count on ModelSkeleton only.
  mesh->boneIndices = malloc(n * 4);
  mesh->boneWeights = malloc(n * 4 * sizeof(float));
  if (streams[3]) {
    mesh->tangents = malloc(n * 4 * sizeof(float));
  }
  if (streams[6]) {
    mesh->colors = malloc(n * 4);
  }
  if (!mesh->boneIndices || !mesh->boneWeights || (streams[3] && !mesh->tangents) ||
      (streams[6] && !mesh->colors)) {
    return false;
  }
  float *fields[] = {mesh->vertices, mesh->texcoords, mesh->normals, mesh->tangents};
  for (int k = 0; k < 4; k++) {
    if (fields[k]) {
      unsigned width = k == 1 ? 2 : k == 3 ? 4 : 3;
      for (unsigned i = 0; i < n * width; i++) {
        fields[k][i] = zr_read_float(streams[k] + 4 * (first * width + i));
      }
    }
  }
  for (unsigned i = 0; i < n * 4; i++) {
    unsigned j = first * 4 + i;
    if (streams[5][j] && streams[4][j] >= bones) {
      return false;
    }
    mesh->boneIndices[i] = streams[4][j];
    mesh->boneWeights[i] = streams[5][j] / 255.0f;
    if (mesh->colors) {
      mesh->colors[i] = streams[6][j];
    }
  }
  for (unsigned i = 0; i < faces; i++) {
    for (unsigned j = 0; j < 3; j++) {
      unsigned index = zr_iqm_word(indices + (start + i) * 12 + j * 4);
      if (index < first || index - first >= n) {
        return false;
      }
      mesh->indices[3 * i + 2 - j] = index - first;
    }
  }
  UploadMesh(mesh, false);
  return mesh->vaoId != 0;
}

static inline Model zr_iqm_model(const unsigned char *data, unsigned size) {
  Model model = {0};
  if (size < 124 || memcmp(data, "INTERQUAKEMODEL", 16) ||
      zr_iqm_word(data + 16) != 2 || zr_iqm_word(data + 20) != size) {
    return model;
  }
  unsigned n = zr_iqm_word(data + 36), meshes = zr_iqm_word(data + 40);
  unsigned vertices = zr_iqm_word(data + 48), triangles = zr_iqm_word(data + 56);
  unsigned indices = zr_iqm_word(data + 60);
  const unsigned char *streams[7] = {0};
  if (!n || n > triangles || n > 2147483647 / sizeof(Mesh) ||
      !zr_iqm_range(size, meshes, n, 24) ||
      !zr_iqm_range(size, indices, triangles, 12) ||
      !zr_iqm_streams(data, size, vertices, streams)) {
    return model;
  }
  model.transform = zr_MatrixIdentity();
  model.meshes = calloc(n, sizeof(Mesh));
  model.meshMaterial = calloc(n, sizeof(int));
  model.materials = calloc(1, sizeof(Material));
  if (!model.meshes || !model.meshMaterial || !model.materials ||
      !zr_iqm_skeleton(&model, data, size)) {
    UnloadModel(model);
    return (Model){0};
  }
  model.materialCount = 1;
  model.materials[0] = LoadMaterialDefault();
  // Bound total decoded storage even for overlapping mesh ranges.
  unsigned remainingVertices = vertices, remainingFaces = triangles;
  for (unsigned i = 0; i < n; i++) {
    const unsigned char *info = data + meshes + i * 24;
    model.meshCount++;
    if (!model.materials[0].maps || zr_iqm_word(info + 12) > remainingVertices ||
        zr_iqm_word(info + 20) > remainingFaces ||
        !zr_iqm_mesh(model.meshes + i, info, streams, vertices, data + indices,
                     triangles, model.skeleton.boneCount)) {
      UnloadModel(model);
      return (Model){0};
    }
    remainingVertices -= model.meshes[i].vertexCount;
    remainingFaces -= model.meshes[i].triangleCount;
  }
  return model;
}

static inline Model zr_load_iqm(const char *path) {
  int length = 0;
  unsigned char *bytes = LoadFileData(path, &length);
  Model model = bytes && length > 0 ? zr_iqm_model(bytes, length) : (Model){0};
  UnloadFileData(bytes);
  return model;
}
