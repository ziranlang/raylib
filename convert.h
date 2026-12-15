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
