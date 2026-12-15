/* Face order and atlas layout adapted from raylib 6.2 rmodels.c.
 * See RAYLIB-LICENSE. Black cells have inward-facing ceilings and floors. */
static inline Mesh GenMeshCubicmap(Image cubicmap, Vector3 cubeSize) {
  int w = cubicmap.width, h = cubicmap.height;
  if (w <= 0 || h <= 0 || w > 2147483647 / 432 / h) {
    return (Mesh){0};
  }
  Color *pixels = LoadImageColors(cubicmap);
  if (!pixels) {
    return (Mesh){0};
  }
  const int corners[][6] = {{0, 1, 2, 0, 2, 3}, {5, 7, 6, 5, 4, 7}, {1, 6, 2, 2, 6, 7},
                            {0, 4, 5, 0, 3, 4}, {2, 7, 3, 3, 7, 4}, {0, 6, 1, 0, 5, 6},
                            {0, 2, 1, 0, 3, 2}, {5, 6, 7, 5, 7, 4}};
  const int uv[][6] = {{0, 2, 3, 0, 3, 1}, {1, 2, 3, 1, 0, 2}, {0, 2, 1, 1, 2, 3},
                       {1, 2, 3, 1, 0, 2}, {0, 2, 1, 1, 2, 3}, {0, 3, 1, 0, 2, 3},
                       {0, 3, 2, 0, 1, 3}, {1, 3, 2, 1, 2, 0}};
  const Vector3 normals[] = {{0, 1, 0}, {0, -1, 0}, {0, 0, 1},  {0, 0, -1},
                             {1, 0, 0}, {-1, 0, 0}, {0, -1, 0}, {0, 1, 0}};
  Mesh mesh = {0};
  int out = 0;
  for (int pass = 0; pass < 2; pass++) {
    if (pass) {
      if (!out) {
        break;
      }
      mesh = zr_mesh(out, out / 3, false);
      if (!mesh.vertices) {
        break;
      }
      out = 0;
    }
    for (int z = 0; z < h; z++) {
      for (int x = 0; x < w; x++) {
        int i = z * w + x;
        bool white = ColorIsEqual(pixels[i], WHITE);
        if (!white && !ColorIsEqual(pixels[i], BLACK)) {
          continue;
        }
        float l = (x - 0.5f) * cubeSize.x, r = (x + 0.5f) * cubeSize.x, y = cubeSize.y,
              a = (z - 0.5f) * cubeSize.z, b = (z + 0.5f) * cubeSize.z;
        Vector3 vertices[] = {{l, y, a}, {l, y, b}, {r, y, b}, {r, y, a},
                              {r, 0, a}, {l, 0, a}, {l, 0, b}, {r, 0, b}};
        for (int f = white ? 0 : 6; f < (white ? 6 : 8); f++) {
          if ((f == 2 && z + 1 < h && !ColorIsEqual(pixels[i + w], BLACK)) ||
              (f == 3 && z && !ColorIsEqual(pixels[i - w], BLACK)) ||
              (f == 4 && x + 1 < w && !ColorIsEqual(pixels[i + 1], BLACK)) ||
              (f == 5 && x && !ColorIsEqual(pixels[i - 1], BLACK))) {
            continue;
          }
          if (!pass) {
            out += 6;
            continue;
          }
          for (int j = 0; j < 6; j++) {
            memcpy(mesh.vertices + 3 * out, vertices + corners[f][j], sizeof(Vector3));
            memcpy(mesh.normals + 3 * out, &normals[f], sizeof(Vector3));
            mesh.texcoords[2 * out] = ((f & 1) + (uv[f][j] & 1)) * 0.5f;
            mesh.texcoords[2 * out + 1] = ((f < 2 || f >= 6) + (uv[f][j] >> 1)) * 0.5f;
            out++;
          }
        }
      }
    }
  }
  UnloadImageColors(pixels);
  if (mesh.vertices) {
    UploadMesh(&mesh, false);
  }
  return mesh;
}
