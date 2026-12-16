/* Adapted from raylib 6.2 by Ramon Santamaria. Altered for header-only C99 and portable
 * ZX storage. See RAYLIB-LICENSE. */
static inline void *MemAlloc(unsigned int size);
static inline void *MemRealloc(void *ptr, unsigned int size);
static inline void MemFree(void *ptr);
static inline const char *zr_last_separator(const char *text, const char *charset);
static inline int GetFileLength(const char *fileName);
static inline bool IsFileExtension(const char *fileName, const char *ext);
static inline bool IsFileHidden(const char *filePath);
static inline bool IsFileNameValid(const char *fileName);
static inline const char *GetDirectoryPath(const char *filePath);
static inline const char *GetPrevDirectoryPath(const char *dirPath);
static inline char *EncodeDataBase64(const unsigned char *data, int dataSize,
                                     int *outputSize);
static inline unsigned char *DecodeDataBase64(const char *text, int *outputSize);
static inline unsigned int ComputeCRC32(const unsigned char *data, int dataSize);
static inline unsigned int *ComputeMD5(const unsigned char *data, int dataSize);
static inline unsigned int *ComputeSHA1(const unsigned char *data, int dataSize);
static inline unsigned int *ComputeSHA256(const unsigned char *data, int dataSize);

static inline void *MemAlloc(unsigned int size) {
  void *ptr = calloc(size, 1);
  return ptr;
}

static inline void *MemRealloc(void *ptr, unsigned int size) {
  void *ret = realloc(ptr, size);
  return ret;
}

static inline void MemFree(void *ptr) {
  free(ptr);
}

static inline const char *zr_last_separator(const char *text, const char *charset) {
  const char *latestMatch = NULL;
  for (; (text != NULL) && ((text = strpbrk(text, charset)) != NULL);
       latestMatch = text++) {
  }
  return latestMatch;
}

static inline int GetFileLength(const char *fileName) {
  int size = 0;
  FILE *file = fopen(fileName, "rb");
  if (file != NULL) {
    fseek(file, 0L, SEEK_END);
    long int fileSize = ftell(file);
    if (fileSize >= 0 && fileSize <= 2147483647) {
      size = (int)fileSize;
    }
    fclose(file);
  }
  return size;
}

static inline bool IsFileExtension(const char *fileName, const char *ext) {
  bool result = false;
  const char *fileExt = GetFileExtension(fileName);
  if (fileExt != NULL) {
    int fileExtLength = (int)strlen(fileExt);
    char fileExtLower[16] = {0};
    for (int i = 0; (i < fileExtLength) && (i < 15); i++) {
      if ((fileExt[i] >= 'A') && (fileExt[i] <= 'Z')) {
        fileExtLower[i] = fileExt[i] + 32;
      } else {
        fileExtLower[i] = fileExt[i];
      }
    }
    int extCount = 1;
    int extLength = (int)strlen(ext);
    char *extList = (char *)calloc(extLength + 1, 1);
    char *extListPtrs[32] = {0};
    memcpy(extList, ext, extLength);
    extListPtrs[0] = extList;
    for (int i = 0; i < extLength; i++) {
      if ((extList[i] >= 'A') && (extList[i] <= 'Z')) {
        extList[i] += 32;
      }
      if (extList[i] == ';') {
        extList[i] = '\0';
        if (extCount < 32) {
          extListPtrs[extCount] = extList + i + 1;
          extCount++;
        }
      }
    }
    for (int i = 0; i < extCount; i++) {
      char *fileExtLowerPtr = fileExtLower;
      if (extListPtrs[i][0] != '.') {
        fileExtLowerPtr++;
      }
      if (strcmp(fileExtLowerPtr, extListPtrs[i]) == 0) {
        result = true;
        break;
      }
    }
    free(extList);
  }
  return result;
}

static inline bool IsFileHidden(const char *filePath) {
  bool result = false;
  const char *basePath = strrchr(filePath, '/');
  basePath = ((basePath != NULL) ? basePath + 1 : filePath);
  if ((basePath[0] == '.') && (strcmp(basePath, ".") != 0) &&
      (strcmp(basePath, "..") != 0)) {
    result = true;
  }
  return result;
}

static inline bool IsFileNameValid(const char *fileName) {
  bool valid = true;
  if ((fileName != NULL) && (fileName[0] != '\0')) {
    int fileNameLength = (int)strlen(fileName);
    bool allPeriods = true;
    for (int i = 0; i < fileNameLength; i++) {
      if ((fileName[i] == '<') || (fileName[i] == '>') || (fileName[i] == ':') ||
          (fileName[i] == '\"') || (fileName[i] == '/') || (fileName[i] == '\\') ||
          (fileName[i] == '|') || (fileName[i] == '?') || (fileName[i] == '*')) {
        valid = false;
        break;
      }
      if ((unsigned char)fileName[i] < 32) {
        valid = false;
        break;
      }
      if (fileName[i] != '.') {
        allPeriods = false;
      }
    }
    if (allPeriods) {
      valid = false;
    }
  }
  return valid;
}

static inline const char *GetDirectoryPath(const char *filePath) {
  const char *lastSlash = NULL;
  static char dirPath[4096] = {0};
  memset(dirPath, 0, 4096);
  if ((filePath[1] != ':') && (filePath[0] != '\\') && (filePath[0] != '/')) {
    dirPath[0] = '.';
    dirPath[1] = '/';
  }
  lastSlash = zr_last_separator(filePath, "\\/");
  if (lastSlash != NULL) {
    if (lastSlash == filePath) {
      dirPath[0] = filePath[0];
      dirPath[1] = '\0';
    } else {
      char *dirPathPtr = dirPath;
      if ((filePath[1] != ':') && (filePath[0] != '\\') && (filePath[0] != '/')) {
        dirPathPtr += 2;
      }
      memcpy(dirPathPtr, filePath, strlen(filePath) - (strlen(lastSlash) - 1));
      dirPath[strlen(filePath) - strlen(lastSlash) +
              (((filePath[1] != ':') && (filePath[0] != '\\') && (filePath[0] != '/'))
                   ? 2
                   : 0)] = '\0';
    }
  }
  return dirPath;
}

static inline const char *GetPrevDirectoryPath(const char *dirPath) {
  static char prevDirPath[4096] = {0};
  memset(prevDirPath, 0, 4096);
  const int lastIndex = (int)strlen(dirPath) - 1;
  bool isFile = IsPathFile(dirPath);
  for (int i = lastIndex; i >= 0; i--) {
    if ((dirPath[i] == '\\') || (dirPath[i] == '/')) {
      if ((i == 0) || ((i == 2) && (dirPath[1] == ':'))) {
        i += 1;
      } else if (i == lastIndex) {
        continue;
      }
      if (!isFile) {
        memcpy(prevDirPath, dirPath, i);
        break;
      } else {
        isFile = false;
      }
    }
  }
  return prevDirPath;
}

#include "../bytes/binary.h"
#include "../crypto/digest32.h"
#include <limits.h>

static inline char *EncodeDataBase64(const unsigned char *data, int dataSize,
                                     int *outputSize) {
  if (!outputSize) {
    return NULL;
  }
  *outputSize = 0;
  if (dataSize < 0 || (dataSize && !data) || dataSize > (INT_MAX - 1) / 4 * 3) {
    return NULL;
  }
  size_t size = 0;
  uint8_t *out = zb_encode(data, (size_t)dataSize, 0, 0, &size);
  if (!out) {
    return NULL;
  }
  /* The raylib length includes the terminating NUL. */
  out[size] = 0;
  *outputSize = (int)size + 1;
  return (char *)out;
}

static inline unsigned char *DecodeDataBase64(const char *text, int *outputSize) {
  if (!outputSize) {
    return NULL;
  }
  *outputSize = 0;
  if (!text) {
    return NULL;
  }
  size_t n = strlen(text), padding = 0;
  while (padding < n && text[n - 1 - padding] == '=') {
    ++padding;
  }
  if (padding > 2 || n > INT_MAX) {
    return NULL;
  }
  size_t size = n / 4 * 3;
  unsigned char *out = malloc(size ? size : 1);
  if (!out) {
    return NULL;
  }
  /* raylib decodes complete groups only and treats non-alphabet symbols
   * as zero, including '='. Only trailing padding changes its byte count. */
  for (size_t i = 0; i < n / 4; i++) {
    zb_base64_quad((const uint8_t *)text + i * 4, out + i * 3);
  }
  *outputSize = (int)size - (int)padding;
  return out;
}

static inline unsigned int *ComputeMD5(const unsigned char *data, int dataSize) {
  static unsigned int hash[4];
  if (dataSize < 0 || (!data && dataSize)) {
    return NULL;
  }
  zx_digest32_words(ZX_CRYPTO_MD5, data, (size_t)dataSize, hash);
  return hash;
}

static inline unsigned int *ComputeSHA1(const unsigned char *data, int dataSize) {
  static unsigned int hash[5];
  if (dataSize < 0 || (!data && dataSize)) {
    return NULL;
  }
  zx_digest32_words(ZX_CRYPTO_SHA1, data, (size_t)dataSize, hash);
  return hash;
}

static inline unsigned int *ComputeSHA256(const unsigned char *data, int dataSize) {
  static unsigned int hash[8];
  if (dataSize < 0 || (!data && dataSize)) {
    return NULL;
  }
  zx_digest32_words(ZX_CRYPTO_SHA256, data, (size_t)dataSize, hash);
  return hash;
}

static inline bool IsWaveValid(Wave wave);
static inline void UnloadWave(Wave wave);
static inline Wave WaveCopy(Wave wave);
static inline void WaveCrop(Wave *wave, int initFrame, int finalFrame);
static inline float *LoadWaveSamples(Wave wave);
static inline void UnloadWaveSamples(float *samples);

static inline bool IsWaveValid(Wave wave) {
  bool result = false;
  if ((wave.data != NULL) && (wave.frameCount > 0) && (wave.sampleRate > 0) &&
      (wave.sampleSize > 0) && (wave.channels > 0)) {
    result = true;
  }
  return result;
}

static inline void UnloadWave(Wave wave) {
  free(wave.data);
}

static inline Wave WaveCopy(Wave wave) {
  Wave newWave = {0};
  if (!IsWaveValid(wave) || wave.sampleSize % 8 ||
      wave.frameCount > 2147483647u / (wave.sampleSize / 8) / wave.channels) {
    return newWave;
  }
  unsigned int bytes = wave.frameCount * wave.channels * (wave.sampleSize / 8);
  newWave.data = malloc(bytes);
  if (newWave.data != NULL) {
    memcpy(newWave.data, wave.data, bytes);
    newWave.frameCount = wave.frameCount;
    newWave.sampleRate = wave.sampleRate;
    newWave.sampleSize = wave.sampleSize;
    newWave.channels = wave.channels;
  }
  return newWave;
}

static inline void WaveCrop(Wave *wave, int initFrame, int finalFrame) {
  if (wave && wave->data && (initFrame >= 0) && (initFrame < finalFrame) &&
      ((unsigned int)finalFrame <= wave->frameCount)) {
    int frameCount = finalFrame - initFrame;
    void *data = malloc(frameCount * wave->channels * wave->sampleSize / 8);
    if (!data) {
      return;
    }
    memcpy(data,
           (unsigned char *)wave->data +
               (initFrame * wave->channels * wave->sampleSize / 8),
           frameCount * wave->channels * wave->sampleSize / 8);
    free(wave->data);
    wave->data = data;
    wave->frameCount = (unsigned int)frameCount;
  }
}

static inline float *LoadWaveSamples(Wave wave) {
  if (!IsWaveValid(wave)) {
    return NULL;
  }
  float *samples = (float *)malloc(wave.frameCount * wave.channels * sizeof(float));
  if (!samples) {
    return NULL;
  }
  for (unsigned int i = 0; i < wave.frameCount * wave.channels; i++) {
    if (wave.sampleSize == 8) {
      samples[i] = (float)(((unsigned char *)wave.data)[i] - 128) / 128.0f;
    } else if (wave.sampleSize == 16) {
      samples[i] = (float)(((short *)wave.data)[i]) / 32768.0f;
    } else if (wave.sampleSize == 32) {
      samples[i] = ((float *)wave.data)[i];
    }
  }
  return samples;
}

static inline void UnloadWaveSamples(float *samples) {
  free(samples);
}
