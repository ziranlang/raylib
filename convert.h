static inline void SetPixelColor(void *dstPtr, Color color, int format);

static inline void ImageFormat(Image *im, int format) {
  if (!im || !IsImageValid(*im) || format == im->format || format > 7 || format < 1) {
    return;
  }
  int n = GetPixelDataSize(im->width, im->height, format),
      stride = GetPixelDataSize(1, 1, format);
  unsigned char *p = n ? malloc(n) : NULL;
  if (!p) {
    return;
  }
  for (int i = 0; i < im->width * im->height; i++) {
    SetPixelColor(p + stride * i, GetImageColor(*im, i % im->width, i / im->width),
                  format);
  }
  free(im->data);
  im->data = p;
  im->format = format;
  im->mipmaps = 1;
}

static inline void ImageColorGrayscale(Image *im) {
  ImageFormat(im, PIXELFORMAT_UNCOMPRESSED_GRAYSCALE);
}

static inline void ImageResize(Image *im, int w, int h) {
  if (!im || !IsImageValid(*im) || w < 1 || h < 1) {
    return;
  }
  Image out = GenImageColor(w, h, BLANK);
  if (!out.data) {
    return;
  }
  for (int y = 0; y < h; y++) {
    for (int x = 0; x < w; x++) {
      float u = zr_clamp((x + 0.5f) * im->width / w - 0.5f, 0, im->width - 1),
            v = zr_clamp((y + 0.5f) * im->height / h - 0.5f, 0, im->height - 1);
      int a = u, b = v, c = a + 1 < im->width ? a + 1 : a,
          d = b + 1 < im->height ? b + 1 : b;
      Color top = ColorLerp(GetImageColor(*im, a, b), GetImageColor(*im, c, b), u - a),
            bottom =
                ColorLerp(GetImageColor(*im, a, d), GetImageColor(*im, c, d), u - a);
      ImageDrawPixel(&out, x, y, ColorLerp(top, bottom, v - b));
    }
  }
  ImageFormat(&out, im->format);
  zr_replace_image(im, out);
}

static inline Image LoadImageRaw(const char *path, int width, int height, int format,
                                 int headerSize) {
  int bytes = zr_uncompressed_size(width, height, format), length;
  if (!bytes) {
    return (Image){0};
  }
  unsigned char *file = LoadFileData(path, &length);
  if (!file || length < bytes) {
    UnloadFileData(file);
    return (Image){0};
  }
  if (headerSize > 0 && headerSize <= length - bytes) {
    memmove(file, file + headerSize, bytes);
  }
  return (Image){file, width, height, 1, format};
}

static inline Image ImageFromChannel(Image image, int channel) {
  int count =
      GetPixelDataSize(image.width, image.height, PIXELFORMAT_UNCOMPRESSED_GRAYSCALE);
  if (!IsImageValid(image) || !count) {
    return (Image){0};
  }
  unsigned char *data = malloc(count);
  if (!data) {
    return (Image){0};
  }
  if (channel < 0 || image.format == 1 || image.format == 8 || image.format == 11) {
    channel = 0;
  }
  if (channel > 0 && image.format == 2) {
    channel = 3;
  }
  if (channel > 2 && (image.format == 3 || image.format == 4 || image.format == 9 ||
                      image.format == 12)) {
    channel = 0;
  }
  for (int i = 0; i < count; i++) {
    Color c = GetImageColor(image, i % image.width, i / image.width);
    data[i] = channel == 0 ? c.r : channel == 1 ? c.g : channel == 2 ? c.b : c.a;
  }
  return (Image){data, image.width, image.height, 1,
                 PIXELFORMAT_UNCOMPRESSED_GRAYSCALE};
}

static inline void ImageAlphaMask(Image *image, Image alphaMask) {
  if (!image || !IsImageValid(*image) || !IsImageValid(alphaMask) ||
      image->width != alphaMask.width || image->height != alphaMask.height) {
    return;
  }
  Image mask = ImageCopy(alphaMask);
  ImageColorGrayscale(&mask);
  if (mask.data && mask.format == PIXELFORMAT_UNCOMPRESSED_GRAYSCALE) {
    int format = image->format == PIXELFORMAT_UNCOMPRESSED_GRAYSCALE
                     ? PIXELFORMAT_UNCOMPRESSED_GRAY_ALPHA
                     : PIXELFORMAT_UNCOMPRESSED_R8G8B8A8;
    ImageFormat(image, format);
    if (image->format == format) {
      int stride = GetPixelDataSize(1, 1, format);
      unsigned char *data = image->data;
      for (int i = 0; i < image->width * image->height; i++) {
        data[(i + 1) * stride - 1] = ((unsigned char *)mask.data)[i];
      }
    }
  }
  UnloadImage(mask);
}

/* Floyd-Steinberg error diffusion for the packed 16-bit raylib formats. */
static inline void zr_diffuse(unsigned char *channel, int error, int weight) {
  int v = *channel + error * weight / 16;
  *channel = v > 255 ? 255 : v;
}

static inline void ImageDither(Image *image, int rBpp, int gBpp, int bBpp, int aBpp) {
  if (!image || !IsImageValid(*image)) {
    return;
  }
  int bits[4] = {rBpp, gBpp, bBpp, aBpp};
  for (int i = 0; i < 4; i++) {
    if (bits[i] < 0 || bits[i] > 8) {
      return;
    }
  }
  if (rBpp + gBpp + bBpp + aBpp > 16) {
    return;
  }
  int format = 0;
  if (rBpp == 5 && gBpp == 6 && bBpp == 5 && !aBpp) {
    format = PIXELFORMAT_UNCOMPRESSED_R5G6B5;
  }
  if (rBpp == 5 && gBpp == 5 && bBpp == 5 && aBpp == 1) {
    format = PIXELFORMAT_UNCOMPRESSED_R5G5B5A1;
  }
  if (rBpp == 4 && gBpp == 4 && bBpp == 4 && aBpp == 4) {
    format = PIXELFORMAT_UNCOMPRESSED_R4G4B4A4;
  }
  int width = image->width, height = image->height;
  Color *pixels = LoadImageColors(*image);
  if (!pixels) {
    return;
  }
  unsigned short *out = malloc(width * height * sizeof(unsigned short));
  if (!out) {
    UnloadImageColors(pixels);
    return;
  }
  for (int y = 0; y < height; y++) {
    for (int x = 0; x < width; x++) {
      int i = y * width + x;
      unsigned int packed = 0;
      for (int channel = 0; channel < 4; channel++) {
        unsigned char *p = (unsigned char *)(pixels + i) + channel;
        int shift = 8 - bits[channel], q = *p >> shift;
        packed = (packed << bits[channel]) | q;
        if (channel == 3) {
          break;
        }
        int error = *p - (q << shift);
        if (x + 1 < width) {
          zr_diffuse(p + 4, error, 7);
        }
        if (y + 1 < height) {
          if (x) {
            zr_diffuse(p + 4 * (width - 1), error, 3);
          }
          zr_diffuse(p + 4 * width, error, 5);
          if (x + 1 < width) {
            zr_diffuse(p + 4 * (width + 1), error, 1);
          }
        }
      }
      out[i] = packed;
    }
  }
  UnloadImageColors(pixels);
  free(image->data);
  image->data = out;
  image->format = format;
  image->mipmaps = 1;
}

static inline void ImageMipmaps(Image *image) {
  if (!image || !IsImageValid(*image) || image->format > 7) {
    return;
  }
  int w = image->width, h = image->height, levels = 1;
  int base = GetPixelDataSize(w, h, image->format), size = base;
  if (!size) {
    return;
  }
  while (w > 1 || h > 1) {
    w = w > 1 ? w / 2 : 1;
    h = h > 1 ? h / 2 : 1;
    int bytes = GetPixelDataSize(w, h, image->format);
    if (bytes > 2147483647 - size) {
      return;
    }
    size += bytes;
    levels++;
  }
  if (image->mipmaps >= levels) {
    return;
  }
  unsigned char *buffer = malloc(size);
  if (!buffer) {
    return;
  }
  memcpy(buffer, image->data, base);
  Image level = ImageCopy(*image);
  int at = base;
  for (int i = 1; i < levels; i++) {
    w = level.width > 1 ? level.width / 2 : 1;
    h = level.height > 1 ? level.height / 2 : 1;
    ImageResize(&level, w, h);
    if (!level.data || level.width != w || level.height != h ||
        level.format != image->format) {
      UnloadImage(level);
      free(buffer);
      return;
    }
    int bytes = GetPixelDataSize(w, h, image->format);
    memcpy(buffer + at, level.data, bytes);
    at += bytes;
  }
  UnloadImage(level);
  free(image->data);
  image->data = buffer;
  image->mipmaps = levels;
}
