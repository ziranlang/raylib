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
  int bytes = GetPixelDataSize(width, height, format), length;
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
