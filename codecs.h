/* The software image path uses the SDK's raster and zip implementations. */
#define ZR_PORTABLE
#include "../raster/encode.h"
#include "../raster/gif.h"
#undef ZR_PORTABLE

static inline uint8_t *zr_compress_png(const uint8_t *bytes, size_t n, size_t *size) {
  return zc_compress(ZC_ZLIB, bytes, n, 6, size);
}

static inline unsigned char *ExportImageToMemory(Image image, const char *type,
                                                 int *length) {
  if (!length) {
    return NULL;
  }
  *length = 0;
  if (!IsImageValid(image) || !type || !TextIsEqual(TextToLower(type), ".png")) {
    return NULL;
  }
  Color *pixels = LoadImageColors(image);
  if (!pixels) {
    return NULL;
  }
  size_t size = 0;
  unsigned char *data = zr_png((unsigned char *)pixels, image.width, image.height,
                               zr_compress_png, ziran_zip_crc32, &size);
  UnloadImageColors(pixels);
  if (size > 2147483647) {
    free(data);
    return NULL;
  }
  if (data) {
    *length = size;
  }
  return data;
}

static inline bool ExportImage(Image image, const char *path) {
  if (!path || !IsImageValid(image)) {
    return false;
  }
  if (IsFileExtension(path, ".raw")) {
    return SaveFileData(path, image.data,
                        GetPixelDataSize(image.width, image.height, image.format));
  }
  unsigned char *bytes = NULL;
  int size = 0;
  if (IsFileExtension(path, ".bmp;.tga")) {
    Color *colors = LoadImageColors(image);
    if (!colors) {
      return false;
    }
    size_t n = 0;
    bytes = zr_bgra((unsigned char *)colors, image.width, image.height,
                    IsFileExtension(path, ".bmp"), &n);
    UnloadImageColors(colors);
    if (n <= 2147483647) {
      size = n;
    }
  } else {
    bytes = ExportImageToMemory(image, GetFileExtension(path), &size);
  }
  bool saved = bytes && size > 0 && SaveFileData(path, bytes, size);
  free(bytes);
  return saved;
}

static inline unsigned int zr_read_be32(const unsigned char *p) {
  return (unsigned int)p[0] << 24 | (unsigned int)p[1] << 16 | (unsigned int)p[2] << 8 |
         p[3];
}

static inline int zr_paeth(int a, int b, int c) {
  int p = a + b - c, da = abs(p - a), db = abs(p - b), dc = abs(p - c);
  return da <= db && da <= dc ? a : db <= dc ? b : c;
}

/* Decode non-interlaced, eight-bit PNG data. Validate each chunk before
 * joining consecutive IDAT payloads and undo each row's prediction filter. */
static inline Image zr_decode_png(const unsigned char *bytes, int length) {
  Image empty = {0};
  if (length < 45 || memcmp(bytes, "\x89PNG\r\n\x1a\n", 8) ||
      zr_read_be32(bytes + 8) != 13 || memcmp(bytes + 12, "IHDR", 4)) {
    return empty;
  }
  unsigned w = zr_read_be32(bytes + 16), h = zr_read_be32(bytes + 20);
  int type = bytes[25];
  int channels = type == 0 || type == 3 ? 1
                 : type == 2            ? 3
                 : type == 4            ? 2
                 : type == 6            ? 4
                                        : 0;
  if (bytes[24] != 8 || !channels || bytes[26] || bytes[27] || bytes[28] || !w || !h ||
      w > 2147483647u / 5 / h) {
    return empty;
  }
  unsigned char *data = malloc(length);
  if (!data) {
    return empty;
  }
  int offset = 8, n = 0, paletteSize = 0, alphaSize = 0;
  const unsigned char *palette = NULL, *alpha = NULL;
  bool done = false;
  while (offset <= length - 12) {
    const unsigned char *tag = bytes + offset + 4;
    unsigned int size = zr_read_be32(tag - 4);
    if (size > (unsigned)(length - offset - 12) ||
        ziran_zip_crc32(0, tag, size + 4) != zr_read_be32(tag + 4 + size)) {
      break;
    }
    if (!memcmp(tag, "IDAT", 4)) {
      memcpy(data + n, tag + 4, size);
      n += size;
    } else if (!memcmp(tag, "PLTE", 4)) {
      palette = tag + 4;
      paletteSize = size / 3;
    } else if (!memcmp(tag, "tRNS", 4)) {
      alpha = tag + 4;
      alphaSize = size;
    } else if (!memcmp(tag, "IEND", 4)) {
      done = size == 0;
      break;
    } else if (offset != 8 && (tag[0] & 32) == 0) {
      break;
    }
    offset += size + 12;
  }
  int stride = w * channels;
  size_t expected = (stride + 1) * h, decoded = 0;
  unsigned char *scan =
      done && n ? zc_decompress(ZC_ZLIB, data, n, expected, &decoded) : NULL;
  free(data);
  if (!scan || decoded != expected) {
    free(scan);
    return empty;
  }
  int outChannels = type == 3 ? (alphaSize ? 4 : 3) : channels;
  if (alphaSize && type == 0) {
    outChannels = 2;
  }
  if (alphaSize && type == 2) {
    outChannels = 4;
  }
  unsigned char *pixels = malloc(w * h * outChannels);
  if (!pixels) {
    free(scan);
    return empty;
  }
  for (unsigned y = 0; y < h; y++) {
    unsigned char *row = scan + y * (stride + 1) + 1;
    unsigned char *prev = y ? row - stride - 1 : NULL;
    int filter = row[-1];
    if (filter > 4) {
      free(scan);
      free(pixels);
      return empty;
    }
    for (int x = 0; x < stride; x++) {
      int left = x >= channels ? row[x - channels] : 0;
      int above = prev ? prev[x] : 0;
      int corner = prev && x >= channels ? prev[x - channels] : 0;
      if (filter == 1) {
        row[x] += left;
      }
      if (filter == 2) {
        row[x] += above;
      }
      if (filter == 3) {
        row[x] += (left + above) / 2;
      }
      if (filter == 4) {
        row[x] += zr_paeth(left, above, corner);
      }
    }
    unsigned char *out = pixels + y * w * outChannels;
    if (type != 3 && channels == outChannels) {
      memcpy(out, row, stride);
    } else {
      for (unsigned x = 0; x < w; x++) {
        if (type == 3) {
          int index = row[x];
          if (index >= paletteSize) {
            free(scan);
            free(pixels);
            return empty;
          }
          memcpy(out + x * outChannels, palette + 3 * index, 3);
          if (outChannels == 4) {
            out[x * 4 + 3] = index < alphaSize ? alpha[index] : 255;
          }
        } else {
          bool transparent = alphaSize == 2 * channels;
          for (int k = 0; k < channels; k++) {
            unsigned char sample = row[x * channels + k];
            out[x * outChannels + k] = sample;
            if (transparent && (alpha[k * 2] || sample != alpha[k * 2 + 1])) {
              transparent = false;
            }
          }
          out[x * outChannels + channels] = transparent ? 0 : 255;
        }
      }
    }
  }
  free(scan);
  return (Image){pixels, w, h, 1,
                 outChannels == 4   ? PIXELFORMAT_UNCOMPRESSED_R8G8B8A8
                 : outChannels == 3 ? PIXELFORMAT_UNCOMPRESSED_R8G8B8
                                    : outChannels};
}

static inline Image zr_load_gif(const unsigned char *bytes, int length, int *frames) {
  int w = 0, h = 0;
  unsigned char *data = frames ? zr_gif_decode(bytes, length, &w, &h, frames)
                               : zr_gif_first(bytes, length, &w, &h);
  if (!data) {
    return (Image){0};
  }
  return (Image){data, w, h, 1, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8};
}

static inline Image LoadImageFromMemory(const char *type, const unsigned char *bytes,
                                        int length) {
  if (!bytes || length <= 0) {
    return (Image){0};
  }
  if (type && TextIsEqual(TextToLower(type), ".gif")) {
    return zr_load_gif(bytes, length, NULL);
  }
  if (!type || TextIsEqual(TextToLower(type), ".png")) {
    return zr_decode_png(bytes, length);
  }
  return (Image){0};
}

#if defined(ZIRAN_STDIO_H) && !defined(ZIRAN_RAYLIB_OFFSCREEN)
static inline Image GetClipboardImage(void) {
  zx_value png = zr_window_query("clipboardPNG", 0, 0);
  if (zxv_equal(png, zx_undefined())) {
    return (Image){0};
  }
  int length = zx_length(png);
  if (length <= 0) {
    return (Image){0};
  }
  unsigned char *bytes = malloc(length);
  if (!bytes) {
    return (Image){0};
  }
  for (int i = 0; i < length; i++) {
    bytes[i] = (unsigned char)zx_number(zx_get(png, i));
  }
  Image image = LoadImageFromMemory(".png", bytes, length);
  free(bytes);
  return image;
}
#endif

static inline Image LoadImage(const char *path) {
  int size;
  unsigned char *bytes = LoadFileData(path, &size);
  if (!bytes) {
    return (Image){0};
  }
  Image result = LoadImageFromMemory(GetFileExtension(path), bytes, size);
  UnloadFileData(bytes);
  return result;
}

static inline Texture2D LoadTexture(const char *path) {
  Image image = LoadImage(path);
  if (!IsImageValid(image)) {
    return (Texture2D){0};
  }
  Texture2D texture = LoadTextureFromImage(image);
  UnloadImage(image);
  return texture;
}

static inline void TakeScreenshot(const char *path) {
  Image image = LoadImageFromScreen();
  ExportImage(image, path);
  UnloadImage(image);
}

static inline Image LoadImageAnimFromMemory(const char *type,
                                            const unsigned char *bytes, int length,
                                            int *frames) {
  if (!frames || !type || !bytes || length <= 0) {
    return (Image){0};
  }
  if (TextIsEqual(TextToLower(type), ".gif")) {
    return zr_load_gif(bytes, length, frames);
  }
  *frames = 1;
  return LoadImageFromMemory(type, bytes, length);
}

static inline Image LoadImageAnim(const char *fileName, int *frames) {
  if (!frames || !fileName) {
    return (Image){0};
  }
  if (!IsFileExtension(fileName, ".gif")) {
    *frames = 1;
    return LoadImage(fileName);
  }
  *frames = 0;
  int size = 0;
  unsigned char *data = LoadFileData(fileName, &size);
  if (!data) {
    return (Image){0};
  }
  Image result = zr_load_gif(data, size, frames);
  UnloadFileData(data);
  return result;
}
