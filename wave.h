/* RIFF/WAVE PCM and IEEE float, using raylib's little-endian sample layout. */
static inline unsigned int zr_wave_uint(const unsigned char *bytes, int n) {
  unsigned int value = 0;
  for (int i = 0; i < n; i++) {
    value |= (unsigned int)bytes[i] << (8 * i);
  }
  return value;
}

static inline void zr_wave_write(unsigned char *bytes, unsigned int value, int n) {
  for (int i = 0; i < n; i++) {
    bytes[i] = value >> (8 * i);
  }
}

static inline Wave LoadWaveFromMemory(const char *type, const unsigned char *bytes,
                                      int length) {
  Wave empty = {0};
  if (!type || !TextIsEqual(TextToLower(type), ".wav") || !bytes || length < 12 ||
      memcmp(bytes, "RIFF", 4) || memcmp(bytes + 8, "WAVE", 4)) {
    return empty;
  }
  unsigned int size = zr_wave_uint(bytes + 4, 4);
  if (size < 4 || size > (unsigned int)length - 8) {
    return empty;
  }
  const unsigned char *fmt = NULL, *pcm = NULL;
  unsigned int dataSize = 0;
  for (unsigned int offset = 12; offset <= size;) {
    const unsigned char *chunk = bytes + offset;
    unsigned int n = zr_wave_uint(chunk + 4, 4);
    if (n > size - offset) {
      return empty;
    }
    if (!memcmp(chunk, "fmt ", 4) && n >= 16) {
      fmt = chunk + 8;
    }
    if (!memcmp(chunk, "data", 4)) {
      pcm = chunk + 8;
      dataSize = n;
    }
    offset += n + 8 + (n & 1);
  }
  if (!fmt || !pcm || !dataSize) {
    return empty;
  }
  unsigned int encoding = zr_wave_uint(fmt, 2), channels = zr_wave_uint(fmt + 2, 2),
               rate = zr_wave_uint(fmt + 4, 4), bits = zr_wave_uint(fmt + 14, 2);
  if (!channels || !rate ||
      !((encoding == 1 && (bits == 8 || bits == 16)) ||
        (encoding == 3 && bits == 32))) {
    return empty;
  }
  unsigned int stride = channels * (bits / 8);
  if (stride != zr_wave_uint(fmt + 12, 2) || dataSize % stride) {
    return empty;
  }
  Wave wave = {dataSize / stride, rate, bits, channels, malloc(dataSize)};
  if (!wave.data) {
    return empty;
  }
  memcpy(wave.data, pcm, dataSize);
  return wave;
}

static inline Wave LoadWave(const char *path) {
  int n;
  unsigned char *bytes = LoadFileData(path, &n);
  Wave wave = bytes ? LoadWaveFromMemory(GetFileExtension(path), bytes, n) : (Wave){0};
  UnloadFileData(bytes);
  return wave;
}

static inline bool ExportWave(Wave wave, const char *path) {
  if (!path || !IsWaveValid(wave) ||
      (wave.sampleSize != 8 && wave.sampleSize != 16 && wave.sampleSize != 32) ||
      wave.channels > 65535) {
    return false;
  }
  unsigned int stride = wave.channels * (wave.sampleSize / 8);
  if (stride > 65535 || wave.frameCount > 2147483602u / stride ||
      wave.sampleRate > 0xffffffffu / stride) {
    return false;
  }
  unsigned int n = wave.frameCount * stride;
  if (IsFileExtension(path, ".raw")) {
    return SaveFileData(path, wave.data, n);
  }
  if (!IsFileExtension(path, ".wav")) {
    return false;
  }
  unsigned int length = 44 + n + (n & 1);
  unsigned char *bytes = calloc(length, 1);
  if (!bytes) {
    return false;
  }
  memcpy(bytes, "RIFF", 4);
  zr_wave_write(bytes + 4, length - 8, 4);
  memcpy(bytes + 8, "WAVEfmt ", 8);
  zr_wave_write(bytes + 16, 16, 4);
  zr_wave_write(bytes + 20, wave.sampleSize == 32 ? 3 : 1, 2);
  zr_wave_write(bytes + 22, wave.channels, 2);
  zr_wave_write(bytes + 24, wave.sampleRate, 4);
  zr_wave_write(bytes + 28, wave.sampleRate * stride, 4);
  zr_wave_write(bytes + 32, stride, 2);
  zr_wave_write(bytes + 34, wave.sampleSize, 2);
  memcpy(bytes + 36, "data", 4);
  zr_wave_write(bytes + 40, n, 4);
  memcpy(bytes + 44, wave.data, n);
  bool saved = SaveFileData(path, bytes, length);
  free(bytes);
  return saved;
}
