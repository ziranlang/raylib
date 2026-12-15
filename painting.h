/* Adapted from raylib 6.2 by Ramon Santamaria. Altered for header-only C99 and portable
 * ZX storage. See RAYLIB-LICENSE. */
static inline float HalfToFloat(unsigned short x);
static inline unsigned short FloatToHalf(float x);
static inline Color GetPixelColor(const void *srcPtr, int format);
static inline void SetPixelColor(void *dstPtr, Color color, int format);
static inline Image GenImageGradientLinear(int width, int height, int direction,
                                           Color start, Color end);
static inline Image GenImageGradientRadial(int width, int height, float density,
                                           Color inner, Color outer);
static inline Image GenImageGradientSquare(int width, int height, float density,
                                           Color inner, Color outer);
static inline Image GenImageText(int width, int height, const char *text);
static inline Color *LoadImagePalette(Image image, int maxPaletteSize, int *colorCount);
static inline void UnloadImagePalette(Color *colors);
static inline Rectangle GetImageAlphaBorder(Image image, float threshold);
static inline void ImageAlphaCrop(Image *image, float threshold);
static inline void ImageAlphaClear(Image *image, Color color, float threshold);
static inline void ImageAlphaPremultiply(Image *image);
static inline void ImageColorBrightness(Image *image, int brightness);
static inline void ImageColorContrast(Image *image, int contrast);
static inline void ImageResizeCanvas(Image *image, int newWidth, int newHeight,
                                     int offsetX, int offsetY, Color fill);
static inline void ImageToPOT(Image *image, Color fill);
static inline void ImageDrawLineEx(Image *dst, Vector2 start, Vector2 end, int thick,
                                   Color color);
static inline void ImageDrawTriangle(Image *dst, Vector2 v1, Vector2 v2, Vector2 v3,
                                     Color color);
static inline void ImageDrawTriangleGradient(Image *dst, Vector2 v1, Vector2 v2,
                                             Vector2 v3, Color c1, Color c2, Color c3);
static inline void ImageDrawTriangleLines(Image *dst, Vector2 v1, Vector2 v2,
                                          Vector2 v3, Color color);
static inline void ImageDrawTriangleFan(Image *dst, const Vector2 *points,
                                        int pointCount, Color color);
static inline void ImageDrawTriangleStrip(Image *dst, const Vector2 *points,
                                          int pointCount, Color color);
static inline void ImageDrawRectanglePro(Image *dst, Rectangle rec, Vector2 origin,
                                         float rotation, Color color);
static inline void ImageDrawRectangleGradientEx(Image *dst, Rectangle rec, Color col1,
                                                Color col2, Color col3, Color col4);
static inline void ImageDrawCircle(Image *dst, int centerX, int centerY, int radius,
                                   Color color);
static inline void ImageDrawCircleV(Image *dst, Vector2 center, int radius,
                                    Color color);
static inline void ImageDrawCircleLines(Image *dst, int centerX, int centerY,
                                        int radius, Color color);
static inline void ImageDrawCircleLinesV(Image *dst, Vector2 center, int radius,
                                         Color color);
static inline void ImageDrawCircleGradient(Image *dst, Vector2 center, float radius,
                                           Color inner, Color outer);
static inline void ImageDrawImage(Image *dst, Image src, int posX, int posY,
                                  Color tint);
static inline void ImageDrawImageEx(Image *dst, Image src, Vector2 position,
                                    float rotation, float scale, Color tint);
static inline void ImageDrawImageRec(Image *dst, Image src, Rectangle srcRec,
                                     Vector2 position, Color tint);
static inline void ImageDrawImagePro(Image *dst, Image src, Rectangle srcRec,
                                     Rectangle dstRec, Vector2 origin, float rotation,
                                     Color tint);
static inline void ImageKernelConvolution(Image *image, const float *kernel,
                                          int kernelSize);
static inline void ImageBlurGaussian(Image *image, int blurSize);
static inline void ImageRotate(Image *image, int degrees);

static inline float HalfToFloat(unsigned short x) {
  float result = 0.0f;

  union {
    float fm;
    unsigned int ui;
  } uni;

  const unsigned int e = (x & 0x7c00) >> 10;
  const unsigned int m = (x & 0x03ff) << 13;
  uni.fm = (float)m;
  const unsigned int v = uni.ui >> 23;
  uni.ui = (x & 0x8000) << 16 | (e != 0) * ((e + 112) << 23 | m) |
           ((e == 0) & (m != 0)) * ((v - 37) << 23 | ((m << (150 - v)) & 0x007fe000));
  result = uni.fm;
  return result;
}

static inline unsigned short FloatToHalf(float x) {
  unsigned short result = 0;

  union {
    float fm;
    unsigned int ui;
  } uni;

  uni.fm = x;
  const unsigned int b = uni.ui + 0x00001000;
  const unsigned int e = (b & 0x7f800000) >> 23;
  const unsigned int m = b & 0x007fffff;
  result = (b & 0x80000000) >> 16 |
           (e > 112) * ((((e - 112) << 10) & 0x7c00) | m >> 13) |
           ((e < 113) & (e > 101)) * ((((0x007ff000 + m) >> (125 - e)) + 1) >> 1) |
           (e > 143) * 0x7fff;
  return result;
}

static inline Color GetPixelColor(const void *srcPtr, int format) {
  Color color = {0};
  switch (format) {
  case PIXELFORMAT_UNCOMPRESSED_GRAYSCALE:
    color = (Color){((unsigned char *)srcPtr)[0], ((unsigned char *)srcPtr)[0],
                    ((unsigned char *)srcPtr)[0], 255};
    break;
  case PIXELFORMAT_UNCOMPRESSED_GRAY_ALPHA:
    color = (Color){((unsigned char *)srcPtr)[0], ((unsigned char *)srcPtr)[0],
                    ((unsigned char *)srcPtr)[0], ((unsigned char *)srcPtr)[1]};
    break;
  case PIXELFORMAT_UNCOMPRESSED_R5G6B5: {
    color.r = (unsigned char)((((unsigned short *)srcPtr)[0] >> 11) * 255 / 31);
    color.g = (unsigned char)(((((unsigned short *)srcPtr)[0] >> 5) & 0x3f) * 255 / 63);
    color.b = (unsigned char)((((unsigned short *)srcPtr)[0] & 0x1f) * 255 / 31);
    color.a = 255;
  } break;
  case PIXELFORMAT_UNCOMPRESSED_R5G5B5A1: {
    color.r = (unsigned char)((((unsigned short *)srcPtr)[0] >> 11) * 255 / 31);
    color.g = (unsigned char)(((((unsigned short *)srcPtr)[0] >> 6) & 0x1f) * 255 / 31);
    color.b = (unsigned char)(((((unsigned short *)srcPtr)[0] >> 1) & 0x1f) * 255 / 31);
    color.a = (((unsigned short *)srcPtr)[0] & 0x1) ? 255 : 0;
  } break;
  case PIXELFORMAT_UNCOMPRESSED_R4G4B4A4: {
    color.r = (unsigned char)((((unsigned short *)srcPtr)[0] >> 12) * 255 / 15);
    color.g = (unsigned char)(((((unsigned short *)srcPtr)[0] >> 8) & 0xf) * 255 / 15);
    color.b = (unsigned char)(((((unsigned short *)srcPtr)[0] >> 4) & 0xf) * 255 / 15);
    color.a = (unsigned char)((((unsigned short *)srcPtr)[0] & 0xf) * 255 / 15);
  } break;
  case PIXELFORMAT_UNCOMPRESSED_R8G8B8A8:
    color = (Color){((unsigned char *)srcPtr)[0], ((unsigned char *)srcPtr)[1],
                    ((unsigned char *)srcPtr)[2], ((unsigned char *)srcPtr)[3]};
    break;
  case PIXELFORMAT_UNCOMPRESSED_R8G8B8:
    color = (Color){((unsigned char *)srcPtr)[0], ((unsigned char *)srcPtr)[1],
                    ((unsigned char *)srcPtr)[2], 255};
    break;
  case PIXELFORMAT_UNCOMPRESSED_R32: {
    color.r = (unsigned char)(((float *)srcPtr)[0] * 255.0f);
    color.g = (unsigned char)(((float *)srcPtr)[0] * 255.0f);
    color.b = (unsigned char)(((float *)srcPtr)[0] * 255.0f);
    color.a = 255;
  } break;
  case PIXELFORMAT_UNCOMPRESSED_R32G32B32: {
    color.r = (unsigned char)(((float *)srcPtr)[0] * 255.0f);
    color.g = (unsigned char)(((float *)srcPtr)[1] * 255.0f);
    color.b = (unsigned char)(((float *)srcPtr)[2] * 255.0f);
    color.a = 255;
  } break;
  case PIXELFORMAT_UNCOMPRESSED_R32G32B32A32: {
    color.r = (unsigned char)(((float *)srcPtr)[0] * 255.0f);
    color.g = (unsigned char)(((float *)srcPtr)[1] * 255.0f);
    color.b = (unsigned char)(((float *)srcPtr)[2] * 255.0f);
    color.a = (unsigned char)(((float *)srcPtr)[3] * 255.0f);
  } break;
  case PIXELFORMAT_UNCOMPRESSED_R16: {
    color.r = (unsigned char)(HalfToFloat(((unsigned short *)srcPtr)[0]) * 255.0f);
    color.g = (unsigned char)(HalfToFloat(((unsigned short *)srcPtr)[0]) * 255.0f);
    color.b = (unsigned char)(HalfToFloat(((unsigned short *)srcPtr)[0]) * 255.0f);
    color.a = 255;
  } break;
  case PIXELFORMAT_UNCOMPRESSED_R16G16B16: {
    color.r = (unsigned char)(HalfToFloat(((unsigned short *)srcPtr)[0]) * 255.0f);
    color.g = (unsigned char)(HalfToFloat(((unsigned short *)srcPtr)[1]) * 255.0f);
    color.b = (unsigned char)(HalfToFloat(((unsigned short *)srcPtr)[2]) * 255.0f);
    color.a = 255;
  } break;
  case PIXELFORMAT_UNCOMPRESSED_R16G16B16A16: {
    color.r = (unsigned char)(HalfToFloat(((unsigned short *)srcPtr)[0]) * 255.0f);
    color.g = (unsigned char)(HalfToFloat(((unsigned short *)srcPtr)[1]) * 255.0f);
    color.b = (unsigned char)(HalfToFloat(((unsigned short *)srcPtr)[2]) * 255.0f);
    color.a = (unsigned char)(HalfToFloat(((unsigned short *)srcPtr)[3]) * 255.0f);
  } break;
  default:
    break;
  }
  return color;
}

static inline void SetPixelColor(void *dstPtr, Color color, int format) {
  switch (format) {
  case PIXELFORMAT_UNCOMPRESSED_GRAYSCALE: {
    Vector3 coln = {(float)color.r / 255.0f, (float)color.g / 255.0f,
                    (float)color.b / 255.0f};
    unsigned char gray =
        (unsigned char)((coln.x * 0.299f + coln.y * 0.587f + coln.z * 0.114f) * 255.0f);
    ((unsigned char *)dstPtr)[0] = gray;
  } break;
  case PIXELFORMAT_UNCOMPRESSED_GRAY_ALPHA: {
    Vector3 coln = {(float)color.r / 255.0f, (float)color.g / 255.0f,
                    (float)color.b / 255.0f};
    unsigned char gray =
        (unsigned char)((coln.x * 0.299f + coln.y * 0.587f + coln.z * 0.114f) * 255.0f);
    ((unsigned char *)dstPtr)[0] = gray;
    ((unsigned char *)dstPtr)[1] = color.a;
  } break;
  case PIXELFORMAT_UNCOMPRESSED_R5G6B5: {
    Vector3 coln = {(float)color.r / 255.0f, (float)color.g / 255.0f,
                    (float)color.b / 255.0f};
    unsigned char r = (unsigned char)(round(coln.x * 31.0f));
    unsigned char g = (unsigned char)(round(coln.y * 63.0f));
    unsigned char b = (unsigned char)(round(coln.z * 31.0f));
    ((unsigned short *)dstPtr)[0] =
        (unsigned short)r << 11 | (unsigned short)g << 5 | (unsigned short)b;
  } break;
  case PIXELFORMAT_UNCOMPRESSED_R5G5B5A1: {
    Vector4 coln = {(float)color.r / 255.0f, (float)color.g / 255.0f,
                    (float)color.b / 255.0f, (float)color.a / 255.0f};
    unsigned char r = (unsigned char)(round(coln.x * 31.0f));
    unsigned char g = (unsigned char)(round(coln.y * 31.0f));
    unsigned char b = (unsigned char)(round(coln.z * 31.0f));
    unsigned char a = (coln.w > ((float)50 / 255.0f)) ? 1 : 0;
    ((unsigned short *)dstPtr)[0] = (unsigned short)r << 11 | (unsigned short)g << 6 |
                                    (unsigned short)b << 1 | (unsigned short)a;
  } break;
  case PIXELFORMAT_UNCOMPRESSED_R4G4B4A4: {
    Vector4 coln = {(float)color.r / 255.0f, (float)color.g / 255.0f,
                    (float)color.b / 255.0f, (float)color.a / 255.0f};
    unsigned char r = (unsigned char)(round(coln.x * 15.0f));
    unsigned char g = (unsigned char)(round(coln.y * 15.0f));
    unsigned char b = (unsigned char)(round(coln.z * 15.0f));
    unsigned char a = (unsigned char)(round(coln.w * 15.0f));
    ((unsigned short *)dstPtr)[0] = (unsigned short)r << 12 | (unsigned short)g << 8 |
                                    (unsigned short)b << 4 | (unsigned short)a;
  } break;
  case PIXELFORMAT_UNCOMPRESSED_R8G8B8: {
    ((unsigned char *)dstPtr)[0] = color.r;
    ((unsigned char *)dstPtr)[1] = color.g;
    ((unsigned char *)dstPtr)[2] = color.b;
  } break;
  case PIXELFORMAT_UNCOMPRESSED_R8G8B8A8: {
    ((unsigned char *)dstPtr)[0] = color.r;
    ((unsigned char *)dstPtr)[1] = color.g;
    ((unsigned char *)dstPtr)[2] = color.b;
    ((unsigned char *)dstPtr)[3] = color.a;
  } break;
  default:
    break;
  }
}

static inline Image GenImageGradientLinear(int width, int height, int direction,
                                           Color start, Color end) {
  int bytes = GetPixelDataSize(width, height, 7);
  Color *pixels = bytes ? malloc(bytes) : NULL;
  if (!pixels) {
    return (Image){0};
  }
  float radianDirection = (float)(90 - direction) / 180.f * 3.14159f;
  float cosDir = cos(radianDirection);
  float sinDir = sin(radianDirection);
  float startingPos = 0.5f - (cosDir * width / 2) - (sinDir * height / 2);
  float maxPosValue = ((signbit(sinDir) != 0) == (signbit(cosDir) != 0))
                          ? fabs(startingPos)
                          : fabs(startingPos + width * cosDir);
  for (int i = 0; i < width; i++) {
    for (int j = 0; j < height; j++) {
      float pos = (startingPos + (i * cosDir + j * sinDir)) / maxPosValue;
      float factor = pos;
      factor = (factor > 1.0f) ? 1.0f : factor;
      factor = (factor < -1.0f) ? -1.0f : factor;
      factor = factor / 2.0f + 0.5f;
      pixels[j * width + i].r =
          (int)((float)end.r * factor + (float)start.r * (1.0f - factor));
      pixels[j * width + i].g =
          (int)((float)end.g * factor + (float)start.g * (1.0f - factor));
      pixels[j * width + i].b =
          (int)((float)end.b * factor + (float)start.b * (1.0f - factor));
      pixels[j * width + i].a =
          (int)((float)end.a * factor + (float)start.a * (1.0f - factor));
    }
  }
  Image image = {.data = pixels,
                 .width = width,
                 .height = height,
                 .mipmaps = 1,
                 .format = PIXELFORMAT_UNCOMPRESSED_R8G8B8A8};
  return image;
}

static inline Image GenImageGradientRadial(int width, int height, float density,
                                           Color inner, Color outer) {
  int bytes = GetPixelDataSize(width, height, 7);
  Color *pixels = bytes ? malloc(bytes) : NULL;
  if (!pixels) {
    return (Image){0};
  }
  float radius = (width < height) ? (float)width / 2.0f : (float)height / 2.0f;
  float centerX = (float)width / 2.0f;
  float centerY = (float)height / 2.0f;
  for (int y = 0; y < height; y++) {
    for (int x = 0; x < width; x++) {
      float dist = hypot((float)x - centerX, (float)y - centerY);
      float factor = (dist - radius * density) / (radius * (1.0f - density));
      factor = (float)fmax(factor, 0.0f);
      factor = (float)fmin(factor, 1.f);
      pixels[y * width + x].r =
          (int)((float)outer.r * factor + (float)inner.r * (1.0f - factor));
      pixels[y * width + x].g =
          (int)((float)outer.g * factor + (float)inner.g * (1.0f - factor));
      pixels[y * width + x].b =
          (int)((float)outer.b * factor + (float)inner.b * (1.0f - factor));
      pixels[y * width + x].a =
          (int)((float)outer.a * factor + (float)inner.a * (1.0f - factor));
    }
  }
  Image image = {.data = pixels,
                 .width = width,
                 .height = height,
                 .mipmaps = 1,
                 .format = PIXELFORMAT_UNCOMPRESSED_R8G8B8A8};
  return image;
}

static inline Image GenImageGradientSquare(int width, int height, float density,
                                           Color inner, Color outer) {
  int bytes = GetPixelDataSize(width, height, 7);
  Color *pixels = bytes ? malloc(bytes) : NULL;
  if (!pixels) {
    return (Image){0};
  }
  float centerX = (float)width / 2.0f;
  float centerY = (float)height / 2.0f;
  for (int y = 0; y < height; y++) {
    for (int x = 0; x < width; x++) {
      float distX = fabs(x - centerX);
      float distY = fabs(y - centerY);
      float normalizedDistX = distX / centerX;
      float normalizedDistY = distY / centerY;
      float manhattanDist = fmax(normalizedDistX, normalizedDistY);
      float factor = (manhattanDist - density) / (1.0f - density);
      factor = fmin(fmax(factor, 0.0f), 1.0f);
      pixels[y * width + x].r =
          (int)((float)outer.r * factor + (float)inner.r * (1.0f - factor));
      pixels[y * width + x].g =
          (int)((float)outer.g * factor + (float)inner.g * (1.0f - factor));
      pixels[y * width + x].b =
          (int)((float)outer.b * factor + (float)inner.b * (1.0f - factor));
      pixels[y * width + x].a =
          (int)((float)outer.a * factor + (float)inner.a * (1.0f - factor));
    }
  }
  Image image = {.data = pixels,
                 .width = width,
                 .height = height,
                 .mipmaps = 1,
                 .format = PIXELFORMAT_UNCOMPRESSED_R8G8B8A8};
  return image;
}

static inline Image GenImageText(int width, int height, const char *text) {
  if (!GetPixelDataSize(width, height, 1)) {
    return (Image){0};
  }
  Image image = {0};
  int imageSize = width * height;
  image.width = width;
  image.height = height;
  image.format = PIXELFORMAT_UNCOMPRESSED_GRAYSCALE;
  image.data = calloc(imageSize, 1);
  image.mipmaps = 1;
  if (text != NULL) {
    int textLength = (int)strlen(text);
    memcpy(image.data, text, (textLength > imageSize) ? imageSize : textLength);
  }
  return image;
}

static inline Color *LoadImagePalette(Image image, int maxPaletteSize,
                                      int *colorCount) {
  if (!colorCount || maxPaletteSize <= 0) {
    return NULL;
  }
  int palCount = 0;
  Color *palette = NULL;
  Color *pixels = LoadImageColors(image);
  if (pixels != NULL) {
    palette = (Color *)malloc(maxPaletteSize * sizeof(Color));
    for (int i = 0; i < maxPaletteSize; i++) {
      palette[i] = BLANK;
    }
    for (int i = 0; i < image.width * image.height; i++) {
      if (pixels[i].a > 0) {
        bool colorInPalette = false;
        for (int j = 0; j < maxPaletteSize; j++) {
          if (((pixels[i].r == palette[j].r) && (pixels[i].g == palette[j].g) &&
               (pixels[i].b == palette[j].b) && (pixels[i].a == palette[j].a))) {
            colorInPalette = true;
            break;
          }
        }
        if (!colorInPalette) {
          palette[palCount] = pixels[i];
          palCount++;
          if (palCount >= maxPaletteSize) {
            i = image.width * image.height;
          }
        }
      }
    }
    UnloadImageColors(pixels);
  }
  *colorCount = palCount;
  return palette;
}

static inline void UnloadImagePalette(Color *colors) {
  free(colors);
}

static inline Rectangle GetImageAlphaBorder(Image image, float threshold) {
  Rectangle crop = {0};
  Color *pixels = LoadImageColors(image);
  if (pixels != NULL) {
    int xMin = 65536;
    int xMax = 0;
    int yMin = 65536;
    int yMax = 0;
    for (int y = 0; y < image.height; y++) {
      for (int x = 0; x < image.width; x++) {
        if (pixels[y * image.width + x].a > (unsigned char)(threshold * 255.0f)) {
          if (x < xMin) {
            xMin = x;
          }
          if (x > xMax) {
            xMax = x;
          }
          if (y < yMin) {
            yMin = y;
          }
          if (y > yMax) {
            yMax = y;
          }
        }
      }
    }
    if ((xMin != 65536) && (xMax != 65536)) {
      crop = (Rectangle){(float)xMin, (float)yMin, (float)((xMax + 1) - xMin),
                         (float)((yMax + 1) - yMin)};
    }
    UnloadImageColors(pixels);
  }
  return crop;
}

static inline void ImageAlphaCrop(Image *image, float threshold) {
  if ((image->data == NULL) || (image->width == 0) || (image->height == 0)) {
    return;
  }
  Rectangle crop = GetImageAlphaBorder(*image, threshold);
  if (((int)crop.width != 0) && ((int)crop.height != 0)) {
    ImageCrop(image, crop);
  }
}

static inline void ImageAlphaClear(Image *image, Color color, float threshold) {
  if ((image->data == NULL) || (image->width == 0) || (image->height == 0)) {
    return;
  }
  if (image->format < 14) {
    switch (image->format) {
    case PIXELFORMAT_UNCOMPRESSED_GRAY_ALPHA: {
      unsigned char thresholdValue = (unsigned char)(threshold * 255.0f);
      for (int i = 1; i < image->width * image->height * 2; i += 2) {
        if (((unsigned char *)image->data)[i] <= thresholdValue) {
          ((unsigned char *)image->data)[i - 1] = color.r;
          ((unsigned char *)image->data)[i] = color.a;
        }
      }
    } break;
    case PIXELFORMAT_UNCOMPRESSED_R5G5B5A1: {
      unsigned char thresholdValue = ((threshold < 0.5f) ? 0 : 1);
      unsigned char r = (unsigned char)(round((float)color.r * 31.0f));
      unsigned char g = (unsigned char)(round((float)color.g * 31.0f));
      unsigned char b = (unsigned char)(round((float)color.b * 31.0f));
      unsigned char a = (color.a < 128) ? 0 : 1;
      for (int i = 0; i < image->width * image->height; i++) {
        if ((((unsigned short *)image->data)[i] & 0x1) <= thresholdValue) {
          ((unsigned short *)image->data)[i] =
              (unsigned short)r << 11 | (unsigned short)g << 6 |
              (unsigned short)b << 1 | (unsigned short)a;
        }
      }
    } break;
    case PIXELFORMAT_UNCOMPRESSED_R4G4B4A4: {
      unsigned char thresholdValue = (unsigned char)(threshold * 15.0f);
      unsigned char r = (unsigned char)(round((float)color.r * 15.0f));
      unsigned char g = (unsigned char)(round((float)color.g * 15.0f));
      unsigned char b = (unsigned char)(round((float)color.b * 15.0f));
      unsigned char a = (unsigned char)(round((float)color.a * 15.0f));
      for (int i = 0; i < image->width * image->height; i++) {
        if ((((unsigned short *)image->data)[i] & 0x000f) <= thresholdValue) {
          ((unsigned short *)image->data)[i] =
              (unsigned short)r << 12 | (unsigned short)g << 8 |
              (unsigned short)b << 4 | (unsigned short)a;
        }
      }
    } break;
    case PIXELFORMAT_UNCOMPRESSED_R8G8B8A8: {
      unsigned char thresholdValue = (unsigned char)(threshold * 255.0f);
      for (int i = 3; i < image->width * image->height * 4; i += 4) {
        if (((unsigned char *)image->data)[i] <= thresholdValue) {
          ((unsigned char *)image->data)[i - 3] = color.r;
          ((unsigned char *)image->data)[i - 2] = color.g;
          ((unsigned char *)image->data)[i - 1] = color.b;
          ((unsigned char *)image->data)[i] = color.a;
        }
      }
    } break;
    case PIXELFORMAT_UNCOMPRESSED_R32G32B32A32: {
      for (int i = 3; i < image->width * image->height * 4; i += 4) {
        if (((float *)image->data)[i] <= threshold) {
          ((float *)image->data)[i - 3] = (float)color.r / 255.0f;
          ((float *)image->data)[i - 2] = (float)color.g / 255.0f;
          ((float *)image->data)[i - 1] = (float)color.b / 255.0f;
          ((float *)image->data)[i] = (float)color.a / 255.0f;
        }
      }
    } break;
    case PIXELFORMAT_UNCOMPRESSED_R16G16B16A16: {
      for (int i = 3; i < image->width * image->height * 4; i += 4) {
        if (HalfToFloat(((unsigned short *)image->data)[i]) <= threshold) {
          ((unsigned short *)image->data)[i - 3] = FloatToHalf((float)color.r / 255.0f);
          ((unsigned short *)image->data)[i - 2] = FloatToHalf((float)color.g / 255.0f);
          ((unsigned short *)image->data)[i - 1] = FloatToHalf((float)color.b / 255.0f);
          ((unsigned short *)image->data)[i] = FloatToHalf((float)color.a / 255.0f);
        }
      }
    } break;
    default:
      break;
    }
  }
}

static inline void ImageAlphaPremultiply(Image *image) {
  if ((image->data == NULL) || (image->width == 0) || (image->height == 0)) {
    return;
  }
  float alpha = 0.0f;
  Color *pixels = LoadImageColors(*image);
  for (int i = 0; i < image->width * image->height; i++) {
    if (pixels[i].a == 0) {
      pixels[i].r = 0;
      pixels[i].g = 0;
      pixels[i].b = 0;
    } else if (pixels[i].a < 255) {
      alpha = (float)pixels[i].a / 255.0f;
      pixels[i].r = (unsigned char)((float)pixels[i].r * alpha);
      pixels[i].g = (unsigned char)((float)pixels[i].g * alpha);
      pixels[i].b = (unsigned char)((float)pixels[i].b * alpha);
    }
  }
  free(image->data);
  int format = image->format;
  image->data = pixels;
  image->format = PIXELFORMAT_UNCOMPRESSED_R8G8B8A8;
  ImageFormat(image, format);
}

static inline void ImageColorBrightness(Image *image, int brightness) {
  if ((image->data == NULL) || (image->width == 0) || (image->height == 0)) {
    return;
  }
  if (brightness < -255) {
    brightness = -255;
  }
  if (brightness > 255) {
    brightness = 255;
  }
  Color *pixels = LoadImageColors(*image);
  for (int i = 0; i < image->width * image->height; i++) {
    int cR = pixels[i].r + brightness;
    int cG = pixels[i].g + brightness;
    int cB = pixels[i].b + brightness;
    if (cR < 0) {
      cR = 1;
    }
    if (cR > 255) {
      cR = 255;
    }
    if (cG < 0) {
      cG = 1;
    }
    if (cG > 255) {
      cG = 255;
    }
    if (cB < 0) {
      cB = 1;
    }
    if (cB > 255) {
      cB = 255;
    }
    pixels[i].r = (unsigned char)cR;
    pixels[i].g = (unsigned char)cG;
    pixels[i].b = (unsigned char)cB;
  }
  int format = image->format;
  free(image->data);
  image->data = pixels;
  image->format = PIXELFORMAT_UNCOMPRESSED_R8G8B8A8;
  ImageFormat(image, format);
}

static inline void ImageColorContrast(Image *image, int contrast) {
  if ((image->data == NULL) || (image->width == 0) || (image->height == 0)) {
    return;
  }
  if (contrast < -100) {
    contrast = -100;
  }
  if (contrast > 100) {
    contrast = 100;
  }
  float factor = (float)(100.0f + contrast) / 100.0f;
  factor *= factor;
  Color *pixels = LoadImageColors(*image);
  for (int i = 0; i < image->width * image->height; i++) {
    float pR = (float)pixels[i].r / 255.0f;
    pR -= 0.5f;
    pR *= factor;
    pR += 0.5f;
    pR *= 255;
    if (pR < 0) {
      pR = 0;
    }
    if (pR > 255) {
      pR = 255;
    }
    float pG = (float)pixels[i].g / 255.0f;
    pG -= 0.5f;
    pG *= factor;
    pG += 0.5f;
    pG *= 255;
    if (pG < 0) {
      pG = 0;
    }
    if (pG > 255) {
      pG = 255;
    }
    float pB = (float)pixels[i].b / 255.0f;
    pB -= 0.5f;
    pB *= factor;
    pB += 0.5f;
    pB *= 255;
    if (pB < 0) {
      pB = 0;
    }
    if (pB > 255) {
      pB = 255;
    }
    pixels[i].r = (unsigned char)pR;
    pixels[i].g = (unsigned char)pG;
    pixels[i].b = (unsigned char)pB;
  }
  int format = image->format;
  free(image->data);
  image->data = pixels;
  image->format = PIXELFORMAT_UNCOMPRESSED_R8G8B8A8;
  ImageFormat(image, format);
}

static inline void ImageResizeCanvas(Image *image, int newWidth, int newHeight,
                                     int offsetX, int offsetY, Color fill) {
  if ((image->data == NULL) || (image->width == 0) || (image->height == 0)) {
    return;
  }
  if (image->format < 14) {
    if ((newWidth != image->width) || (newHeight != image->height)) {
      Rectangle srcRec = {0, 0, (float)image->width, (float)image->height};
      Vector2 dstPos = {(float)offsetX, (float)offsetY};
      if (offsetX < 0) {
        srcRec.x = (float)-offsetX;
        srcRec.width += (float)offsetX;
        dstPos.x = 0;
      } else if ((offsetX + image->width) > newWidth) {
        srcRec.width = (float)(newWidth - offsetX);
      }
      if (offsetY < 0) {
        srcRec.y = (float)-offsetY;
        srcRec.height += (float)offsetY;
        dstPos.y = 0;
      } else if ((offsetY + image->height) > newHeight) {
        srcRec.height = (float)(newHeight - offsetY);
      }
      if (newWidth < srcRec.width) {
        srcRec.width = (float)newWidth;
      }
      if (newHeight < srcRec.height) {
        srcRec.height = (float)newHeight;
      }
      int bytesPerPixel = GetPixelDataSize(1, 1, image->format);
      unsigned char *resizedData =
          (unsigned char *)calloc(newWidth * newHeight * bytesPerPixel, 1);
      SetPixelColor(resizedData, fill, image->format);
      for (int x = 1; x < newWidth; x++) {
        memcpy(resizedData + x * bytesPerPixel, resizedData, bytesPerPixel);
      }
      for (int y = 1; y < newHeight; y++) {
        memcpy(resizedData + y * newWidth * bytesPerPixel, resizedData,
               newWidth * bytesPerPixel);
      }
      int dstOffsetSize = ((int)dstPos.y * newWidth + (int)dstPos.x) * bytesPerPixel;
      for (int y = 0; y < (int)srcRec.height; y++) {
        memcpy(resizedData + dstOffsetSize,
               ((unsigned char *)image->data) +
                   ((y + (int)srcRec.y) * image->width + (int)srcRec.x) * bytesPerPixel,
               (int)srcRec.width * bytesPerPixel);
        dstOffsetSize += (newWidth * bytesPerPixel);
      }
      free(image->data);
      image->data = resizedData;
      image->width = newWidth;
      image->height = newHeight;
    }
  }
}

static inline void ImageToPOT(Image *image, Color fill) {
  if ((image->data == NULL) || (image->width == 0) || (image->height == 0)) {
    return;
  }
  int potWidth = (int)pow(2, ceil(log((float)image->width) / log(2)));
  int potHeight = (int)pow(2, ceil(log((float)image->height) / log(2)));
  if ((potWidth != image->width) || (potHeight != image->height)) {
    ImageResizeCanvas(image, potWidth, potHeight, 0, 0, fill);
  }
}

static inline void ImageDrawLineEx(Image *dst, Vector2 start, Vector2 end, int thick,
                                   Color color) {
  int x1 = (int)(start.x + 0.5f);
  int y1 = (int)(start.y + 0.5f);
  int x2 = (int)(end.x + 0.5f);
  int y2 = (int)(end.y + 0.5f);
  int dx = x2 - x1;
  int dy = y2 - y1;
  if ((dx != 0) && (abs(dy / dx) < 1)) {
    int wy = thick - 1;
    for (int i = 0; i <= ((wy + 1) / 2); i++) {
      ImageDrawLine(dst, x1, y1 + i, x2, y2 + i, color);
    }
    for (int i = 1; i <= (wy / 2); i++) {
      ImageDrawLine(dst, x1, y1 - i, x2, y2 - i, color);
    }
  } else if (dy != 0) {
    int wx = thick - 1;
    for (int i = 0; i <= ((wx + 1) / 2); i++) {
      ImageDrawLine(dst, x1 + i, y1, x2 + i, y2, color);
    }
    for (int i = 1; i <= (wx / 2); i++) {
      ImageDrawLine(dst, x1 - i, y1, x2 - i, y2, color);
    }
  }
}

static inline void ImageDrawTriangle(Image *dst, Vector2 v1, Vector2 v2, Vector2 v3,
                                     Color color) {
  int xMin = (int)((v1.x < v2.x) ? ((v1.x < v3.x) ? v1.x : v3.x)
                                 : ((v2.x < v3.x) ? v2.x : v3.x));
  int yMin = (int)((v1.y < v2.y) ? ((v1.y < v3.y) ? v1.y : v3.y)
                                 : ((v2.y < v3.y) ? v2.y : v3.y));
  int xMax = (int)((v1.x > v2.x) ? ((v1.x > v3.x) ? v1.x : v3.x)
                                 : ((v2.x > v3.x) ? v2.x : v3.x));
  int yMax = (int)((v1.y > v2.y) ? ((v1.y > v3.y) ? v1.y : v3.y)
                                 : ((v2.y > v3.y) ? v2.y : v3.y));
  if (xMin < 0) {
    xMin = 0;
  }
  if (yMin < 0) {
    yMin = 0;
  }
  if (xMax > dst->width) {
    xMax = dst->width;
  }
  if (yMax > dst->height) {
    yMax = dst->height;
  }
  float signedArea = (v2.x - v1.x) * (v3.y - v1.y) - (v3.x - v1.x) * (v2.y - v1.y);
  bool isBackFace = (signedArea > 0);
  int w1XStep = (int)(v3.y - v2.y), w1YStep = (int)(v2.x - v3.x);
  int w2XStep = (int)(v1.y - v3.y), w2YStep = (int)(v3.x - v1.x);
  int w3XStep = (int)(v2.y - v1.y), w3YStep = (int)(v1.x - v2.x);
  if (isBackFace) {
    w1XStep = -w1XStep, w1YStep = -w1YStep;
    w2XStep = -w2XStep, w2YStep = -w2YStep;
    w3XStep = -w3XStep, w3YStep = -w3YStep;
  }
  int w1Row = (int)((xMin - v2.x) * w1XStep + w1YStep * (yMin - v2.y));
  int w2Row = (int)((xMin - v3.x) * w2XStep + w2YStep * (yMin - v3.y));
  int w3Row = (int)((xMin - v1.x) * w3XStep + w3YStep * (yMin - v1.y));
  for (int y = yMin; y <= yMax; y++) {
    int w1 = w1Row;
    int w2 = w2Row;
    int w3 = w3Row;
    for (int x = xMin; x <= xMax; x++) {
      if ((w1 | w2 | w3) >= 0) {
        ImageDrawPixel(dst, x, y, color);
      }
      w1 += w1XStep;
      w2 += w2XStep;
      w3 += w3XStep;
    }
    w1Row += w1YStep;
    w2Row += w2YStep;
    w3Row += w3YStep;
  }
}

static inline void ImageDrawTriangleGradient(Image *dst, Vector2 v1, Vector2 v2,
                                             Vector2 v3, Color c1, Color c2, Color c3) {
  int xMin = (int)((v1.x < v2.x) ? ((v1.x < v3.x) ? v1.x : v3.x)
                                 : ((v2.x < v3.x) ? v2.x : v3.x));
  int yMin = (int)((v1.y < v2.y) ? ((v1.y < v3.y) ? v1.y : v3.y)
                                 : ((v2.y < v3.y) ? v2.y : v3.y));
  int xMax = (int)((v1.x > v2.x) ? ((v1.x > v3.x) ? v1.x : v3.x)
                                 : ((v2.x > v3.x) ? v2.x : v3.x));
  int yMax = (int)((v1.y > v2.y) ? ((v1.y > v3.y) ? v1.y : v3.y)
                                 : ((v2.y > v3.y) ? v2.y : v3.y));
  if (xMin < 0) {
    xMin = 0;
  }
  if (yMin < 0) {
    yMin = 0;
  }
  if (xMax > dst->width) {
    xMax = dst->width;
  }
  if (yMax > dst->height) {
    yMax = dst->height;
  }
  float signedArea = (v2.x - v1.x) * (v3.y - v1.y) - (v3.x - v1.x) * (v2.y - v1.y);
  bool isBackFace = (signedArea > 0);
  int w1XStep = (int)(v3.y - v2.y), w1YStep = (int)(v2.x - v3.x);
  int w2XStep = (int)(v1.y - v3.y), w2YStep = (int)(v3.x - v1.x);
  int w3XStep = (int)(v2.y - v1.y), w3YStep = (int)(v1.x - v2.x);
  if (isBackFace) {
    w1XStep = -w1XStep, w1YStep = -w1YStep;
    w2XStep = -w2XStep, w2YStep = -w2YStep;
    w3XStep = -w3XStep, w3YStep = -w3YStep;
  }
  int w1Row = (int)((xMin - v2.x) * w1XStep + w1YStep * (yMin - v2.y));
  int w2Row = (int)((xMin - v3.x) * w2XStep + w2YStep * (yMin - v3.y));
  int w3Row = (int)((xMin - v1.x) * w3XStep + w3YStep * (yMin - v1.y));
  float wInvSum = 255.0f / (w1Row + w2Row + w3Row);
  for (int y = yMin; y <= yMax; y++) {
    int w1 = w1Row;
    int w2 = w2Row;
    int w3 = w3Row;
    for (int x = xMin; x <= xMax; x++) {
      if ((w1 | w2 | w3) >= 0) {
        unsigned char aW1 = (unsigned char)((float)w1 * wInvSum);
        unsigned char aW2 = (unsigned char)((float)w2 * wInvSum);
        unsigned char aW3 = (unsigned char)((float)w3 * wInvSum);
        Color finalColor = {0};
        finalColor.r = (c1.r * aW1 + c2.r * aW2 + c3.r * aW3) / 255;
        finalColor.g = (c1.g * aW1 + c2.g * aW2 + c3.g * aW3) / 255;
        finalColor.b = (c1.b * aW1 + c2.b * aW2 + c3.b * aW3) / 255;
        finalColor.a = (c1.a * aW1 + c2.a * aW2 + c3.a * aW3) / 255;
        ImageDrawPixel(dst, x, y, finalColor);
      }
      w1 += w1XStep;
      w2 += w2XStep;
      w3 += w3XStep;
    }
    w1Row += w1YStep;
    w2Row += w2YStep;
    w3Row += w3YStep;
  }
}

static inline void ImageDrawTriangleLines(Image *dst, Vector2 v1, Vector2 v2,
                                          Vector2 v3, Color color) {
  ImageDrawLine(dst, (int)v1.x, (int)v1.y, (int)v2.x, (int)v2.y, color);
  ImageDrawLine(dst, (int)v2.x, (int)v2.y, (int)v3.x, (int)v3.y, color);
  ImageDrawLine(dst, (int)v3.x, (int)v3.y, (int)v1.x, (int)v1.y, color);
}

static inline void ImageDrawTriangleFan(Image *dst, const Vector2 *points,
                                        int pointCount, Color color) {
  if (pointCount >= 3) {
    for (int i = 1; i < pointCount - 1; i++) {
      ImageDrawTriangle(dst, points[0], points[i], points[i + 1], color);
    }
  }
}

static inline void ImageDrawTriangleStrip(Image *dst, const Vector2 *points,
                                          int pointCount, Color color) {
  if (pointCount >= 3) {
    for (int i = 2; i < pointCount; i++) {
      if ((i % 2) == 0) {
        ImageDrawTriangle(dst, points[i], points[i - 2], points[i - 1], color);
      } else {
        ImageDrawTriangle(dst, points[i], points[i - 1], points[i - 2], color);
      }
    }
  }
}

static inline void ImageDrawRectanglePro(Image *dst, Rectangle rec, Vector2 origin,
                                         float rotation, Color color) {
  if ((dst == NULL) || (dst->data == NULL) || (rec.width <= 0) || (rec.height <= 0)) {
    return;
  }
  float cosAngle = cos(rotation * DEG2RAD);
  float sinAngle = sin(rotation * DEG2RAD);
  float ox = rec.x + origin.x;
  float oy = rec.y + origin.y;
  float x1 = -origin.x;
  float y1 = -origin.y;
  float x2 = rec.width - origin.x;
  float y2 = rec.height - origin.y;
  float cornersX[4] = {x1, x2, x2, x1};
  float cornersY[4] = {y1, y1, y2, y2};
  float minX = 65536;
  float minY = 65536;
  float maxX = -65536;
  float maxY = -65536;
  for (int i = 0; i < 4; i++) {
    float rx = cornersX[i] * cosAngle - cornersY[i] * sinAngle;
    float ry = cornersX[i] * sinAngle + cornersY[i] * cosAngle;
    rx += ox;
    ry += oy;
    if (rx < minX) {
      minX = rx;
    }
    if (ry < minY) {
      minY = ry;
    }
    if (rx > maxX) {
      maxX = rx;
    }
    if (ry > maxY) {
      maxY = ry;
    }
  }
  int x0 = (int)floor(minX);
  int y0 = (int)floor(minY);
  int xEnd = (int)ceil(maxX);
  int yEnd = (int)ceil(maxY);
  if (x0 < 0) {
    x0 = 0;
  }
  if (y0 < 0) {
    y0 = 0;
  }
  if (xEnd > dst->width) {
    xEnd = dst->width;
  }
  if (yEnd > dst->height) {
    yEnd = dst->height;
  }
  if ((x0 >= xEnd) || (y0 >= yEnd)) {
    return;
  }
  for (int y = y0; y < yEnd; y++) {
    for (int x = x0; x < xEnd; x++) {
      float px = x + 0.5f - ox;
      float py = y + 0.5f - oy;
      float localX = px * cosAngle + py * sinAngle;
      float localY = -px * sinAngle + py * cosAngle;
      if ((localX >= -origin.x) && (localX < (rec.width - origin.x)) &&
          (localY >= -origin.y) && (localY < (rec.height - origin.y))) {
        ImageDrawPixel(dst, x, y, color);
      }
    }
  }
}

static inline void ImageDrawRectangleGradientEx(Image *dst, Rectangle rec, Color col1,
                                                Color col2, Color col3, Color col4) {
  if ((dst == NULL) || (dst->data == NULL) || (rec.width <= 0) || (rec.height <= 0)) {
    return;
  }
  int x0 = (int)floor(rec.x);
  int y0 = (int)floor(rec.y);
  int x1 = (int)ceil(rec.x + rec.width);
  int y1 = (int)ceil(rec.y + rec.height);
  if (x0 < 0) {
    x0 = 0;
  }
  if (y0 < 0) {
    y0 = 0;
  }
  if (x1 > dst->width) {
    x1 = dst->width;
  }
  if (y1 > dst->height) {
    y1 = dst->height;
  }
  if ((x0 >= x1) || (y0 >= y1)) {
    return;
  }
  for (int y = y0; y < y1; y++) {
    float ty = (y - rec.y) / rec.height;
    if (ty < 0.0f) {
      ty = 0.0f;
    }
    if (ty > 1.0f) {
      ty = 1.0f;
    }
    for (int x = x0; x < x1; x++) {
      float tx = (x - rec.x) / rec.width;
      if (tx < 0.0f) {
        tx = 0.0f;
      }
      if (tx > 1.0f) {
        tx = 1.0f;
      }
      float w1 = (1.0f - tx) * (1.0f - ty);
      float w2 = (1.0f - tx) * ty;
      float w3 = tx * ty;
      float w4 = tx * (1.0f - ty);
      Color color = {
          (unsigned char)(col1.r * w1 + col2.r * w2 + col3.r * w3 + col4.r * w4),
          (unsigned char)(col1.g * w1 + col2.g * w2 + col3.g * w3 + col4.g * w4),
          (unsigned char)(col1.b * w1 + col2.b * w2 + col3.b * w3 + col4.b * w4),
          (unsigned char)(col1.a * w1 + col2.a * w2 + col3.a * w3 + col4.a * w4)};
      ImageDrawPixel(dst, x, y, color);
    }
  }
}

static inline void ImageDrawCircle(Image *dst, int centerX, int centerY, int radius,
                                   Color color) {
  int x = 0;
  int y = radius;
  int decesionParameter = 3 - 2 * radius;
  while (y >= x) {
    ImageDrawRectangle(dst, centerX - x, centerY + y, x * 2 + 1, 1, color);
    ImageDrawRectangle(dst, centerX - x, centerY - y, x * 2 + 1, 1, color);
    ImageDrawRectangle(dst, centerX - y, centerY + x, y * 2 + 1, 1, color);
    ImageDrawRectangle(dst, centerX - y, centerY - x, y * 2 + 1, 1, color);
    x++;
    if (decesionParameter > 0) {
      y--;
      decesionParameter = decesionParameter + 4 * (x - y) + 10;
    } else {
      decesionParameter = decesionParameter + 4 * x + 6;
    }
  }
}

static inline void ImageDrawCircleV(Image *dst, Vector2 center, int radius,
                                    Color color) {
  ImageDrawCircle(dst, (int)center.x, (int)center.y, radius, color);
}

static inline void ImageDrawCircleLines(Image *dst, int centerX, int centerY,
                                        int radius, Color color) {
  int x = 0;
  int y = radius;
  int decesionParameter = 3 - 2 * radius;
  while (y >= x) {
    ImageDrawPixel(dst, centerX + x, centerY + y, color);
    ImageDrawPixel(dst, centerX - x, centerY + y, color);
    ImageDrawPixel(dst, centerX + x, centerY - y, color);
    ImageDrawPixel(dst, centerX - x, centerY - y, color);
    ImageDrawPixel(dst, centerX + y, centerY + x, color);
    ImageDrawPixel(dst, centerX - y, centerY + x, color);
    ImageDrawPixel(dst, centerX + y, centerY - x, color);
    ImageDrawPixel(dst, centerX - y, centerY - x, color);
    x++;
    if (decesionParameter > 0) {
      y--;
      decesionParameter = decesionParameter + 4 * (x - y) + 10;
    } else {
      decesionParameter = decesionParameter + 4 * x + 6;
    }
  }
}

static inline void ImageDrawCircleLinesV(Image *dst, Vector2 center, int radius,
                                         Color color) {
  ImageDrawCircleLines(dst, (int)center.x, (int)center.y, radius, color);
}

static inline void ImageDrawCircleGradient(Image *dst, Vector2 center, float radius,
                                           Color inner, Color outer) {
  if ((dst == NULL) || (dst->data == NULL) || (radius <= 0.0f)) {
    return;
  }
  int x0 = (int)floor(center.x - radius);
  int y0 = (int)floor(center.y - radius);
  int x1 = (int)ceil(center.x + radius);
  int y1 = (int)ceil(center.y + radius);
  if (x0 < 0) {
    x0 = 0;
  }
  if (y0 < 0) {
    y0 = 0;
  }
  if (x1 > dst->width) {
    x1 = dst->width;
  }
  if (y1 > dst->height) {
    y1 = dst->height;
  }
  if ((x0 >= x1) || (y0 >= y1)) {
    return;
  }
  float radiusSq = radius * radius;
  for (int y = y0; y < y1; y++) {
    for (int x = x0; x < x1; x++) {
      float dx = (x + 0.5f) - center.x;
      float dy = (y + 0.5f) - center.y;
      float distSq = dx * dx + dy * dy;
      if (distSq > radiusSq) {
        continue;
      }
      float t = sqrt(distSq) / radius;
      Color color = {(unsigned char)(inner.r + (outer.r - inner.r) * t),
                     (unsigned char)(inner.g + (outer.g - inner.g) * t),
                     (unsigned char)(inner.b + (outer.b - inner.b) * t),
                     (unsigned char)(inner.a + (outer.a - inner.a) * t)};
      ImageDrawPixel(dst, x, y, color);
    }
  }
}

static inline void ImageDrawImage(Image *dst, Image src, int posX, int posY,
                                  Color tint) {
  Rectangle srcRec = {0.0f, 0.0f, (float)src.width, (float)src.height};
  Rectangle dstRec = {(float)posX, (float)posY, srcRec.width, srcRec.height};
  ImageDrawImagePro(dst, src, srcRec, dstRec, (Vector2){0}, 0.0f, tint);
}

static inline void ImageDrawImageEx(Image *dst, Image src, Vector2 position,
                                    float rotation, float scale, Color tint) {
  if ((dst == NULL) || (dst->data == NULL) || (dst->width <= 0) || (dst->height <= 0) ||
      (src.width <= 0) || (src.height <= 0)) {
    return;
  }
  float cosA = cos(rotation * DEG2RAD);
  float sinA = sin(rotation * DEG2RAD);
  float cornersX[4] = {0.0f, src.width * scale, src.width * scale, 0.0f};
  float cornersY[4] = {0.0f, 0.0f, src.height * scale, src.height * scale};
  float minX = 65536;
  float minY = 65536;
  float maxX = -65536;
  float maxY = -65536;
  for (int i = 0; i < 4; i++) {
    float rx = cornersX[i] * cosA - cornersY[i] * sinA;
    float ry = cornersX[i] * sinA + cornersY[i] * cosA;
    rx += position.x;
    ry += position.y;
    if (rx < minX) {
      minX = rx;
    }
    if (ry < minY) {
      minY = ry;
    }
    if (rx > maxX) {
      maxX = rx;
    }
    if (ry > maxY) {
      maxY = ry;
    }
  }
  int x0 = (int)floor(minX);
  int y0 = (int)floor(minY);
  int x1 = (int)ceil(maxX);
  int y1 = (int)ceil(maxY);
  if (x0 < 0) {
    x0 = 0;
  }
  if (y0 < 0) {
    y0 = 0;
  }
  if (x1 > dst->width) {
    x1 = dst->width;
  }
  if (y1 > dst->height) {
    y1 = dst->height;
  }
  if ((x0 >= x1) || (y0 >= y1)) {
    return;
  }
  for (int y = y0; y < y1; y++) {
    for (int x = x0; x < x1; x++) {
      float dx = (x + 0.5f) - position.x;
      float dy = (y + 0.5f) - position.y;
      float sx = dx * cosA + dy * sinA;
      float sy = -dx * sinA + dy * cosA;
      sx /= scale;
      sy /= scale;
      if ((sx < 0.0f) || (sy < 0.0f) || (sx >= src.width) || (sy >= src.height)) {
        continue;
      }
      int srcX = (int)sx;
      int srcY = (int)sy;
      Color srcColor = GetImageColor(src, srcX, srcY);
      if (srcColor.a == 0) {
        continue;
      }
      Color dstColor = GetImageColor(*dst, x, y);
      ImageDrawPixel(dst, x, y, ColorAlphaBlend(dstColor, srcColor, tint));
    }
  }
}

static inline void ImageDrawImageRec(Image *dst, Image src, Rectangle srcRec,
                                     Vector2 position, Color tint) {
  Rectangle dstRec = {position.x, position.y, srcRec.width, srcRec.height};
  ImageDrawImagePro(dst, src, srcRec, dstRec, (Vector2){0}, 0.0f, tint);
}

static inline void ImageDrawImagePro(Image *dst, Image src, Rectangle srcRec,
                                     Rectangle dstRec, Vector2 origin, float rotation,
                                     Color tint) {
  if ((dst == NULL) || (dst->data == NULL) || (dst->width == 0) || (dst->height == 0) ||
      (src.data == NULL) || (src.width == 0) || (src.height == 0)) {
    return;
  }
  if (dst->format < 14) {
    Image srcMod = {0};
    Image *srcPtr = &src;
    bool useSrcMod = false;
    if (srcRec.x < 0) {
      srcRec.width += srcRec.x;
      srcRec.x = 0;
    }
    if (srcRec.y < 0) {
      srcRec.height += srcRec.y;
      srcRec.y = 0;
    }
    if ((srcRec.x + srcRec.width) > src.width) {
      srcRec.width = src.width - srcRec.x;
    }
    if ((srcRec.y + srcRec.height) > src.height) {
      srcRec.height = src.height - srcRec.y;
    }
    if (((int)srcRec.width != (int)dstRec.width) ||
        ((int)srcRec.height != (int)dstRec.height)) {
      srcMod = ImageFromImage(src, srcRec);
      ImageResize(&srcMod, (int)dstRec.width, (int)dstRec.height);
      srcRec = (Rectangle){0, 0, (float)srcMod.width, (float)srcMod.height};
      srcPtr = &srcMod;
      useSrcMod = true;
    }
    if (dstRec.x < 0) {
      srcRec.x -= dstRec.x;
      srcRec.width += dstRec.x;
      dstRec.x = 0;
    } else if ((dstRec.x + srcRec.width) > dst->width) {
      srcRec.width = dst->width - dstRec.x;
    }
    if (dstRec.y < 0) {
      srcRec.y -= dstRec.y;
      srcRec.height += dstRec.y;
      dstRec.y = 0;
    } else if ((dstRec.y + srcRec.height) > dst->height) {
      srcRec.height = dst->height - dstRec.y;
    }
    if (dst->width < srcRec.width) {
      srcRec.width = (float)dst->width;
    }
    if (dst->height < srcRec.height) {
      srcRec.height = (float)dst->height;
    }
    Color colSrc = {0};
    Color colDst = {0};
    Color colBlend = {0};
    bool blendRequired = true;
    if ((tint.a == 255) && ((srcPtr->format == PIXELFORMAT_UNCOMPRESSED_GRAYSCALE) ||
                            (srcPtr->format == PIXELFORMAT_UNCOMPRESSED_R5G6B5) ||
                            (srcPtr->format == PIXELFORMAT_UNCOMPRESSED_R8G8B8) ||
                            (srcPtr->format == PIXELFORMAT_UNCOMPRESSED_R32) ||
                            (srcPtr->format == PIXELFORMAT_UNCOMPRESSED_R32G32B32) ||
                            (srcPtr->format == PIXELFORMAT_UNCOMPRESSED_R16) ||
                            (srcPtr->format == PIXELFORMAT_UNCOMPRESSED_R16G16B16))) {
      blendRequired = false;
    }
    int strideDst = GetPixelDataSize(dst->width, 1, dst->format);
    int bytesPerPixelDst = strideDst / (dst->width);
    int strideSrc = GetPixelDataSize(srcPtr->width, 1, srcPtr->format);
    int bytesPerPixelSrc = strideSrc / (srcPtr->width);
    unsigned char *pSrcBase =
        (unsigned char *)srcPtr->data +
        ((int)srcRec.y * srcPtr->width + (int)srcRec.x) * bytesPerPixelSrc;
    unsigned char *pDstBase =
        (unsigned char *)dst->data +
        ((int)dstRec.y * dst->width + (int)dstRec.x) * bytesPerPixelDst;
    for (int y = 0; y < (int)srcRec.height; y++) {
      unsigned char *pSrc = pSrcBase;
      unsigned char *pDst = pDstBase;
      if (!blendRequired && (srcPtr->format == dst->format)) {
        memcpy(pDst, pSrc, (int)(srcRec.width) * bytesPerPixelSrc);
      } else {
        for (int x = 0; x < (int)srcRec.width; x++) {
          colSrc = GetPixelColor(pSrc, srcPtr->format);
          colDst = GetPixelColor(pDst, dst->format);
          if (blendRequired) {
            colBlend = ColorAlphaBlend(colDst, colSrc, tint);
          } else {
            colBlend = colSrc;
          }
          SetPixelColor(pDst, colBlend, dst->format);
          pDst += bytesPerPixelDst;
          pSrc += bytesPerPixelSrc;
        }
      }
      pSrcBase += strideSrc;
      pDstBase += strideDst;
    }
    if (useSrcMod) {
      UnloadImage(srcMod);
    }
    if ((dst->mipmaps > 1) && (src.mipmaps > 1)) {
      Image mipmapDst = *dst;
      mipmapDst.data =
          (char *)mipmapDst.data +
          GetPixelDataSize(mipmapDst.width, mipmapDst.height, mipmapDst.format);
      mipmapDst.width /= 2;
      mipmapDst.height /= 2;
      mipmapDst.mipmaps--;
      Image mipmapSrc = src;
      mipmapSrc.data =
          (char *)mipmapSrc.data +
          GetPixelDataSize(mipmapSrc.width, mipmapSrc.height, mipmapSrc.format);
      mipmapSrc.width /= 2;
      mipmapSrc.height /= 2;
      mipmapSrc.mipmaps--;
      Rectangle mipmapSrcRec = srcRec;
      mipmapSrcRec.width /= 2;
      mipmapSrcRec.height /= 2;
      mipmapSrcRec.x /= 2;
      mipmapSrcRec.y /= 2;
      Rectangle mipmapDstRec = dstRec;
      mipmapDstRec.width /= 2;
      mipmapDstRec.height /= 2;
      mipmapDstRec.x /= 2;
      mipmapDstRec.y /= 2;
      ImageDrawImagePro(&mipmapDst, mipmapSrc, mipmapSrcRec, mipmapDstRec, (Vector2){0},
                        0.0f, tint);
    }
  }
}

static inline void ImageKernelConvolution(Image *image, const float *kernel,
                                          int kernelSize) {
  if ((image->data == NULL) || (image->width == 0) || (image->height == 0) ||
      kernel == NULL) {
    return;
  }
  int kernelWidth = (int)sqrt((float)kernelSize);
  if (kernelWidth * kernelWidth != kernelSize) {
    return;
  }
  Color *pixels = LoadImageColors(*image);
  Color *result = (Color *)malloc((image->height) * (image->width) * sizeof(Color));
  int startRange = 0, endRange = 0;
  if (kernelWidth % 2 == 0) {
    startRange = -kernelWidth / 2;
    endRange = kernelWidth / 2;
  } else {
    startRange = -kernelWidth / 2;
    endRange = kernelWidth / 2 + 1;
  }
  for (int x = 0; x < image->height; x++) {
    for (int y = 0; y < image->width; y++) {
      float rRes = 0.0f;
      float gRes = 0.0f;
      float bRes = 0.0f;
      float aRes = 0.0f;
      for (int xk = startRange; xk < endRange; xk++) {
        int row = x + xk;
        if (row < 0) {
          row = 0;
        }
        if (row > (image->height - 1)) {
          row = image->height - 1;
        }
        for (int yk = startRange; yk < endRange; yk++) {
          int col = y + yk;
          if (col < 0) {
            col = 0;
          }
          if (col > (image->width - 1)) {
            col = image->width - 1;
          }
          int xkabs = xk + kernelWidth / 2;
          int ykabs = yk + kernelWidth / 2;
          int imgindex = image->width * row + col;
          rRes += ((float)pixels[imgindex].r) / 255.0f *
                  kernel[kernelWidth * xkabs + ykabs];
          gRes += ((float)pixels[imgindex].g) / 255.0f *
                  kernel[kernelWidth * xkabs + ykabs];
          bRes += ((float)pixels[imgindex].b) / 255.0f *
                  kernel[kernelWidth * xkabs + ykabs];
          aRes += ((float)pixels[imgindex].a) / 255.0f *
                  kernel[kernelWidth * xkabs + ykabs];
        }
      }
      if (rRes < 0.0f) {
        rRes = 0.0f;
      }
      if (gRes < 0.0f) {
        gRes = 0.0f;
      }
      if (bRes < 0.0f) {
        bRes = 0.0f;
      }
      if (aRes < 0.0f) {
        aRes = 0.0f;
      }
      if (rRes > 1.0f) {
        rRes = 1.0f;
      }
      if (gRes > 1.0f) {
        gRes = 1.0f;
      }
      if (bRes > 1.0f) {
        bRes = 1.0f;
      }
      if (aRes > 1.0f) {
        aRes = 1.0f;
      }
      result[image->width * x + y].r = (unsigned char)(rRes * 255.0f);
      result[image->width * x + y].g = (unsigned char)(gRes * 255.0f);
      result[image->width * x + y].b = (unsigned char)(bRes * 255.0f);
      result[image->width * x + y].a = (unsigned char)(aRes * 255.0f);
    }
  }
  int format = image->format;
  free(image->data);
  free(pixels);
  image->data = result;
  image->format = PIXELFORMAT_UNCOMPRESSED_R8G8B8A8;
  ImageFormat(image, format);
}

static inline void ImageBlurGaussian(Image *image, int blurSize) {
  if ((image->data == NULL) || (image->width == 0) || (image->height == 0)) {
    return;
  }
  ImageAlphaPremultiply(image);
  Color *pixels = LoadImageColors(*image);
  Vector4 *pixelsCopy1 =
      (Vector4 *)malloc((image->height) * (image->width) * sizeof(Vector4));
  Vector4 *pixelsCopy2 =
      (Vector4 *)malloc((image->height) * (image->width) * sizeof(Vector4));
  for (int i = 0; i < (image->height * image->width); i++) {
    pixelsCopy1[i].x = pixels[i].r;
    pixelsCopy1[i].y = pixels[i].g;
    pixelsCopy1[i].z = pixels[i].b;
    pixelsCopy1[i].w = pixels[i].a;
  }
  for (int j = 0; j < 4; j++) {
    for (int row = 0; row < image->height; row++) {
      float avgR = 0.0f;
      float avgG = 0.0f;
      float avgB = 0.0f;
      float avgAlpha = 0.0f;
      int convolutionSize = blurSize;
      for (int i = 0; i < blurSize; i++) {
        avgR += pixelsCopy1[row * image->width + i].x;
        avgG += pixelsCopy1[row * image->width + i].y;
        avgB += pixelsCopy1[row * image->width + i].z;
        avgAlpha += pixelsCopy1[row * image->width + i].w;
      }
      for (int x = 0; x < image->width; x++) {
        if (x - blurSize - 1 >= 0) {
          avgR -= pixelsCopy1[row * image->width + x - blurSize - 1].x;
          avgG -= pixelsCopy1[row * image->width + x - blurSize - 1].y;
          avgB -= pixelsCopy1[row * image->width + x - blurSize - 1].z;
          avgAlpha -= pixelsCopy1[row * image->width + x - blurSize - 1].w;
          convolutionSize--;
        }
        if (x + blurSize < image->width) {
          avgR += pixelsCopy1[row * image->width + x + blurSize].x;
          avgG += pixelsCopy1[row * image->width + x + blurSize].y;
          avgB += pixelsCopy1[row * image->width + x + blurSize].z;
          avgAlpha += pixelsCopy1[row * image->width + x + blurSize].w;
          convolutionSize++;
        }
        pixelsCopy2[row * image->width + x].x = avgR / convolutionSize;
        pixelsCopy2[row * image->width + x].y = avgG / convolutionSize;
        pixelsCopy2[row * image->width + x].z = avgB / convolutionSize;
        pixelsCopy2[row * image->width + x].w = avgAlpha / convolutionSize;
      }
    }
    for (int col = 0; col < image->width; col++) {
      float avgR = 0.0f;
      float avgG = 0.0f;
      float avgB = 0.0f;
      float avgAlpha = 0.0f;
      int convolutionSize = blurSize;
      for (int i = 0; i < blurSize; i++) {
        avgR += pixelsCopy2[i * image->width + col].x;
        avgG += pixelsCopy2[i * image->width + col].y;
        avgB += pixelsCopy2[i * image->width + col].z;
        avgAlpha += pixelsCopy2[i * image->width + col].w;
      }
      for (int y = 0; y < image->height; y++) {
        if (y - blurSize - 1 >= 0) {
          avgR -= pixelsCopy2[(y - blurSize - 1) * image->width + col].x;
          avgG -= pixelsCopy2[(y - blurSize - 1) * image->width + col].y;
          avgB -= pixelsCopy2[(y - blurSize - 1) * image->width + col].z;
          avgAlpha -= pixelsCopy2[(y - blurSize - 1) * image->width + col].w;
          convolutionSize--;
        }
        if (y + blurSize < image->height) {
          avgR += pixelsCopy2[(y + blurSize) * image->width + col].x;
          avgG += pixelsCopy2[(y + blurSize) * image->width + col].y;
          avgB += pixelsCopy2[(y + blurSize) * image->width + col].z;
          avgAlpha += pixelsCopy2[(y + blurSize) * image->width + col].w;
          convolutionSize++;
        }
        pixelsCopy1[y * image->width + col].x = (unsigned char)(avgR / convolutionSize);
        pixelsCopy1[y * image->width + col].y = (unsigned char)(avgG / convolutionSize);
        pixelsCopy1[y * image->width + col].z = (unsigned char)(avgB / convolutionSize);
        pixelsCopy1[y * image->width + col].w =
            (unsigned char)(avgAlpha / convolutionSize);
      }
    }
  }
  for (int i = 0; i < (image->width) * (image->height); i++) {
    if (pixelsCopy1[i].w == 0.0f) {
      pixels[i].r = 0;
      pixels[i].g = 0;
      pixels[i].b = 0;
      pixels[i].a = 0;
    } else if (pixelsCopy1[i].w <= 255.0f) {
      float alpha = pixelsCopy1[i].w / 255.0f;
      pixels[i].r = (unsigned char)fmin(pixelsCopy1[i].x / alpha, 255.0);
      pixels[i].g = (unsigned char)fmin(pixelsCopy1[i].y / alpha, 255.0);
      pixels[i].b = (unsigned char)fmin(pixelsCopy1[i].z / alpha, 255.0);
      pixels[i].a = (unsigned char)pixelsCopy1[i].w;
    }
  }
  int format = image->format;
  free(image->data);
  free(pixelsCopy1);
  free(pixelsCopy2);
  image->data = pixels;
  image->format = PIXELFORMAT_UNCOMPRESSED_R8G8B8A8;
  ImageFormat(image, format);
}

static inline void ImageRotate(Image *image, int degrees) {
  if ((image->data == NULL) || (image->width == 0) || (image->height == 0)) {
    return;
  }
  if (image->format < 14) {
    float rad = degrees * PI / 180.0f;
    float sinRadius = sin(rad);
    float cosRadius = cos(rad);
    int width = (int)(fabs(image->width * cosRadius) + fabs(image->height * sinRadius));
    int height =
        (int)(fabs(image->height * cosRadius) + fabs(image->width * sinRadius));
    int dataSize = GetPixelDataSize(width, height, image->format);
    int bytesPerPixel = GetPixelDataSize(1, 1, image->format);
    unsigned char *rotatedData = (unsigned char *)calloc(dataSize, 1);
    if (rotatedData != NULL) {
      for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
          float oldX =
              ((x - width / 2.0f) * cosRadius + (y - height / 2.0f) * sinRadius) +
              image->width / 2.0f;
          float oldY =
              ((y - height / 2.0f) * cosRadius - (x - width / 2.0f) * sinRadius) +
              image->height / 2.0f;
          if ((oldX >= 0) && (oldX < image->width) && (oldY >= 0) &&
              (oldY < image->height)) {
            int x1 = (int)floor(oldX);
            int y1 = (int)floor(oldY);
            int x2 = fmin(x1 + 1, image->width - 1);
            int y2 = fmin(y1 + 1, image->height - 1);
            float px = oldX - x1;
            float py = oldY - y1;
            for (int i = 0; i < bytesPerPixel; i++) {
              float f1 =
                  ((unsigned char *)
                       image->data)[(y1 * image->width + x1) * bytesPerPixel + i];
              float f2 =
                  ((unsigned char *)
                       image->data)[(y1 * image->width + x2) * bytesPerPixel + i];
              float f3 =
                  ((unsigned char *)
                       image->data)[(y2 * image->width + x1) * bytesPerPixel + i];
              float f4 =
                  ((unsigned char *)
                       image->data)[(y2 * image->width + x2) * bytesPerPixel + i];
              float val = f1 * (1 - px) * (1 - py) + f2 * px * (1 - py) +
                          f3 * (1 - px) * py + f4 * px * py;
              rotatedData[(y * width + x) * bytesPerPixel + i] = (unsigned char)val;
            }
          }
        }
      }
      free(image->data);
      image->data = rotatedData;
      image->width = width;
      image->height = height;
    }
  }
}
