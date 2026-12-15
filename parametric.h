/* Surface equations and triangle order adapted from par_shapes by Philip
 * Rideout and raylib 6.2. See PAR-SHAPES-LICENSE and RAYLIB-LICENSE. */
enum { ZR_SPHERE, ZR_HEMISPHERE, ZR_CYLINDER, ZR_CONE, ZR_TORUS, ZR_KNOT };

static inline Vector3 zr_surface_point(int kind, float u, float v, float radius,
                                       float size) {
  float angle = v * 2 * PI;
  if (kind == ZR_SPHERE || kind == ZR_HEMISPHERE) {
    if (kind == ZR_HEMISPHERE) {
      angle *= 0.5f;
    }
    float r = radius * sin(u * PI);
    return (Vector3){r * cos(angle), r * sin(angle), radius * cos(u * PI)};
  }
  if (kind == ZR_CYLINDER) {
    return (Vector3){radius * sin(angle), u * size, -radius * cos(angle)};
  }
  if (kind == ZR_CONE) {
    return (Vector3){-radius * (1 - u) * cos(angle), u * size,
                     -radius * (1 - u) * sin(angle)};
  }
  if (kind == ZR_TORUS) {
    float r = (1 + radius * cos(angle)) * size * 0.5f;
    return (Vector3){r * cos(u * 2 * PI), r * sin(u * 2 * PI),
                     radius * sin(angle) * size * 0.5f};
  }
  float t = (1 - u) * 4 * PI, r = 0.5f + 0.3f * cos(1.5f * t),
        dr = -0.45f * sin(1.5f * t);
  Vector3 center = {r * cos(t), r * sin(t), 0.5f * sin(1.5f * t)};
  Vector3 tangent = zr_Vector3Normalize(
      (Vector3){dr * cos(t) - center.y, dr * sin(t) + center.x, 0.75f * cos(1.5f * t)});
  Vector3 n = zr_Vector3Normalize((Vector3){tangent.y, -tangent.x, 0});
  Vector3 b = zr_Vector3CrossProduct(tangent, n);
  Vector3 radial =
      zr_Vector3Add(zr_Vector3Scale(n, cos(angle)), zr_Vector3Scale(b, sin(angle)));
  return zr_Vector3Scale(zr_Vector3Add(center, zr_Vector3Scale(radial, 0.1f * radius)),
                         size);
}

/* Weld normals across the two sides of a seam while keeping separate UVs. */
static inline int zr_surface_weld(int kind, int index, int slices, int stacks) {
  int row = index / (slices + 1), col = index % (slices + 1);
  if (kind >= ZR_TORUS && row == stacks) {
    row = 0;
  }
  if (kind != ZR_HEMISPHERE && col == slices) {
    col = 0;
  }
  if ((kind <= ZR_HEMISPHERE && (!row || row == stacks)) ||
      (kind == ZR_CONE && row == stacks)) {
    col = 0;
  }
  return row * (slices + 1) + col;
}

static inline Mesh zr_surface_mesh(int kind, float radius, float size, int slices,
                                   int stacks) {
  if (slices < 3 || stacks < 3 || stacks > 2147483647 / 96 ||
      slices > 2147483647 / 96 / (stacks + 1)) {
    return (Mesh){0};
  }
  int caps = kind == ZR_CYLINDER ? 2 : kind == ZR_CONE ? 1 : 0;
  int faces = slices * (2 * stacks + caps), stride = slices + 1,
      total = stride * (stacks + 1);
  Mesh mesh = zr_mesh(faces * 3, faces, false);
  if (!mesh.vertices) {
    return mesh;
  }
  Vector3 *points = calloc(total, sizeof(Vector3)),
          *normals = calloc(total, sizeof(Vector3));
  if (!points || !normals) {
    free(points);
    free(normals);
    UnloadMesh(mesh);
    return (Mesh){0};
  }
  for (int i = 0; i < total; i++) {
    points[i] = zr_surface_point(kind, (float)(i / stride) / stacks,
                                 (float)(i % stride) / slices, radius, size);
  }
  int offsets[] = {stride, 1, 0, stride, stride + 1, 1};
  int out = 0;
  for (int pass = 0; pass < 2; pass++) {
    for (int y = 0; y < stacks; y++) {
      for (int x = 0; x < slices; x++) {
        int base = y * stride + x;
        for (int f = 0; f < 6; f += 3) {
          Vector3 a = points[base + offsets[f]], b = points[base + offsets[f + 1]],
                  c = points[base + offsets[f + 2]];
          Vector3 cross = zr_Vector3CrossProduct(zr_Vector3Subtract(b, a),
                                                 zr_Vector3Subtract(c, a));
          for (int j = 0; j < 3; j++) {
            int i = base + offsets[f + j], k = zr_surface_weld(kind, i, slices, stacks);
            if (!pass) {
              normals[k] = zr_Vector3Add(normals[k], cross);
            } else {
              Vector3 n = zr_Vector3Normalize(normals[k]);
              memcpy(mesh.vertices + out * 3, points + i, sizeof(Vector3));
              memcpy(mesh.normals + out * 3, &n, sizeof(Vector3));
              mesh.texcoords[out * 2] = (float)(i / stride) / stacks;
              mesh.texcoords[out * 2 + 1] = (float)(i % stride) / slices;
              out++;
            }
          }
        }
      }
    }
  }
  free(points);
  free(normals);
  for (int cap = caps; cap > 0; cap--) {
    bool top = cap == 2;
    for (int i = 0; i < slices; i++) {
      for (int j = 0; j < 3; j++) {
        float t = (i + j - 1) * 2 * PI / slices, r = j ? radius : 0;
        Vector3 p = {-r * cos(t), top ? size : 0, -r * sin(t)};
        if (kind == ZR_CYLINDER) {
          p = (Vector3){(top ? -1 : 1) * r * sin(t), top ? size : 0, -r * cos(t)};
        }
        memcpy(mesh.vertices + 3 * out, &p, sizeof(Vector3));
        mesh.normals[3 * out + 1] = top ? 1 : -1;
        mesh.texcoords[2 * out] = mesh.texcoords[2 * out + 1] = top ? 0 : 0.95f;
        out++;
      }
    }
  }
  UploadMesh(&mesh, false);
  return mesh;
}

static inline Mesh GenMeshSphere(float radius, int rings, int slices) {
  return zr_surface_mesh(ZR_SPHERE, radius, 0, slices, rings);
}

static inline Mesh GenMeshHemiSphere(float radius, int rings, int slices) {
  return zr_surface_mesh(ZR_HEMISPHERE, radius < 0 ? 0 : radius, 0, slices, rings);
}

static inline Mesh GenMeshCylinder(float radius, float height, int slices) {
  return zr_surface_mesh(ZR_CYLINDER, radius, height, slices, 8);
}

static inline Mesh GenMeshCone(float radius, float height, int slices) {
  return zr_surface_mesh(ZR_CONE, radius, height, slices, 8);
}

static inline Mesh GenMeshTorus(float radius, float size, int radSeg, int sides) {
  return zr_surface_mesh(ZR_TORUS, zr_clamp(radius, 0.1f, 1), size, radSeg, sides);
}

static inline Mesh GenMeshKnot(float radius, float size, int radSeg, int sides) {
  return zr_surface_mesh(ZR_KNOT, zr_clamp(radius, 0.5f, 3), size, radSeg, sides);
}
