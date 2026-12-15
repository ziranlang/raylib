/* Mesh layout, winding and texture coordinates adapted from raylib 6.2
 * rmodels.c. See RAYLIB-LICENSE. */
static inline void zr_dispose_mesh(unsigned int id);
static inline void UploadMesh(Mesh *mesh, bool dynamic);
static inline void zr_update_tangents(Mesh *mesh);

static inline void zr_free_mesh_arrays(Mesh mesh) {
  free(mesh.vertices);
  free(mesh.texcoords);
  free(mesh.texcoords2);
  free(mesh.normals);
  free(mesh.tangents);
  free(mesh.colors);
  free(mesh.indices);
  free(mesh.boneIndices);
  free(mesh.boneWeights);
  free(mesh.animVertices);
  free(mesh.animNormals);
  free(mesh.vboId);
}

static inline void UnloadMesh(Mesh mesh) {
  if (mesh.vaoId) {
    zr_dispose_mesh(mesh.vaoId);
  }
  zr_free_mesh_arrays(mesh);
}

static inline Mesh zr_mesh(int vertices, int triangles, bool indexed) {
  Mesh mesh = {0};
  mesh.vertexCount = vertices;
  mesh.triangleCount = triangles;
  mesh.vertices = calloc(3 * vertices, sizeof(float));
  mesh.normals = calloc(3 * vertices, sizeof(float));
  mesh.texcoords = calloc(2 * vertices, sizeof(float));
  if (indexed) {
    mesh.indices = calloc(3 * triangles, sizeof(unsigned short));
  }
  if (!mesh.vertices || !mesh.normals || !mesh.texcoords ||
      (indexed && !mesh.indices)) {
    UnloadMesh(mesh);
    return (Mesh){0};
  }
  return mesh;
}

static inline Mesh GenMeshPoly(int sides, float radius) {
  if (sides < 3 || sides > 2147483647 / (9 * sizeof(float))) {
    return (Mesh){0};
  }
  Mesh mesh = zr_mesh(sides * 3, sides, false);
  float d = 0, step = 360.0f / sides;
  for (int i = 0; i < mesh.vertexCount; i += 3) {
    for (int j = 0; j < 3; j++) {
      mesh.normals[(i + j) * 3 + 1] = 1;
    }
    mesh.vertices[i * 3 + 3] = sin(d * DEG2RAD) * radius;
    mesh.vertices[i * 3 + 5] = cos(d * DEG2RAD) * radius;
    d += step;
    mesh.vertices[i * 3 + 6] = sin(d * DEG2RAD) * radius;
    mesh.vertices[i * 3 + 8] = cos(d * DEG2RAD) * radius;
  }
  UploadMesh(&mesh, false);
  return mesh;
}

static inline Mesh GenMeshPlane(float width, float length, int resX, int resZ) {
  if (resX < 1 || resZ < 1 || resX >= 65536 || resZ >= 65536 ||
      (resX + 1) > 65536 / (resZ + 1)) {
    return (Mesh){0};
  }
  int stride = resX + 1;
  Mesh mesh = zr_mesh(stride * (resZ + 1), resX * resZ * 2, true);
  if (!mesh.vertices) {
    return mesh;
  }
  int t = 0;
  for (int z = 0; z <= resZ; z++) {
    for (int x = 0; x <= resX; x++) {
      int i = x + stride * z;
      float u = (float)x / resX, v = (float)z / resZ;
      mesh.vertices[3 * i] = (u - 0.5f) * width;
      mesh.vertices[3 * i + 2] = (v - 0.5f) * length;
      mesh.normals[3 * i + 1] = 1;
      mesh.texcoords[2 * i] = u;
      mesh.texcoords[2 * i + 1] = v;
      if (x < resX && z < resZ) {
        mesh.indices[t++] = i + stride;
        mesh.indices[t++] = i + 1;
        mesh.indices[t++] = i;
        mesh.indices[t++] = i + stride;
        mesh.indices[t++] = i + stride + 1;
        mesh.indices[t++] = i + 1;
      }
    }
  }
  UploadMesh(&mesh, false);
  return mesh;
}

static inline Mesh GenMeshCube(float width, float height, float length) {
  Mesh mesh = zr_mesh(24, 12, true);
  if (!mesh.vertices) {
    return mesh;
  }
  float vertices[] = {
      -width / 2, -height / 2, length / 2,  width / 2,  -height / 2, length / 2,
      width / 2,  height / 2,  length / 2,  -width / 2, height / 2,  length / 2,
      -width / 2, -height / 2, -length / 2, -width / 2, height / 2,  -length / 2,
      width / 2,  height / 2,  -length / 2, width / 2,  -height / 2, -length / 2,
      -width / 2, height / 2,  -length / 2, -width / 2, height / 2,  length / 2,
      width / 2,  height / 2,  length / 2,  width / 2,  height / 2,  -length / 2,
      -width / 2, -height / 2, -length / 2, width / 2,  -height / 2, -length / 2,
      width / 2,  -height / 2, length / 2,  -width / 2, -height / 2, length / 2,
      width / 2,  -height / 2, -length / 2, width / 2,  height / 2,  -length / 2,
      width / 2,  height / 2,  length / 2,  width / 2,  -height / 2, length / 2,
      -width / 2, -height / 2, -length / 2, -width / 2, -height / 2, length / 2,
      -width / 2, height / 2,  length / 2,  -width / 2, height / 2,  -length / 2};
  memcpy(mesh.vertices, vertices, sizeof(vertices));
  float texcoords[] = {0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.0f,
                       1.0f, 1.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f,
                       1.0f, 0.0f, 1.0f, 1.0f, 1.0f, 1.0f, 0.0f, 1.0f, 0.0f, 0.0f,
                       1.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f, 0.0f, 0.0f,
                       0.0f, 0.0f, 1.0f, 0.0f, 1.0f, 1.0f, 0.0f, 1.0f};
  memcpy(mesh.texcoords, texcoords, sizeof(texcoords));
  float normals[] = {0.0f,  0.0f,  1.0f,  0.0f,  0.0f,  1.0f,  0.0f,  0.0f,  1.0f,
                     0.0f,  0.0f,  1.0f,  0.0f,  0.0f,  -1.0f, 0.0f,  0.0f,  -1.0f,
                     0.0f,  0.0f,  -1.0f, 0.0f,  0.0f,  -1.0f, 0.0f,  1.0f,  0.0f,
                     0.0f,  1.0f,  0.0f,  0.0f,  1.0f,  0.0f,  0.0f,  1.0f,  0.0f,
                     0.0f,  -1.0f, 0.0f,  0.0f,  -1.0f, 0.0f,  0.0f,  -1.0f, 0.0f,
                     0.0f,  -1.0f, 0.0f,  1.0f,  0.0f,  0.0f,  1.0f,  0.0f,  0.0f,
                     1.0f,  0.0f,  0.0f,  1.0f,  0.0f,  0.0f,  -1.0f, 0.0f,  0.0f,
                     -1.0f, 0.0f,  0.0f,  -1.0f, 0.0f,  0.0f,  -1.0f, 0.0f,  0.0f};
  memcpy(mesh.normals, normals, sizeof(normals));
  int k = 0;

  // Indices can be initialized right now
  for (int i = 0; i < 36; i += 6) {
    mesh.indices[i] = 4 * k;
    mesh.indices[i + 1] = 4 * k + 1;
    mesh.indices[i + 2] = 4 * k + 2;
    mesh.indices[i + 3] = 4 * k;
    mesh.indices[i + 4] = 4 * k + 2;
    mesh.indices[i + 5] = 4 * k + 3;

    k++;
  }

  UploadMesh(&mesh, false);
  return mesh;
}

static inline Vector3 zr_mesh_point(Mesh mesh, int index) {
  float *p = mesh.vertices + 3 * index;
  return (Vector3){p[0], p[1], p[2]};
}

static inline BoundingBox GetMeshBoundingBox(Mesh mesh) {
  BoundingBox box = {0};
  if (!mesh.vertices || mesh.vertexCount < 1) {
    return box;
  }
  box.min = zr_mesh_point(mesh, 0);
  box.max = box.min;
  for (int i = 1; i < mesh.vertexCount; i++) {
    Vector3 p = zr_mesh_point(mesh, i);
    box.min =
        (Vector3){fmin(p.x, box.min.x), fmin(p.y, box.min.y), fmin(p.z, box.min.z)};
    box.max =
        (Vector3){fmax(p.x, box.max.x), fmax(p.y, box.max.y), fmax(p.z, box.max.z)};
  }
  return box;
}

static inline RayCollision GetRayCollisionMesh(Ray ray, Mesh mesh, Matrix transform) {
  RayCollision closest = {0};
  if (!mesh.vertices || mesh.triangleCount > 2147483647 / 3) {
    return closest;
  }
  for (int i = 0; i < mesh.triangleCount; i++) {
    Vector3 points[3];
    for (int j = 0; j < 3; j++) {
      int index = mesh.indices ? mesh.indices[i * 3 + j] : i * 3 + j;
      if (index >= mesh.vertexCount) {
        return closest;
      }
      points[j] = zr_Vector3Transform(zr_mesh_point(mesh, index), transform);
    }
    RayCollision hit = GetRayCollisionTriangle(ray, points[0], points[1], points[2]);
    if (hit.hit && (!closest.hit || hit.distance < closest.distance)) {
      closest = hit;
    }
  }
  return closest;
}

static inline Mesh GenMeshHeightmap(Image heightmap, Vector3 size) {
  int w = heightmap.width - 1, h = heightmap.height - 1;
  if (!IsImageValid(heightmap) || w < 1 || h < 1 || w > 2147483647 / 72 / h) {
    return (Mesh){0};
  }
  Color *pixels = LoadImageColors(heightmap);
  if (!pixels) {
    return (Mesh){0};
  }
  Mesh mesh = zr_mesh(w * h * 6, w * h * 2, false);
  if (!mesh.vertices) {
    UnloadImageColors(pixels);
    return mesh;
  }
  int dx[6] = {0, 0, 1, 1, 0, 1}, dz[6] = {0, 1, 0, 0, 1, 1};
  for (int z = 0; z < h; z++) {
    for (int x = 0; x < w; x++) {
      int base = (z * w + x) * 6;
      Vector3 points[6];
      for (int k = 0; k < 6; k++) {
        int a = x + dx[k], b = z + dz[k], i = base + k;
        Color p = pixels[b * heightmap.width + a];
        float u = (float)a / w, v = (float)b / h;
        points[k] = (Vector3){size.x * u, (p.r + p.g + p.b) / 3.0f * (size.y / 255),
                              size.z * v};
        mesh.vertices[3 * i] = points[k].x;
        mesh.vertices[3 * i + 1] = points[k].y;
        mesh.vertices[3 * i + 2] = points[k].z;
        mesh.texcoords[2 * i] = u;
        mesh.texcoords[2 * i + 1] = v;
      }
      for (int k = 0; k < 6; k += 3) {
        Vector3 a = zr_Vector3Subtract(points[k + 1], points[k]),
                b = zr_Vector3Subtract(points[k + 2], points[k]);
        Vector3 normal = zr_Vector3Normalize(zr_Vector3CrossProduct(a, b));
        for (int j = 0; j < 3; j++) {
          int i = (base + k + j) * 3;
          mesh.normals[i] = normal.x;
          mesh.normals[i + 1] = normal.y;
          mesh.normals[i + 2] = normal.z;
        }
      }
    }
  }
  UnloadImageColors(pixels);
  UploadMesh(&mesh, false);
  return mesh;
}

static inline bool zr_mesh_indices_valid(Mesh mesh) {
  if (!mesh.vertices || mesh.vertexCount < 1 || mesh.triangleCount < 1 ||
      mesh.triangleCount > 2147483647 / 3) {
    return false;
  }
  if (!mesh.indices) {
    return mesh.triangleCount <= mesh.vertexCount / 3;
  }
  for (int i = 0; i < 3 * mesh.triangleCount; i++) {
    if (mesh.indices[i] >= mesh.vertexCount) {
      return false;
    }
  }
  return true;
}

static inline void GenMeshTangents(Mesh *mesh) {
  if (!mesh || !mesh->normals || !mesh->texcoords || !zr_mesh_indices_valid(*mesh) ||
      mesh->vertexCount > 2147483647 / 24) {
    return;
  }
  int n = mesh->vertexCount;
  Vector3 *dirs = calloc(2 * n, sizeof(Vector3));
  float *result = malloc(4 * n * sizeof(float));
  if (!dirs || !result) {
    free(dirs);
    free(result);
    return;
  }
  for (int t = 0; t < mesh->triangleCount; t++) {
    int a[3];
    for (int k = 0; k < 3; k++) {
      a[k] = mesh->indices ? mesh->indices[3 * t + k] : 3 * t + k;
    }
    Vector3 p = zr_mesh_point(*mesh, a[0]);
    Vector3 e1 = zr_Vector3Subtract(zr_mesh_point(*mesh, a[1]), p),
            e2 = zr_Vector3Subtract(zr_mesh_point(*mesh, a[2]), p);
    float *uv = mesh->texcoords;
    float s1 = uv[2 * a[1]] - uv[2 * a[0]], s2 = uv[2 * a[2]] - uv[2 * a[0]];
    float t1 = uv[2 * a[1] + 1] - uv[2 * a[0] + 1],
          t2 = uv[2 * a[2] + 1] - uv[2 * a[0] + 1];
    float det = s1 * t2 - s2 * t1;
    if (fabs(det) < 0.0001f) {
      continue;
    }
    Vector3 sdir = zr_Vector3Scale(
        zr_Vector3Subtract(zr_Vector3Scale(e1, t2), zr_Vector3Scale(e2, t1)), 1 / det);
    Vector3 tdir = zr_Vector3Scale(
        zr_Vector3Subtract(zr_Vector3Scale(e2, s1), zr_Vector3Scale(e1, s2)), 1 / det);
    for (int k = 0; k < 3; k++) {
      int i = a[k];
      dirs[i] = zr_Vector3Add(dirs[i], sdir);
      dirs[n + i] = zr_Vector3Add(dirs[n + i], tdir);
    }
  }
  for (int i = 0; i < n; i++) {
    float *p = mesh->normals + 3 * i;
    Vector3 normal = {p[0], p[1], p[2]};
    Vector3 tangent = zr_Vector3Subtract(
        dirs[i], zr_Vector3Scale(normal, zr_Vector3DotProduct(normal, dirs[i])));
    if (zr_Vector3Length(tangent) < 0.0001f) {
      tangent = fabs(normal.z) > 0.707f ? (Vector3){1, 0, 0}
                                        : (Vector3){-normal.y, normal.x, 0};
    }
    tangent = zr_Vector3Normalize(tangent);
    result[4 * i] = tangent.x;
    result[4 * i + 1] = tangent.y;
    result[4 * i + 2] = tangent.z;
    result[4 * i + 3] =
        zr_Vector3Length(dirs[i]) >= 0.0001f &&
                zr_Vector3DotProduct(zr_Vector3CrossProduct(normal, tangent),
                                     dirs[n + i]) < 0
            ? -1
            : 1;
  }
  free(dirs);
  free(mesh->tangents);
  mesh->tangents = result;
  if (mesh->vaoId) {
    zr_update_tangents(mesh);
  }
}
