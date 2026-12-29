/* CPU images created here have a contiguous, owned RGBA8 pixel buffer. */
typedef enum {
  PIXELFORMAT_UNCOMPRESSED_GRAYSCALE = 1,
  PIXELFORMAT_UNCOMPRESSED_GRAY_ALPHA,
  PIXELFORMAT_UNCOMPRESSED_R5G6B5,
  PIXELFORMAT_UNCOMPRESSED_R8G8B8,
  PIXELFORMAT_UNCOMPRESSED_R5G5B5A1,
  PIXELFORMAT_UNCOMPRESSED_R4G4B4A4,
  PIXELFORMAT_UNCOMPRESSED_R8G8B8A8,
  PIXELFORMAT_UNCOMPRESSED_R32,
  PIXELFORMAT_UNCOMPRESSED_R32G32B32,
  PIXELFORMAT_UNCOMPRESSED_R32G32B32A32,
  PIXELFORMAT_UNCOMPRESSED_R16,
  PIXELFORMAT_UNCOMPRESSED_R16G16B16,
  PIXELFORMAT_UNCOMPRESSED_R16G16B16A16,
  PIXELFORMAT_COMPRESSED_DXT1_RGB,
  PIXELFORMAT_COMPRESSED_DXT1_RGBA,
  PIXELFORMAT_COMPRESSED_DXT3_RGBA,
  PIXELFORMAT_COMPRESSED_DXT5_RGBA,
  PIXELFORMAT_COMPRESSED_ETC1_RGB,
  PIXELFORMAT_COMPRESSED_ETC2_RGB,
  PIXELFORMAT_COMPRESSED_ETC2_EAC_RGBA,
  PIXELFORMAT_COMPRESSED_PVRT_RGB,
  PIXELFORMAT_COMPRESSED_PVRT_RGBA,
  PIXELFORMAT_COMPRESSED_ASTC_4x4_RGBA,
  PIXELFORMAT_COMPRESSED_ASTC_8x8_RGBA
} PixelFormat;

// A block-compressed byte count cannot be used as a pixel or row stride.
static inline int zr_uncompressed_size(int width, int height, int format) {
  static const int sizes[] = {0, 1, 2, 2, 3, 2, 2, 4, 4, 12, 16, 2, 6, 8};
  if (format < 1 || format >= PIXELFORMAT_COMPRESSED_DXT1_RGB || width <= 0 ||
      height <= 0 || width > 2147483647 / height / sizes[format]) {
    return 0;
  }
  return width * height * sizes[format];
}

static inline int GetPixelDataSize(int width, int height, int format) {
  if (format < PIXELFORMAT_COMPRESSED_DXT1_RGB) {
    return zr_uncompressed_size(width, height, format);
  }
  if (width <= 0 || height <= 0 || format > PIXELFORMAT_COMPRESSED_ASTC_8x8_RGBA) {
    return 0;
  }
  // raylib 6.2 applies its minimum only when both dimensions are below four.
  // ASTC 8x8 uses the raw two-bit count even at these small mip levels.
  if (width < 4 && height < 4 && format <= PIXELFORMAT_COMPRESSED_ASTC_4x4_RGBA) {
    return format <= PIXELFORMAT_COMPRESSED_DXT1_RGBA ? 8 : 16;
  }
  long long bytes = (long long)width * height;
  switch (format) {
  case PIXELFORMAT_COMPRESSED_DXT1_RGB:
  case PIXELFORMAT_COMPRESSED_DXT1_RGBA:
  case PIXELFORMAT_COMPRESSED_ETC1_RGB:
  case PIXELFORMAT_COMPRESSED_ETC2_RGB:
  case PIXELFORMAT_COMPRESSED_PVRT_RGB:
  case PIXELFORMAT_COMPRESSED_PVRT_RGBA:
    bytes /= 2;
    break;
  case PIXELFORMAT_COMPRESSED_ASTC_8x8_RGBA:
    bytes /= 4;
    break;
  }
  return bytes > 2147483647 ? 0 : (int)bytes;
}

static inline bool IsImageValid(Image image) {
  return image.data != NULL && image.width > 0 && image.height > 0 &&
         image.format > 0 && image.mipmaps > 0;
}

static inline Color *zr_pixels(Image image) {
  if (!IsImageValid(image) || image.format != PIXELFORMAT_UNCOMPRESSED_R8G8B8A8) {
    return NULL;
  }
  return (Color *)image.data;
}

static inline Image GenImageColor(int w, int h, Color color) {
  int size = GetPixelDataSize(w, h, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8);
  Color *pixels = size ? malloc(size) : NULL;
  if (!pixels) {
    return (Image){0};
  }
  if (color.r == color.g && color.g == color.b && color.b == color.a) {
    memset(pixels, color.r, size);
  } else {
    for (int i = 0; i < w * h; i++) {
      pixels[i] = color;
    }
  }
  return (Image){pixels, w, h, 1, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8};
}

static inline Image GenImageChecked(int w, int h, int cellX, int cellY, Color a,
                                    Color b) {
  if (cellX <= 0 || cellY <= 0) {
    return (Image){0};
  }
  Image image = GenImageColor(w, h, a);
  Color *pixels = zr_pixels(image);
  if (pixels) {
    for (int y = 0; y < h; y++) {
      for (int x = 0; x < w; x++) {
        if ((x / cellX + y / cellY) % 2) {
          pixels[y * w + x] = b;
        }
      }
    }
  }
  return image;
}

static inline void UnloadImage(Image image) {
  free(image.data);
}

static inline void UnloadImageColors(Color *colors) {
  free(colors);
}

static inline Color GetPixelColor(const void *srcPtr, int format);

static inline Color GetImageColor(Image im, int x, int y) {
  int step = zr_uncompressed_size(1, 1, im.format);
  if (!im.data || !step || x < 0 || x >= im.width || y < 0 || y >= im.height) {
    return BLANK;
  }
  return GetPixelColor((unsigned char *)im.data + (y * im.width + x) * step, im.format);
}

static inline Color *LoadImageColors(Image im) {
  int n = GetPixelDataSize(im.width, im.height, 7);
  if (!IsImageValid(im) || !n) {
    return NULL;
  }
  Color *p = malloc(n);
  if (p) {
    if (im.format == 7) {
      memcpy(p, im.data, n);
    } else {
      for (int i = 0; i < im.width * im.height; i++) {
        p[i] = GetImageColor(im, i % im.width, i / im.width);
      }
    }
  }
  return p;
}

static inline Image ImageCopy(Image im) {
  int n = zr_uncompressed_size(im.width, im.height, im.format);
  int w = im.width, h = im.height;
  for (int i = 1; i < im.mipmaps; i++) {
    if (w <= 1 && h <= 1) {
      return (Image){0};
    }
    w = w > 1 ? w / 2 : 1;
    h = h > 1 ? h / 2 : 1;
    int size = zr_uncompressed_size(w, h, im.format);
    if (!size || size > 2147483647 - n) {
      return (Image){0};
    }
    n += size;
  }
  void *p = n && im.data ? malloc(n) : NULL;
  if (p) {
    memcpy(p, im.data, n);
  }
  im.data = p;
  return im;
}

static inline void ImageClearBackground(Image *image, Color color) {
  Color *pixels = zr_pixels(*image);
  if (pixels) {
    for (int i = 0; i < image->width * image->height; i++) {
      pixels[i] = color;
    }
  }
}

static inline void ImageDrawPixel(Image *image, int x, int y, Color color) {
  Color *pixels = zr_pixels(*image);
  if (pixels && x >= 0 && y >= 0 && x < image->width && y < image->height) {
    pixels[y * image->width + x] = color;
  }
}

static inline void ImageDrawPixelV(Image *image, Vector2 p, Color color) {
  ImageDrawPixel(image, (int)p.x, (int)p.y, color);
}

static inline void ImageDrawLine(Image *image, int x, int y, int ex, int ey,
                                 Color color) {
  int dx = abs(ex - x), dy = -abs(ey - y), sx = x < ex ? 1 : -1, sy = y < ey ? 1 : -1;
  int error = dx + dy;
  for (;;) {
    ImageDrawPixel(image, x, y, color);
    if (x == ex && y == ey) {
      break;
    }
    int step = 2 * error;
    if (step >= dy) {
      error += dy;
      x += sx;
    }
    if (step <= dx) {
      error += dx;
      y += sy;
    }
  }
}

static inline void ImageDrawLineV(Image *image, Vector2 a, Vector2 b, Color color) {
  ImageDrawLine(image, (int)a.x, (int)a.y, (int)b.x, (int)b.y, color);
}

static inline void ImageDrawLineStrip(Image *image, const Vector2 *points, int count,
                                      Color color) {
  for (int i = 1; i < count; i++) {
    ImageDrawLineV(image, points[i - 1], points[i], color);
  }
}

static inline void ImageDrawRectangle(Image *image, int x, int y, int w, int h,
                                      Color color) {
  int right = fmin((double)x + w, image->width),
      bottom = fmin((double)y + h, image->height);
  for (int row = y < 0 ? 0 : y; row < bottom; row++) {
    for (int col = x < 0 ? 0 : x; col < right; col++) {
      ImageDrawPixel(image, col, row, color);
    }
  }
}

static inline void ImageDrawRectangleV(Image *image, Vector2 p, Vector2 size,
                                       Color color) {
  ImageDrawRectangle(image, p.x, p.y, size.x, size.y, color);
}

static inline void ImageDrawRectangleRec(Image *image, Rectangle r, Color color) {
  ImageDrawRectangle(image, r.x, r.y, r.width, r.height, color);
}

static inline void ImageDrawRectangleLinesEx(Image *image, Rectangle r, int thick,
                                             Color color) {
  ImageDrawRectangle(image, r.x, r.y, r.width, thick, color);
  ImageDrawRectangle(image, r.x, r.y + r.height - thick, r.width, thick, color);
  ImageDrawRectangle(image, r.x, r.y, thick, r.height, color);
  ImageDrawRectangle(image, r.x + r.width - thick, r.y, thick, r.height, color);
}

static inline void ImageDrawRectangleLines(Image *image, int x, int y, int w, int h,
                                           Color color) {
  ImageDrawRectangleLinesEx(image, (Rectangle){x, y, w, h}, 1, color);
}

static inline Image ImageFromImage(Image image, Rectangle area) {
  if (!IsImageValid(image) ||
      !zr_uncompressed_size(image.width, image.height, image.format)) {
    return (Image){0};
  }
  Rectangle r = GetCollisionRec(area, (Rectangle){0, 0, image.width, image.height});
  int bytes = GetPixelDataSize((int)r.width, (int)r.height, image.format);
  unsigned char *dst = bytes ? malloc(bytes) : NULL;
  if (!dst) {
    return (Image){0};
  }
  Image part = {dst, (int)r.width, (int)r.height, 1, image.format};
  int stride = GetPixelDataSize(1, 1, image.format);
  const unsigned char *src = image.data;
  for (int y = 0; y < part.height; y++) {
    memcpy(dst + y * part.width * stride,
           src + ((y + (int)r.y) * image.width + (int)r.x) * stride,
           part.width * stride);
  }
  return part;
}

static inline void zr_replace_image(Image *image, Image next) {
  if (IsImageValid(next)) {
    UnloadImage(*image);
    *image = next;
  }
}

static inline void ImageCrop(Image *image, Rectangle area) {
  zr_replace_image(image, ImageFromImage(*image, area));
}

static inline void zr_transform_image(Image *image, int w, int h, int turns, bool flipX,
                                      bool flipY) {
  if (!zr_pixels(*image)) {
    return;
  }
  Image next = GenImageColor(w, h, BLANK);
  Color *dst = zr_pixels(next);
  if (!dst) {
    return;
  }
  for (int y = 0; y < h; y++) {
    for (int x = 0; x < w; x++) {
      int sx = turns == 1    ? y
               : turns == -1 ? image->width - 1 - y
                             : (int)((int64_t)x * image->width / w);
      int sy = turns == 1    ? image->height - 1 - x
               : turns == -1 ? x
                             : (int)((int64_t)y * image->height / h);
      if (flipX) {
        sx = image->width - 1 - sx;
      }
      if (flipY) {
        sy = image->height - 1 - sy;
      }
      dst[y * w + x] = GetImageColor(*image, sx, sy);
    }
  }
  zr_replace_image(image, next);
}

static inline void ImageFlipHorizontal(Image *image) {
  zr_transform_image(image, image->width, image->height, 0, true, false);
}

static inline void ImageFlipVertical(Image *image) {
  zr_transform_image(image, image->width, image->height, 0, false, true);
}

static inline void ImageRotateCW(Image *image) {
  zr_transform_image(image, image->height, image->width, 1, false, false);
}

static inline void ImageRotateCCW(Image *image) {
  zr_transform_image(image, image->height, image->width, -1, false, false);
}

static inline void ImageResizeNN(Image *image, int width, int height) {
  zr_transform_image(image, width, height, 0, false, false);
}

static inline void ImageColorTint(Image *image, Color tint) {
  Color *p = zr_pixels(*image);
  if (p) {
    for (int i = 0; i < image->width * image->height; i++) {
      p[i] = ColorTint(p[i], tint);
    }
  }
}

static inline void ImageColorInvert(Image *image) {
  Color *p = zr_pixels(*image);
  if (p) {
    for (int i = 0; i < image->width * image->height; i++) {
      p[i].r = 255 - p[i].r;
      p[i].g = 255 - p[i].g;
      p[i].b = 255 - p[i].b;
    }
  }
}

static inline void ImageColorReplace(Image *image, Color color, Color replacement) {
  Color *p = zr_pixels(*image);
  if (p) {
    for (int i = 0; i < image->width * image->height; i++) {
      if (ColorIsEqual(p[i], color)) {
        p[i] = replacement;
      }
    }
  }
}
