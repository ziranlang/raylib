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
