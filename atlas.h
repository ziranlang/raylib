#include "../raster/truetype.h"

/* Atlas sizing, padding and bottom-right white patch follow raylib 6.2 rtext.c.
 * The skyline is represented by a height for every column. */
static inline void UnloadFontData(GlyphInfo *glyphs, int count) {
  if (!glyphs) {
    return;
  }
  for (int i = 0; i < count; i++) {
    UnloadImage(glyphs[i].image);
  }
  free(glyphs);
}

typedef struct zr_glyph_box {
  int index, w, h;
} zr_glyph_box;

static inline int zr_glyph_order(const void *left, const void *right) {
  const zr_glyph_box *a = left, *b = right;
  if (a->h != b->h) {
    return b->h - a->h;
  }
  if (a->w != b->w) {
    return b->w - a->w;
  }
  return a->index - b->index;
}

static inline bool zr_pack_glyphs(const GlyphInfo *glyphs, Rectangle *recs, int count,
                                  int pad, int width, int height) {
  int *sky = calloc(width, sizeof(int));
  zr_glyph_box *boxes = malloc(count * sizeof(zr_glyph_box));
  if (!sky || !boxes) {
    free(sky);
    free(boxes);
    return false;
  }
  for (int i = 0; i < count; i++) {
    boxes[i] = (zr_glyph_box){i, glyphs[i].image.width + 2 * pad,
                              glyphs[i].image.height + 2 * pad};
  }
  qsort(boxes, count, sizeof(zr_glyph_box), zr_glyph_order);
  int align = (width + count - 1) / count;
  for (int i = 0; i < count; i++) {
    zr_glyph_box box = boxes[i];
    int span = (box.w + align - 1) / align * align;
    int bestX = -1, bestY = height + 1;
    for (int x = 0; x <= width - span; x++) {
      if (x && sky[x] == sky[x - 1]) {
        continue;
      }
      int y = 0;
      for (int j = 0; j < span; j++) {
        if (sky[x + j] > y) {
          y = sky[x + j];
        }
      }
      if (y < bestY && y <= height - box.h) {
        bestX = x;
        bestY = y;
      }
    }
    if (bestX < 0) {
      recs[box.index] = (Rectangle){-1, -1, 0, 0};
      continue;
    }
    for (int j = 0; j < box.w; j++) {
      sky[bestX + j] = bestY + box.h;
    }
    recs[box.index] =
        (Rectangle){bestX + pad, bestY + pad, box.w - 2 * pad, box.h - 2 * pad};
  }
  free(sky);
  free(boxes);
  return true;
}

static inline Image GenImageFontAtlas(const GlyphInfo *glyphs, Rectangle **glyphRecs,
                                      int count, int fontSize, int pad, int method) {
  if (!glyphRecs) {
    return (Image){0};
  }
  *glyphRecs = NULL;
  if (!glyphs || fontSize <= 0 || pad < 0 || pad > 16384 || fontSize > 32768 ||
      (method != 0 && method != 1)) {
    return (Image){0};
  }
  if (count <= 0) {
    count = 95;
  }
  if (count > 2147483647 / (int)sizeof(Rectangle)) {
    return (Image){0};
  }
  int line = fontSize + 2 * pad;
  double total = 0;
  for (int i = 0; i < count; i++) {
    Image im = glyphs[i].image;
    if (im.width < 0 || im.height < 0 || im.width > 32768 || im.height > 32768 ||
        (im.width && im.height && !im.data)) {
      return (Image){0};
    }
    total += im.width + 2 * pad;
  }
  float area = (float)total * line * 1.2f;
  if (area <= 0 || area > 1073741823.0) {
    return (Image){0};
  }
  int w = 1;
  while (w * w < area) {
    w *= 2;
  }
  int h = area < w * w / 2 ? w / 2 : w;
  Rectangle *recs = calloc(count, sizeof(Rectangle));
  if (!recs) {
    return (Image){0};
  }
  if (method == 1) {
    if (!zr_pack_glyphs(glyphs, recs, count, pad, w, h)) {
      free(recs);
      return (Image){0};
    }
  } else {
    int x = pad, y = pad;
    for (int i = 0; i < count; i++) {
      Image im = glyphs[i].image;
      if (x >= w - im.width - 2 * pad) {
        x = pad;
        y += line;
        if (y > h - fontSize - pad) {
          if (h > 2147483647 / 4 / w) {
            free(recs);
            return (Image){0};
          }
          h *= 2;
        }
      }
      recs[i] = (Rectangle){x, y, im.width, im.height};
      x += im.width + 2 * pad;
    }
  }
  int size = GetPixelDataSize(w, h, PIXELFORMAT_UNCOMPRESSED_GRAY_ALPHA);
  unsigned char *data = size ? malloc(size) : NULL;
  if (!data) {
    free(recs);
    return (Image){0};
  }
  for (int p = 0; p < size; p += 2) {
    data[p] = 255;
    data[p + 1] = 0;
  }
  for (int i = 0; i < count; i++) {
    int x = recs[i].x, y = recs[i].y;
    if (x < 0) {
      continue;
    }
    Image im = glyphs[i].image;
    const unsigned char *mask = im.data;
    for (int row = 0; row < im.height && row < h - y; row++) {
      for (int col = 0; col < im.width && col < w - x; col++) {
        data[2 * ((row + y) * w + x + col) + 1] = mask[row * im.width + col];
      }
    }
  }
  if (w >= 3 && h >= 3) {
    for (int y = h - 3; y < h; y++) {
      for (int x = w - 3; x < w; x++) {
        data[2 * (y * w + x) + 1] = 255;
      }
    }
  }
  *glyphRecs = recs;
  return (Image){data, w, h, 1, PIXELFORMAT_UNCOMPRESSED_GRAY_ALPHA};
}

typedef enum { FONT_DEFAULT, FONT_BITMAP, FONT_SDF } FontType;

static inline bool zr_font_space(int cp) {
  return cp == 32 || cp == 160 || cp == 0x1680 || (cp >= 0x2000 && cp <= 0x200a) ||
         cp == 0x202f || cp == 0x205f || cp == 0x3000;
}

static inline GlyphInfo *LoadFontData(const unsigned char *data, int length, int size,
                                      const int *codes, int count, int type,
                                      int *glyphCount) {
  if (!glyphCount) {
    return NULL;
  }
  *glyphCount = 0;
  ZrTtFace face = {0};
  if (size < 1 || size > 32768 || type < FONT_DEFAULT || type > FONT_SDF ||
      !zr_tt_open(&face, data, length)) {
    return NULL;
  }
  if (count <= 0) {
    count = 95;
  }
  if (count > 2147483647 / (int)sizeof(GlyphInfo)) {
    return NULL;
  }
  float scale = (float)size / (face.ascent - face.descent);
  GlyphInfo *glyphs = calloc(count, sizeof(GlyphInfo));
  if (!glyphs) {
    return NULL;
  }
  int used = 0;
  for (int i = 0; i < count; i++) {
    int cp = codes ? codes[i] : 32 + i;
    int index = zr_tt_index(&face, cp);
    if (!index) {
      continue;
    }
    ZrTtMask mask = {0};
    if (!zr_tt_mask(&face, index, scale, type == FONT_SDF ? 4 : 0, 128,
                    type == FONT_SDF ? 64 : 0, &mask)) {
      UnloadFontData(glyphs, used);
      return NULL;
    }
    GlyphInfo *g = &glyphs[used++];
    g->value = cp;
    if (zr_font_space(cp)) {
      free(mask.pixels);
      mask.pixels = NULL;
      mask.width = mask.advance;
      mask.height = size;
      if (mask.width > 0) {
        int bytes =
            GetPixelDataSize(mask.width, size, PIXELFORMAT_UNCOMPRESSED_GRAYSCALE);
        mask.pixels = bytes ? calloc(bytes, 1) : NULL;
        if (!mask.pixels) {
          UnloadFontData(glyphs, used);
          return NULL;
        }
      }
    } else if (mask.pixels) {
      g->offsetX = mask.x;
      g->offsetY = mask.y + (int)(face.ascent * scale);
      if (type == FONT_BITMAP) {
        for (int j = 0; j < mask.width * mask.height; j++) {
          mask.pixels[j] = mask.pixels[j] < 80 ? 0 : 255;
        }
      }
    } else {
      continue;
    }
    g->advanceX = mask.advance;
    g->image = (Image){mask.pixels, mask.width, mask.height, 1,
                       PIXELFORMAT_UNCOMPRESSED_GRAYSCALE};
  }
  if (!used) {
    free(glyphs);
    return NULL;
  }
  *glyphCount = used;
  return glyphs;
}

static inline Font LoadFontFromMemory(const char *type, const unsigned char *data,
                                      int length, int size, const int *codes,
                                      int count) {
  if (!type || (!TextIsEqual(TextToLower(type), ".ttf") &&
                !TextIsEqual(TextToLower(type), ".otf"))) {
    return (Font){0};
  }
  Font font = {0};
  font.baseSize = size;
  font.glyphPadding = 4;
  font.glyphs =
      LoadFontData(data, length, size, codes, count, FONT_DEFAULT, &font.glyphCount);
  if (!font.glyphs) {
    return (Font){0};
  }
  Image atlas = GenImageFontAtlas(font.glyphs, &font.recs, font.glyphCount, size,
                                  font.glyphPadding, 0);
  if (!atlas.data) {
    UnloadFontData(font.glyphs, font.glyphCount);
    return (Font){0};
  }
  font.texture = LoadTextureFromImage(atlas);
  bool ok = font.texture.id != 0;
  for (int i = 0; ok && i < font.glyphCount; i++) {
    UnloadImage(font.glyphs[i].image);
    font.glyphs[i].image = ImageFromImage(atlas, font.recs[i]);
    if (font.recs[i].width > 0 && font.recs[i].height > 0 &&
        !font.glyphs[i].image.data) {
      ok = false;
    }
  }
  UnloadImage(atlas);
  if (!ok) {
    UnloadFontData(font.glyphs, font.glyphCount);
    UnloadTexture(font.texture);
    free(font.recs);
    return (Font){0};
  }
  return font;
}

static inline Font LoadFontEx(const char *fileName, int size, const int *codes,
                              int count) {
  int length = 0;
  unsigned char *bytes = LoadFileData(fileName, &length);
  if (!bytes) {
    return (Font){0};
  }
  Font font =
      LoadFontFromMemory(GetFileExtension(fileName), bytes, length, size, codes, count);
  UnloadFileData(bytes);
  return font;
}
