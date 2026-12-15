/* C header exports share the array layout used by raylib 6.2. */
/* File formats require locale-independent decimal points and fixed precision.
 * A float has at most 39 integer digits and these exporters write up to six
 * fractional digits. Reject non-finite values instead of emitting invalid C. */
static inline int zr_decimal(char *out, float value, int places) {
  if (!isfinite(value) || fabs(value) > 3.40282347e38) {
    return -1;
  }
  double scale = places == 6 ? 1000000 : places == 4 ? 10000 : 1000;
  double whole = floor(fabs(value));
  double scaled = (fabs(value) - whole) * scale;
  int fraction = (int)floor(scaled);
  if (scaled - fraction > 0.5 || (scaled - fraction == 0.5 && fraction % 2)) {
    fraction++;
  }
  if (fraction == scale) {
    whole++;
    fraction = 0;
  }
  int n = 0;
  if (signbit(value)) {
    out[n++] = '-';
  }
  char reversed[40];
  int count = 0;
  do {
    reversed[count++] = '0' + (int)fmod(whole, 10);
    whole = floor(whole / 10);
  } while (whole > 0);
  while (count > 0) {
    out[n++] = reversed[--count];
  }
  out[n++] = '.';
  for (int i = places - 1; i >= 0; i--) {
    out[n + i] = '0' + fraction % 10;
    fraction /= 10;
  }
  return n + places;
}

static inline bool zr_export_name(const char *path, char *name) {
  const char *stem = GetFileNameWithoutExt(path);
  if (!stem || !*stem) {
    return false;
  }
  int n = 0;
  if (stem[0] >= '0' && stem[0] <= '9') {
    name[n++] = '_';
  }
  for (int i = 0; stem[i] && i < 255; i++) {
    char c = stem[i];
    if (c >= 'a' && c <= 'z') {
      c -= 'a' - 'A';
    }
    name[n++] = (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') ? c : '_';
  }
  name[n] = 0;
  return true;
}

static inline bool zr_export_code(const char *path, const void *data, int count,
                                  const Image *image, const Wave *wave) {
  if (!path || !data || count <= 0) {
    return false;
  }
  char name[257];
  if (!zr_export_name(path, name)) {
    return false;
  }
  bool floats = wave && wave->sampleSize == 32;
  int width = floats ? 52 : 6;
  if (count > (2147483647 - 4096) / width) {
    return false;
  }
  int capacity = 4096 + count * width;
  char *text = malloc(capacity);
  if (!text) {
    return false;
  }
  int pos = 0;
  if (image) {
    pos = snprintf(
        text, capacity,
        "#define %s_WIDTH    %i\n#define %s_HEIGHT   %i\n#define %s_FORMAT   %i\n\n",
        name, image->width, name, image->height, name, image->format);
  } else if (wave) {
    pos = snprintf(
        text, capacity,
        "#define %s_FRAME_COUNT      %u\n#define %s_SAMPLE_RATE      %u\n#define "
        "%s_SAMPLE_SIZE      %u\n#define %s_CHANNELS         %u\n\n",
        name, wave->frameCount, name, wave->sampleRate, name, wave->sampleSize, name,
        wave->channels);
  } else {
    pos = snprintf(text, capacity, "#define %s_DATA_SIZE     %i\n\n", name, count);
  }
  if (image || wave) {
    pos += snprintf(text + pos, capacity - pos, "static %s %s_DATA[%i] = { ",
                    floats ? "float" : "unsigned char", name, count);
  } else {
    pos += snprintf(text + pos, capacity - pos,
                    "static unsigned char %s_DATA[%s_DATA_SIZE] = { ", name, name);
  }
  const char *digits = "0123456789abcdef";
  for (int i = 0; i < count; i++) {
    if (floats) {
      int len = zr_decimal(text + pos, ((const float *)data)[i], 4);
      if (len < 0) {
        free(text);
        return false;
      }
      pos += len;
      text[pos++] = 'f';
    } else {
      unsigned char byte = ((const unsigned char *)data)[i];
      text[pos++] = '0';
      text[pos++] = 'x';
      if (byte > 15) {
        text[pos++] = digits[byte >> 4];
      }
      text[pos++] = digits[byte & 15];
    }
    if (i + 1 < count) {
      text[pos++] = ',';
      text[pos++] = (i + 1) % 20 ? ' ' : '\n';
    }
  }
  memcpy(text + pos, " };\n", 5);
  bool saved = SaveFileText(path, text);
  free(text);
  return saved;
}

static inline bool ExportDataAsCode(const unsigned char *data, int dataSize,
                                    const char *fileName) {
  return zr_export_code(fileName, data, dataSize, NULL, NULL);
}

static inline bool ExportImageAsCode(Image image, const char *fileName) {
  if (!IsImageValid(image)) {
    return false;
  }
  return zr_export_code(fileName, image.data,
                        GetPixelDataSize(image.width, image.height, image.format),
                        &image, NULL);
}

static inline bool ExportWaveAsCode(Wave wave, const char *fileName) {
  if (!IsWaveValid(wave) ||
      (wave.sampleSize != 8 && wave.sampleSize != 16 && wave.sampleSize != 32)) {
    return false;
  }
  int bytes = wave.sampleSize == 16 ? 2 : 1;
  if (wave.frameCount > 2147483647u / bytes / wave.channels) {
    return false;
  }
  return zr_export_code(fileName, wave.data, wave.frameCount * wave.channels * bytes,
                        NULL, &wave);
}

static inline bool ExportMesh(Mesh mesh, const char *path) {
  if (!path || !IsFileExtension(path, ".obj") || !zr_mesh_indices_valid(mesh) ||
      !mesh.normals || !mesh.texcoords) {
    return false;
  }
  if (mesh.vertexCount > 2147483647 / 512 ||
      mesh.triangleCount > (2147483647 - 256 - 400 * mesh.vertexCount) / 112) {
    return false;
  }
  int cap = 256 + 400 * mesh.vertexCount + 112 * mesh.triangleCount;
  char *text = malloc(cap);
  if (!text) {
    return false;
  }
  int pos =
      snprintf(text, cap, "# Vertex Count:     %i\n# Triangle Count:   %i\n\ng mesh\n",
               mesh.vertexCount, mesh.triangleCount);
  for (int attr = 0; attr < 3; attr++) {
    int components = attr == 1 ? 2 : 3;
    float *values = attr == 0   ? mesh.vertices
                    : attr == 1 ? mesh.texcoords
                                : mesh.normals;
    for (int i = 0; i < mesh.vertexCount; i++) {
      text[pos++] = 'v';
      if (attr) {
        text[pos++] = attr == 1 ? 't' : 'n';
      }
      for (int j = 0; j < components; j++) {
        text[pos++] = ' ';
        int len = zr_decimal(text + pos, values[i * components + j], attr == 2 ? 4 : 6);
        if (len < 0) {
          free(text);
          return false;
        }
        pos += len;
      }
      text[pos++] = '\n';
    }
  }
  for (int i = 0; i < mesh.triangleCount; i++) {
    text[pos++] = 'f';
    for (int k = 0; k < 3; k++) {
      int index = (mesh.indices ? mesh.indices[3 * i + k] : 3 * i + k) + 1;
      pos += snprintf(text + pos, cap - pos, " %i/%i/%i", index, index, index);
    }
    text[pos++] = '\n';
  }
  text[pos] = 0;
  bool ok = SaveFileText(path, text);
  free(text);
  return ok;
}

static inline bool ExportMeshAsCode(Mesh mesh, const char *path) {
  char name[257];
  if (!path || !zr_export_name(path, name) || !zr_mesh_indices_valid(mesh)) {
    return false;
  }
  if (mesh.vertexCount > 2147483647 / 1024 ||
      mesh.triangleCount > (2147483647 - 4096 - 800 * mesh.vertexCount) / 24) {
    return false;
  }
  int cap = 4096 + mesh.vertexCount * 800 + mesh.triangleCount * 24;
  char *text = malloc(cap);
  if (!text) {
    return false;
  }
  int pos = snprintf(
      text, cap, "#define %s_VERTEX_COUNT    %i\n#define %s_TRIANGLE_COUNT   %i\n\n",
      name, mesh.vertexCount, name, mesh.triangleCount);
  const char *labels[] = {"VERTEX",  "TEXCOORD", "TEXCOORD2", "NORMAL",
                          "TANGENT", "COLOR",    "INDEX"};
  const float *arrays[] = {mesh.vertices, mesh.texcoords, mesh.texcoords2, mesh.normals,
                           mesh.tangents};
  int widths[] = {3, 2, 2, 3, 4, 4, 3};
  for (int k = 0; k < 7; k++) {
    if ((k < 5 && !arrays[k]) || (k == 5 && !mesh.colors) ||
        (k == 6 && !mesh.indices)) {
      continue;
    }
    int n = (k == 6 ? mesh.triangleCount : mesh.vertexCount) * widths[k];
    const char *type = k == 6 ? "unsigned short" : k == 5 ? "unsigned char" : "float";
    pos += snprintf(text + pos, cap - pos, "static %s %s_%s_DATA[%i] = { ", type, name,
                    labels[k], n);
    for (int i = 0; i < n; i++) {
      if (k == 6) {
        pos += snprintf(text + pos, cap - pos, "%i", mesh.indices[i]);
      } else if (k == 5) {
        pos += snprintf(text + pos, cap - pos, "0x%x", mesh.colors[i]);
      } else {
        int len = zr_decimal(text + pos, arrays[k][i], 3);
        if (len < 0) {
          free(text);
          return false;
        }
        pos += len;
        text[pos++] = 'f';
      }
      if (i + 1 < n) {
        text[pos++] = ',';
        text[pos++] = (i + 1) % 20 ? ' ' : '\n';
      }
    }
    memcpy(text + pos, " };\n\n", 6);
    pos += 5;
  }
  bool ok = SaveFileText(path, text);
  free(text);
  return ok;
}

/* Export compressed atlas data and metrics as a self-contained font loader.
 * Each call reconstructs owned glyph images so UnloadFont is safe. */
static inline bool ExportFontAsCode(Font font, const char *path) {
  if (!path || !IsFontValid(font) || font.glyphCount > 2147483647 / 512) {
    return false;
  }
  const char *stem = TextToPascal(GetFileNameWithoutExt(path));
  char name[256];
  int len = 0;
  while (stem[len] && len < 255) {
    char c = stem[len];
    name[len] =
        (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9')
            ? c
            : '_';
    len++;
  }
  if (!len) {
    return false;
  }
  name[len] = 0;
  const char *upper = TextToUpper(name);
  Image atlas = LoadImageFromTexture(font.texture);
  if (!IsImageValid(atlas)) {
    return false;
  }
  int bytes = GetPixelDataSize(atlas.width, atlas.height, atlas.format), size = 0;
  unsigned char *packed = CompressData(atlas.data, bytes, &size);
  UnloadImage(atlas);
  int overhead = 8192 + 256 * font.glyphCount;
  if (!packed || size <= 0 || size > (2147483647 - overhead) / 6) {
    free(packed);
    return false;
  }
  int capacity = overhead + 6 * size;
  char *text = malloc(capacity);
  if (!text) {
    free(packed);
    return false;
  }
  int pos = snprintf(text, capacity,
                     "#define COMPRESSED_DATA_SIZE_FONT_%s %d\nstatic unsigned char "
                     "fontData_%s[COMPRESSED_DATA_SIZE_FONT_%s] = {\n",
                     upper, size, name, upper);
  const char *hex = "0123456789abcdef";
  for (int i = 0; i < size; i++) {
    text[pos++] = '0';
    text[pos++] = 'x';
    text[pos++] = hex[packed[i] >> 4];
    text[pos++] = hex[packed[i] & 15];
    text[pos++] = ',';
    text[pos++] = (i + 1) % 20 ? ' ' : '\n';
  }
  free(packed);
  pos +=
      snprintf(text + pos, capacity - pos,
               "\n};\nstatic Rectangle fontRecs_%s[%d] = {\n", name, font.glyphCount);
  for (int i = 0; i < font.glyphCount; i++) {
    Rectangle r = font.recs[i];
    if (!(r.x >= 0 && r.y >= 0 && r.width >= 0 && r.height >= 0 &&
          r.x + r.width <= atlas.width && r.y + r.height <= atlas.height)) {
      free(text);
      return false;
    }
    pos += snprintf(text + pos, capacity - pos, "    { %d, %d, %d , %d },\n", (int)r.x,
                    (int)r.y, (int)r.width, (int)r.height);
  }
  pos +=
      snprintf(text + pos, capacity - pos,
               "};\nstatic GlyphInfo fontGlyphs_%s[%d] = {\n", name, font.glyphCount);
  for (int i = 0; i < font.glyphCount; i++) {
    GlyphInfo g = font.glyphs[i];
    pos += snprintf(text + pos, capacity - pos, "    { %d, %d, %d, %d, { 0 }},\n",
                    g.value, g.offsetX, g.offsetY, g.advanceX);
  }
  int written = snprintf(
      text + pos, capacity - pos,
      "};\nstatic Font LoadFont_%s(void)\n{\n"
      "    Font font = { 0 };\n    font.baseSize = %d;\n    font.glyphCount = %d;\n    "
      "font.glyphPadding = %d;\n"
      "    int size = 0;\n    unsigned char *data = DecompressData(fontData_%s, "
      "COMPRESSED_DATA_SIZE_FONT_%s, &size);\n"
      "    if (!data || size != %d) { MemFree(data); return (Font){0}; }\n"
      "    Image imFont = { data, %d, %d, 1, %d };\n"
      "    font.recs = MemAlloc(sizeof(fontRecs_%s));\n    font.glyphs = "
      "MemAlloc(sizeof(fontGlyphs_%s));\n"
      "    if (!font.recs || !font.glyphs) { MemFree(font.recs); MemFree(font.glyphs); "
      "UnloadImage(imFont); return (Font){0}; }\n"
      "    font.texture = LoadTextureFromImage(imFont);\n"
      "    if (!font.texture.id) { MemFree(font.recs); MemFree(font.glyphs); "
      "UnloadImage(imFont); return (Font){0}; }\n    for (int i = 0; i < "
      "font.glyphCount; i++) {\n"
      "        font.recs[i] = fontRecs_%s[i];\n        font.glyphs[i] = "
      "fontGlyphs_%s[i];\n"
      "        font.glyphs[i].image = ImageFromImage(imFont, font.recs[i]);\n        "
      "if (font.recs[i].width > 0 && font.recs[i].height > 0 && "
      "!font.glyphs[i].image.data) {\n            font.glyphCount = i; "
      "UnloadFont(font); UnloadImage(imFont); return (Font){0};\n        }\n    }\n"
      "    UnloadImage(imFont);\n    return font;\n}\n",
      name, font.baseSize, font.glyphCount, font.glyphPadding, name, upper, bytes,
      atlas.width, atlas.height, atlas.format, name, name, name, name);
  bool saved = written >= 0 && written < capacity - pos && SaveFileText(path, text);
  free(text);
  return saved;
}
