/* Mesh layout, winding and texture coordinates adapted from raylib 6.2
 * rmodels.c. CPU geometry only, without GPU upload. See RAYLIB-LICENSE. */
static inline void UnloadMesh(Mesh mesh) {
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
