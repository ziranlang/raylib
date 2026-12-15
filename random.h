// clang-format off
/* Adapted from rprand for portable ZX. SplitMix64 and xoshiro128** by
 * Sebastiano Vigna and David Blackman (CC0).
*   LICENSE: zlib/libpng
*
*   Copyright (c) 2023 Ramon Santamaria (@raysan5)
*
*   This software is provided "as-is", without any express or implied warranty. In no event
*   will the authors be held liable for any damages arising from the use of this software.
*
*   Permission is granted to anyone to use this software for any purpose, including commercial
*   applications, and to alter it and redistribute it freely, subject to the following restrictions:
*
*     1. The origin of this software must not be misrepresented; you must not claim that you
*     wrote the original software. If you use this software in a product, an acknowledgment
*     in the product documentation would be appreciated but is not required.
*
*     2. Altered source versions must be plainly marked as such, and must not be misrepresented
*     as being the original software.
*
*     3. This notice may not be removed or altered from any source distribution.
*
**********************************************************************************************/
// clang-format on
static uint32_t zr_random_state[4] = {0x96ea83c1, 0x218b21e5, 0xaa91febd, 0x976414d4};

static inline void SetRandomSeed(unsigned int seed) {
  uint64_t state = seed;
  for (int i = 0; i < 4; i++) {
    state += 0x9e3779b97f4a7c15ULL;
    uint64_t z = state;
    z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ULL;
    z = (z ^ (z >> 27)) * 0x94d049bb133111ebULL;
    z ^= z >> 31;
    zr_random_state[i] = (uint32_t)(z >> (32 * (i % 2)));
  }
}

static inline uint32_t zr_random_next(void) {
  uint32_t *s = zr_random_state;
  uint32_t x = s[1] * 5u, t = s[1] << 9;
  s[2] ^= s[0];
  s[3] ^= s[1];
  s[1] ^= s[2];
  s[0] ^= s[3];
  s[2] ^= t;
  s[3] = (s[3] << 11) | (s[3] >> 21);
  return ((x << 7) | (x >> 25)) * 9u;
}

static inline int GetRandomValue(int min, int max) {
  if (min > max) {
    int temp = min;
    min = max;
    max = temp;
  }
  unsigned int span = (unsigned int)max - (unsigned int)min + 1u;
  unsigned int next = zr_random_next();
  return (int)((unsigned int)min + (span ? next % span : next));
}

static inline int *LoadRandomSequence(unsigned int count, int min, int max) {
  unsigned int span = min <= max ? (unsigned int)max - (unsigned int)min
                                 : (unsigned int)min - (unsigned int)max;
  if ((count && count - 1 > span) || count > 2147483647u / sizeof(int)) {
    return NULL;
  }
  int *values = calloc(count, sizeof(int));
  if (!values) {
    return NULL;
  }
  for (unsigned int i = 0; i < count;) {
    unsigned int next = zr_random_next();
    int value = (int)((unsigned int)min + (span + 1u ? next % (span + 1u) : next));
    unsigned int j = 0;
    while (j < i && values[j] != value) {
      j++;
    }
    if (j == i) {
      values[i++] = value;
    }
  }
  return values;
}

static inline void UnloadRandomSequence(int *sequence) {
  free(sequence);
}

static inline Image GenImageWhiteNoise(int width, int height, float factor) {
  Image image = GenImageColor(width, height, BLACK);
  Color *pixels = zr_pixels(image);
  if (pixels) {
    for (int i = 0; i < width * height; i++) {
      if (GetRandomValue(0, 99) < (int)(factor * 100.0f)) {
        pixels[i] = WHITE;
      }
    }
  }
  return image;
}

static inline Image GenImageCellular(int width, int height, int tileSize) {
  int bytes = GetPixelDataSize(width, height, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8);
  if (!bytes || tileSize < 1) {
    return (Image){0};
  }
  Color *pixels = malloc(bytes);
  if (!pixels) {
    return (Image){0};
  }
  int seedsPerRow = width / tileSize;
  int seedsPerCol = height / tileSize;
  int seedCount = seedsPerRow * seedsPerCol;
  Vector2 *seeds = calloc(seedCount, sizeof(Vector2));
  if (seedCount && !seeds) {
    free(pixels);
    return (Image){0};
  }
  for (int i = 0; i < seedCount; i++) {
    int y = (i / seedsPerRow) * tileSize + GetRandomValue(0, tileSize - 1);
    int x = (i % seedsPerRow) * tileSize + GetRandomValue(0, tileSize - 1);
    seeds[i] = (Vector2){(float)x, (float)y};
  }
  for (int y = 0; y < height; y++) {
    int tileY = y / tileSize;
    for (int x = 0; x < width; x++) {
      int tileX = x / tileSize;
      float minDistance = 65536.0f;
      for (int i = -1; i < 2; i++) {
        if ((tileX + i < 0) || (tileX + i >= seedsPerRow)) {
          continue;
        }
        for (int j = -1; j < 2; j++) {
          if ((tileY + j < 0) || (tileY + j >= seedsPerCol)) {
            continue;
          }
          Vector2 neighborSeed = seeds[(tileY + j) * seedsPerRow + tileX + i];
          float dist = (float)hypot(x - (int)neighborSeed.x, y - (int)neighborSeed.y);
          minDistance = (float)fmin(minDistance, dist);
        }
      }
      int intensity = (int)(minDistance * 256.0f / tileSize);
      if (intensity > 255) {
        intensity = 255;
      }
      unsigned char intensityUC = (unsigned char)intensity;
      pixels[y * width + x] = (Color){intensityUC, intensityUC, intensityUC, 255};
    }
  }
  free(seeds);
  Image image = {.data = pixels,
                 .width = width,
                 .height = height,
                 .mipmaps = 1,
                 .format = PIXELFORMAT_UNCOMPRESSED_R8G8B8A8};
  return image;
}

/* Six-octave gradient noise for the integer Z slices used by raylib 6.2.
 * Permutation and gradient indices from Sean Barrett's stb_perlin.h,
 * distributed under its public domain option. */
static const unsigned char zr_noise_order[256] = {
    23,  125, 161, 52,  103, 117, 70,  37,  247, 101, 203, 169, 124, 126, 44,  123,
    152, 238, 145, 45,  171, 114, 253, 10,  192, 136, 4,   157, 249, 30,  35,  72,
    175, 63,  77,  90,  181, 16,  96,  111, 133, 104, 75,  162, 93,  56,  66,  240,
    8,   50,  84,  229, 49,  210, 173, 239, 141, 1,   87,  18,  2,   198, 143, 57,
    225, 160, 58,  217, 168, 206, 245, 204, 199, 6,   73,  60,  20,  230, 211, 233,
    94,  200, 88,  9,   74,  155, 33,  15,  219, 130, 226, 202, 83,  236, 42,  172,
    165, 218, 55,  222, 46,  107, 98,  154, 109, 67,  196, 178, 127, 158, 13,  243,
    65,  79,  166, 248, 25,  224, 115, 80,  68,  51,  184, 128, 232, 208, 151, 122,
    26,  212, 105, 43,  179, 213, 235, 148, 146, 89,  14,  195, 28,  78,  112, 76,
    250, 47,  24,  251, 140, 108, 186, 190, 228, 170, 183, 139, 39,  188, 244, 246,
    132, 48,  119, 144, 180, 138, 134, 193, 82,  182, 120, 121, 86,  220, 209, 3,
    91,  241, 149, 85,  205, 150, 113, 216, 31,  100, 41,  164, 177, 214, 153, 231,
    38,  71,  185, 174, 97,  201, 29,  95,  7,   92,  54,  254, 191, 118, 34,  221,
    131, 11,  163, 99,  234, 81,  227, 147, 156, 176, 17,  142, 69,  12,  110, 62,
    27,  255, 0,   194, 59,  116, 242, 252, 19,  21,  187, 53,  207, 129, 64,  135,
    61,  40,  167, 237, 102, 223, 106, 159, 197, 189, 215, 137, 36,  32,  22,  5};
static const unsigned char zr_noise_gradient[256] = {
    7,  9,  5,  0,  11, 1,  6,  9, 3,  9,  11, 1,  8, 10, 4, 7,  8,  6, 1,  5,  3,  10,
    9,  10, 0,  8,  4,  1,  5,  2, 7,  8,  7,  11, 9, 10, 1, 0,  4,  7, 5,  0,  11, 6,
    1,  4,  2,  8,  8,  10, 4,  9, 9,  2,  5,  7,  9, 1,  7, 2,  2,  6, 11, 5,  5,  4,
    6,  9,  0,  1,  1,  0,  7,  6, 9,  8,  4,  10, 3, 1,  2, 8,  8,  9, 10, 11, 5,  11,
    11, 2,  6,  10, 3,  4,  2,  4, 9,  10, 3,  2,  6, 3,  6, 10, 5,  3, 4,  10, 11, 2,
    9,  11, 1,  11, 10, 4,  9,  4, 11, 0,  4,  11, 4, 0,  0, 0,  7,  6, 10, 4,  1,  3,
    11, 5,  3,  4,  2,  9,  1,  3, 0,  1,  8,  0,  6, 7,  8, 7,  0,  4, 6,  10, 8,  2,
    3,  11, 11, 8,  0,  2,  4,  8, 3,  0,  0,  10, 6, 1,  2, 2,  4,  5, 6,  0,  1,  3,
    11, 9,  5,  5,  9,  6,  9,  8, 3,  8,  1,  8,  9, 6,  9, 11, 10, 7, 5,  6,  5,  9,
    1,  3,  7,  0,  2,  10, 11, 2, 6,  1,  3,  11, 7, 7,  2, 1,  7,  3, 0,  8,  1,  1,
    5,  0,  6,  10, 11, 11, 0,  2, 7,  0,  10, 8,  3, 5,  7, 1,  11, 1, 0,  7,  9,  0,
    11, 5,  10, 3,  2,  3,  5,  9, 7,  9,  8,  4,  6, 5};

static inline float zr_noise_slice(float x, float y, int octave) {
  int col = (int)fmod(floor(x), 256), row = (int)fmod(floor(y), 256);
  x -= floor(x);
  y -= floor(y);
  float u = ((6 * x - 15) * x + 10) * x * x * x,
        v = ((6 * y - 15) * y + 10) * y * y * y;
  float corner[4];
  for (int i = 0; i < 4; i++) {
    int dx = i / 2, dy = i % 2;
    int a = zr_noise_order[(col + dx + octave) & 255];
    int b = zr_noise_order[(a + row + dy) & 255];
    int g = zr_noise_gradient[(b + (1 << octave)) & 255];
    float sx = x - dx, sy = y - dy;
    if (g < 4) {
      corner[i] = (g & 1 ? -sx : sx) + (g & 2 ? -sy : sy);
    } else if (g < 8) {
      corner[i] = g & 1 ? -sx : sx;
    } else {
      corner[i] = g & 1 ? -sy : sy;
    }
  }
  float left = corner[0] + (corner[1] - corner[0]) * v,
        right = corner[2] + (corner[3] - corner[2]) * v;
  return left + (right - left) * u;
}

static inline Image GenImagePerlinNoise(int width, int height, int offsetX, int offsetY,
                                        float scale) {
  if (width <= 0 || height <= 0 || !isfinite(scale)) {
    return (Image){0};
  }
  Image im = GenImageColor(width, height, BLACK);
  if (!im.data) {
    return im;
  }
  float step = scale / (width < height ? width : height);
  for (int y = 0; y < height; y++) {
    for (int x = 0; x < width; x++) {
      float nx = ((float)x + offsetX) * step, ny = ((float)y + offsetY) * step, sum = 0;
      for (int k = 0; k < 6; k++) {
        int freq = 1 << k;
        sum += zr_noise_slice(nx * freq, ny * freq, k) / freq;
      }
      unsigned char v = (zr_clamp(sum, -1, 1) + 1) * 127.5f;
      ((Color *)im.data)[y * width + x] = (Color){v, v, v, 255};
    }
  }
  return im;
}
