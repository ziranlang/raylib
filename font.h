/* The built-in Latin-1 font and glyph widths from raylib 6.2 rtext.c,
 * adapted to a software RGBA atlas. See RAYLIB-LICENSE. */
static const unsigned int zr_default_bits[512] = {
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00200020, 0x0001b000, 0x00000000,
    0x00000000, 0x8ef92520, 0x00020a00, 0x7dbe8000, 0x1f7df45f, 0x4a2bf2a0, 0x0852091e,
    0x41224000, 0x10041450, 0x2e292020, 0x08220812, 0x41222000, 0x10041450, 0x10f92020,
    0x3efa084c, 0x7d22103c, 0x107df7de, 0xe8a12020, 0x08220832, 0x05220800, 0x10450410,
    0xa4a3f000, 0x08520832, 0x05220400, 0x10450410, 0xe2f92020, 0x0002085e, 0x7d3e0281,
    0x107df41f, 0x00200000, 0x8001b000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0xc0000fbe, 0xfbf7e00f, 0x5fbf7e7d, 0x0050bee8,
    0x440808a2, 0x0a142fe8, 0x50810285, 0x0050a048, 0x49e428a2, 0x0a142828, 0x40810284,
    0x0048a048, 0x10020fbe, 0x09f7ebaf, 0xd89f3e84, 0x0047a04f, 0x09e48822, 0x0a142aa1,
    0x50810284, 0x0048a048, 0x04082822, 0x0a142fa0, 0x50810285, 0x0050a248, 0x00008fbe,
    0xfbf42021, 0x5f817e7d, 0x07d09ce8, 0x00008000, 0x00000fe0, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x000c0180, 0xdfbf4282, 0x0bfbf7ef,
    0x42850505, 0x004804bf, 0x50a142c6, 0x08401428, 0x42852505, 0x00a808a0, 0x50a146aa,
    0x08401428, 0x42852505, 0x00081090, 0x5fa14a92, 0x0843f7e8, 0x7e792505, 0x00082088,
    0x40a15282, 0x08420128, 0x40852489, 0x00084084, 0x40a16282, 0x0842022a, 0x40852451,
    0x00088082, 0xc0bf4282, 0xf843f42f, 0x7e85fc21, 0x3e0900bf, 0x00000000, 0x00000004,
    0x00000000, 0x000c0180, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x04000402, 0x41482000, 0x00000000, 0x00000800, 0x04000404, 0x4100203c, 0x00000000,
    0x00000800, 0xf7df7df0, 0x514bef85, 0xbefbefbe, 0x04513bef, 0x14414500, 0x494a2885,
    0xa28a28aa, 0x04510820, 0xf44145f0, 0x474a289d, 0xa28a28aa, 0x04510be0, 0x14414510,
    0x494a2884, 0xa28a28aa, 0x02910a00, 0xf7df7df0, 0xd14a2f85, 0xbefbe8aa, 0x011f7be0,
    0x00000000, 0x00400804, 0x20080000, 0x00000000, 0x00000000, 0x00600f84, 0x20080000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0xac000000, 0x00000f01,
    0x00000000, 0x00000000, 0x24000000, 0x00000f01, 0x00000000, 0x06000000, 0x24000000,
    0x00000f01, 0x00000000, 0x09108000, 0x24fa28a2, 0x00000f01, 0x00000000, 0x013e0000,
    0x2242252a, 0x00000f52, 0x00000000, 0x038a8000, 0x2422222a, 0x00000f29, 0x00000000,
    0x010a8000, 0x2412252a, 0x00000f01, 0x00000000, 0x010a8000, 0x24fbe8be, 0x00000f01,
    0x00000000, 0x0ebe8000, 0xac020000, 0x00000f01, 0x00000000, 0x00048000, 0x0003e000,
    0x00000f00, 0x00000000, 0x00008000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000038, 0x8443b80e, 0x00203a03, 0x02bea080, 0xf0000020, 0xc452208a,
    0x04202b02, 0xf8029122, 0x07f0003b, 0xe44b388e, 0x02203a02, 0x081e8a1c, 0x0411e92a,
    0xf4420be0, 0x01248202, 0xe8140414, 0x05d104ba, 0xe7c3b880, 0x00893a0a, 0x283c0e1c,
    0x04500902, 0xc4400080, 0x00448002, 0xe8208422, 0x04500002, 0x80400000, 0x05200002,
    0x083e8e00, 0x04100002, 0x804003e0, 0x07000042, 0xf8008400, 0x07f00003, 0x80400000,
    0x04000022, 0x00000000, 0x00000000, 0x80400000, 0x04000002, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00800702, 0x1848a0c2, 0x84010000, 0x02920921, 0x01042642,
    0x00005121, 0x42023f7f, 0x00291002, 0xefc01422, 0x7efdfbf7, 0xefdfa109, 0x03bbbbf7,
    0x28440f12, 0x42850a14, 0x20408109, 0x01111010, 0x28440408, 0x42850a14, 0x2040817f,
    0x01111010, 0xefc78204, 0x7efdfbf7, 0xe7cf8109, 0x011111f3, 0x2850a932, 0x42850a14,
    0x2040a109, 0x01111010, 0x2850b840, 0x42850a14, 0xefdfbf79, 0x03bbbbf7, 0x001fa020,
    0x00000000, 0x00001000, 0x00000000, 0x00002070, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x08022800, 0x00012283, 0x02430802,
    0x01010001, 0x8404147c, 0x20000144, 0x80048404, 0x00823f08, 0xdfbf4284, 0x7e03f7ef,
    0x142850a1, 0x0000210a, 0x50a14684, 0x528a1428, 0x142850a1, 0x03efa17a, 0x50a14a9e,
    0x52521428, 0x142850a1, 0x02081f4a, 0x50a15284, 0x4a221428, 0xf42850a1, 0x03efa14b,
    0x50a16284, 0x4a521428, 0x042850a1, 0x0228a17a, 0xdfbf427c, 0x7e8bf7ef, 0xf7efdfbf,
    0x03efbd0b, 0x00000000, 0x04000000, 0x00000000, 0x00000008, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00200508,
    0x00840400, 0x11458122, 0x00014210, 0x00514294, 0x51420800, 0x20a22a94, 0x0050a508,
    0x00200000, 0x00000000, 0x00050000, 0x08000000, 0xfefbefbe, 0xfbefbefb, 0xfbeb9114,
    0x00fbefbe, 0x20820820, 0x8a28a20a, 0x8a289114, 0x3e8a28a2, 0xfefbefbe, 0xfbefbe0b,
    0x8a289114, 0x008a28a2, 0x228a28a2, 0x08208208, 0x8a289114, 0x088a28a2, 0xfefbefbe,
    0xfbefbefb, 0xfa2f9114, 0x00fbefbe, 0x00000000, 0x00000040, 0x00000000, 0x00000000,
    0x00000000, 0x00000020, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00210100, 0x00000004, 0x00000000, 0x00000000, 0x14508200, 0x00001402,
    0x00000000, 0x00000000, 0x00000010, 0x00000020, 0x00000000, 0x00000000, 0xa28a28be,
    0x00002228, 0x00000000, 0x00000000, 0xa28a28aa, 0x000022e8, 0x00000000, 0x00000000,
    0xa28a28aa, 0x000022a8, 0x00000000, 0x00000000, 0xa28a28aa, 0x000022e8, 0x00000000,
    0x00000000, 0xbefbefbe, 0x00003e2f, 0x00000000, 0x00000000, 0x00000004, 0x00002028,
    0x00000000, 0x00000000, 0x80000000, 0x00003e0f, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000, 0x00000000,
    0x00000000};
static const int zr_default_widths[224] = {
    3, 1, 4, 6, 5, 7, 6, 2, 3, 3, 5, 5, 2, 4, 1, 7, 5, 2, 5, 5, 5, 5, 5, 5, 5, 5, 1, 1,
    3, 4, 3, 6, 7, 6, 6, 6, 6, 6, 6, 6, 6, 3, 5, 6, 5, 7, 6, 6, 6, 6, 6, 6, 7, 6, 7, 7,
    6, 6, 6, 2, 7, 2, 3, 5, 2, 5, 5, 5, 5, 5, 4, 5, 5, 1, 2, 5, 2, 5, 5, 5, 5, 5, 5, 5,
    4, 5, 5, 5, 5, 5, 5, 3, 1, 3, 4, 4, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 5, 5, 5, 7, 1, 5, 3, 7, 3, 5,
    4, 1, 7, 4, 3, 5, 3, 3, 2, 5, 6, 1, 2, 2, 3, 5, 6, 6, 6, 6, 6, 6, 6, 6, 6, 6, 7, 6,
    6, 6, 6, 6, 3, 3, 3, 3, 7, 6, 6, 6, 6, 6, 6, 5, 6, 6, 6, 6, 6, 6, 4, 6, 5, 5, 5, 5,
    5, 5, 9, 5, 5, 5, 5, 5, 2, 2, 3, 3, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 3, 5};

static Font zr_default_font;

static inline void zr_free_font(Font font) {
  UnloadFontData(font.glyphs, font.glyphCount);
  UnloadTexture(font.texture);
  free(font.recs);
}

static inline void zr_close_default_font(void) {
  zr_free_font(zr_default_font);
  zr_default_font = (Font){0};
}

static inline Font zr_load_default_font(void) {
  if (zr_default_font.glyphs) {
    return zr_default_font;
  }
  Image atlas = GenImageColor(128, 128, WHITE);
  Color *pixels = zr_pixels(atlas);
  if (!pixels) {
    return (Font){0};
  }
  for (int i = 0; i < 128 * 128; i++) {
    pixels[i].a = (zr_default_bits[i / 32] & (1u << (i % 32))) ? 255 : 0;
  }
  Font font = {0};
  font.baseSize = 10;
  font.glyphCount = 224;
  font.glyphs = calloc(font.glyphCount, sizeof(GlyphInfo));
  font.recs = calloc(font.glyphCount, sizeof(Rectangle));
  font.texture = LoadTextureFromImage(atlas);
  if (!font.glyphs || !font.recs || !font.texture.id) {
    UnloadImage(atlas);
    zr_free_font(font);
    return (Font){0};
  }
  int x = 1, y = 1;
  for (int i = 0; i < font.glyphCount; i++) {
    int width = zr_default_widths[i];
    if (x + width + 1 >= 128) {
      x = 1;
      y += 11;
    }
    font.recs[i] = (Rectangle){x, y, width, 10};
    font.glyphs[i].value = 32 + i;
    font.glyphs[i].image = ImageFromImage(atlas, font.recs[i]);
    x += width + 1;
  }
  UnloadImage(atlas);
  zr_default_font = font;
  return font;
}

static inline Font GetFontDefault(void) {
  if (!IsWindowReady() && !zr_default_font.glyphs) {
    return (Font){0};
  }
  return zr_load_default_font();
}

static inline void UnloadFont(Font font) {
  if (font.texture.id != zr_default_font.texture.id) {
    zr_free_font(font);
  }
}

static inline int MeasureText(const char *text, int fontSize) {
  Font font = GetFontDefault();
  if (!font.texture.id) {
    return 0;
  }
  if (fontSize < 10) {
    fontSize = 10;
  }
  return (int)MeasureTextEx(font, text, fontSize, fontSize / 10).x;
}

static inline void DrawText(const char *text, int x, int y, int fontSize, Color tint) {
  Font font = GetFontDefault();
  if (!font.texture.id) {
    return;
  }
  if (fontSize < 10) {
    fontSize = 10;
  }
  DrawTextEx(font, text, (Vector2){x, y}, fontSize, fontSize / 10, tint);
}

static inline Image ImageTextEx(Font font, const char *text, float fontSize,
                                float spacing, Color tint) {
  Image imText = {0};
  if (!text || !IsFontValid(font) || fontSize <= 0) {
    return imText;
  }
  int textLength = (int)strlen(text);
  int textOffsetX = 0;
  int textOffsetY = 0;
  Vector2 imSize = MeasureTextEx(font, text, (float)font.baseSize, spacing);
  Vector2 textSize = imSize;
  if (fontSize != font.baseSize) {
    textSize = MeasureTextEx(font, text, fontSize, spacing);
  }
  imText = GenImageColor((int)imSize.x, (int)imSize.y, BLANK);
  for (int i = 0; i < textLength;) {
    int codepointByteCount = 0;
    int codepoint = GetCodepointNext(&text[i], &codepointByteCount);
    int index = GetGlyphIndex(font, codepoint);
    if (codepoint == '\n') {
      textOffsetY += (font.baseSize + font.baseSize / 2);
      textOffsetX = 0;
    } else {
      if ((codepoint != ' ') && (codepoint != '\t')) {
        Rectangle rec = {(float)(textOffsetX + font.glyphs[index].offsetX),
                         (float)(textOffsetY + font.glyphs[index].offsetY),
                         font.recs[index].width, font.recs[index].height};
        ImageDrawImagePro(&imText, font.glyphs[index].image,
                          (Rectangle){0, 0, (float)font.glyphs[index].image.width,
                                      (float)font.glyphs[index].image.height},
                          rec, (Vector2){0}, 0.0f, tint);
      }
      if (font.glyphs[index].advanceX == 0) {
        textOffsetX += (int)(font.recs[index].width + spacing);
      } else {
        textOffsetX += font.glyphs[index].advanceX + (int)spacing;
      }
    }
    i += codepointByteCount;
  }
  if (imSize.y > 0 && textSize.y != imSize.y) {
    float scaleFactor = textSize.y / imSize.y;
    if (font.texture.id == GetFontDefault().texture.id) {
      ImageResizeNN(&imText, (int)(imSize.x * scaleFactor),
                    (int)(imSize.y * scaleFactor));
    } else {
      ImageResize(&imText, (int)(imSize.x * scaleFactor),
                  (int)(imSize.y * scaleFactor));
    }
  }
  return imText;
}

static inline Image ImageText(const char *text, int fontSize, Color color) {
  Image imText = {0};
  int defaultFontSize = 10;
  if (fontSize < defaultFontSize) {
    fontSize = defaultFontSize;
  }
  int spacing = fontSize / defaultFontSize;
  imText = ImageTextEx(GetFontDefault(), text, (float)fontSize, (float)spacing, color);
  return imText;
}

static inline void ImageDrawTextPro(Image *dst, Font font, const char *text,
                                    Vector2 position, Vector2 origin, float rotation,
                                    float fontSize, float spacing, Color tint) {
  if (!dst || !IsImageValid(*dst) || !text || !*text) {
    return;
  }
  Image imText = ImageTextEx(font, text, fontSize, spacing, tint);
  Rectangle srcRec = {0.0f, 0.0f, (float)imText.width, (float)imText.height};
  Rectangle dstRec = {position.x, position.y, (float)imText.width,
                      (float)imText.height};
  if (rotation == 0) {
    dstRec.x -= origin.x;
    dstRec.y -= origin.y;
    ImageDrawImagePro(dst, imText, srcRec, dstRec, (Vector2){0}, 0, WHITE);
  } else {
    float c = cos(rotation * DEG2RAD), s = sin(rotation * DEG2RAD);
    Vector2 corner = {position.x - origin.x * c + origin.y * s,
                      position.y - origin.x * s - origin.y * c};
    ImageDrawImageEx(dst, imText, corner, rotation, 1, WHITE);
  }
  UnloadImage(imText);
}

static inline void ImageDrawTextEx(Image *dst, Font font, const char *text,
                                   Vector2 position, float fontSize, float spacing,
                                   Color tint) {
  ImageDrawTextPro(dst, font, text, position, (Vector2){0}, 0, fontSize, spacing, tint);
}

static inline void ImageDrawText(Image *dst, const char *text, int posX, int posY,
                                 int fontSize, Color color) {
  zr_load_default_font();
  Vector2 position = {(float)posX, (float)posY};
  ImageDrawTextEx(dst, GetFontDefault(), text, position, (float)fontSize, 1.0f, color);
}

/* The border sets the column and line spacing of a bitmap font. */
static inline Font LoadFontFromImage(Image image, Color key, int firstChar) {
  Font font = {0};
  if (!IsImageValid(image)) {
    return font;
  }
  Color *pixels = LoadImageColors(image);
  if (!pixels) {
    return font;
  }
  int w = image.width, h = image.height, first = 0;
  while (first < w * h && ColorIsEqual(pixels[first], key)) {
    first++;
  }
  int gap = first % w, top = first / w;
  if (!gap || !top || top >= h) {
    UnloadImageColors(pixels);
    return font;
  }
  int height = 0;
  while (top + height < h && !ColorIsEqual(pixels[first + height * w], key)) {
    height++;
  }
  Rectangle bounds[256];
  int n = 0;
  for (int y = top; y <= h - height; y += top + height) {
    int x = gap;
    while (x < w && !ColorIsEqual(pixels[y * w + x], key)) {
      if (n == 256) {
        UnloadImageColors(pixels);
        return (Font){0};
      }
      int start = x;
      while (x < w && !ColorIsEqual(pixels[y * w + x], key)) {
        x++;
      }
      bounds[n++] = (Rectangle){start, y, x - start, height};
      x += gap;
    }
  }
  for (int i = 0; i < w * h; i++) {
    if (ColorIsEqual(pixels[i], key)) {
      pixels[i] = BLANK;
    }
  }
  Image atlas = {pixels, w, h, 1, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8};
  font.baseSize = height;
  font.glyphCount = n;
  font.glyphs = calloc(n, sizeof(GlyphInfo));
  font.recs = calloc(n, sizeof(Rectangle));
  font.texture = LoadTextureFromImage(atlas);
  if (!font.glyphs || !font.recs || !font.texture.id) {
    zr_free_font(font);
    UnloadImage(atlas);
    return (Font){0};
  }
  for (int i = 0; i < n; i++) {
    font.recs[i] = bounds[i];
    font.glyphs[i].value = firstChar + i;
    font.glyphs[i].image = ImageFromImage(atlas, bounds[i]);
    if (!font.glyphs[i].image.data) {
      zr_free_font(font);
      UnloadImage(atlas);
      return (Font){0};
    }
  }
  UnloadImage(atlas);
  return font;
}

static inline Font LoadFont(const char *path) {
  if (path && IsFileExtension(path, ".ttf;.otf")) {
    return LoadFontEx(path, 32, NULL, 95);
  }
  Image image = LoadImage(path);
  Font font = LoadFontFromImage(image, MAGENTA, 32);
  UnloadImage(image);
  return font;
}

static inline void DrawFPS(int posX, int posY) {
  int fps = GetFPS();
  DrawText(TextFormat("%2i FPS", fps), posX, posY, 20,
           fps < 15   ? RED
           : fps < 30 ? ORANGE
                      : LIME);
}
