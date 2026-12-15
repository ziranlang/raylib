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

static inline float zr_read_float(const unsigned char *p) {
  unsigned bits = zr_wave_uint(p, 4), exponent = (bits >> 23) & 255,
           mantissa = bits & 0x7fffff;
  if (exponent == 255) {
    return mantissa ? NAN : ((bits >> 31) ? -INFINITY : INFINITY);
  }
  double value = ldexp(exponent ? mantissa + 8388608 : mantissa,
                       exponent ? (int)exponent - 150 : -149);
  return (bits >> 31) ? -value : value;
}

/* LoadWave normalizes samples to signed 16-bit PCM. Music streams retain
 * the input format except for 24-bit PCM, which raylib reduces to 16 bits. */
static inline Wave zr_read_wave(const char *type, const unsigned char *bytes,
                                int length, bool music) {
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
      !((encoding == 1 && (bits == 8 || bits == 16 || bits == 24 || bits == 32)) ||
        (encoding == 3 && bits == 32))) {
    return empty;
  }
  unsigned int stride = channels * (bits / 8);
  if (stride != zr_wave_uint(fmt + 12, 2) || dataSize % stride) {
    return empty;
  }
  unsigned int count = dataSize / (bits / 8);
  unsigned int output = music && bits != 24 ? bits : 16;
  if (count > 2147483647u / (output / 8)) {
    return empty;
  }
  Wave wave = {dataSize / stride, rate, output, channels, malloc(count * (output / 8))};
  if (!wave.data) {
    return empty;
  }
  if (output == 8) {
    memcpy(wave.data, pcm, count);
    return wave;
  }
  for (unsigned int i = 0; i < count; i++) {
    const unsigned char *p = pcm + i * (bits / 8);
    if (output == 32) {
      if (encoding == 3) {
        ((float *)wave.data)[i] = zr_read_float(p);
      } else {
        unsigned int value = zr_wave_uint(p, 4);
        ((float *)wave.data)[i] =
            ((double)(value ^ 0x80000000u) - 2147483648.0) / 2147483648.0;
      }
    } else if (encoding == 3) {
      float value = zr_read_float(p);
      if (isnan(value)) {
        value = 0;
      }
      ((short *)wave.data)[i] = (int)((zr_clamp(value, -1, 1) + 1) * 32767.5f) - 32768;
    } else if (bits == 8) {
      ((short *)wave.data)[i] = ((int)*p - 128) * 256;
    } else {
      int high = zr_wave_uint(p + bits / 8 - 2, 2);
      ((short *)wave.data)[i] = high >= 32768 ? high - 65536 : high;
    }
  }
  return wave;
}

static inline Wave LoadWaveFromMemory(const char *type, const unsigned char *bytes,
                                      int length) {
  return zr_read_wave(type, bytes, length, false);
}

static inline Wave LoadWave(const char *path) {
  int n;
  unsigned char *bytes = LoadFileData(path, &n);
  Wave wave = bytes ? LoadWaveFromMemory(GetFileExtension(path), bytes, n) : (Wave){0};
  UnloadFileData(bytes);
  return wave;
}

/* ZX stores floating values independently from their byte representation. */
static inline unsigned int zr_float_bits(float sample) {
  unsigned int sign = signbit(sample) ? 0x80000000u : 0;
  if (isnan(sample)) {
    return sign | 0x7fc00000u;
  }
  if (isinf(sample)) {
    return sign | 0x7f800000u;
  }
  if (sample == 0) {
    return sign;
  }
  int exponent;
  double mantissa = frexp(fabs(sample), &exponent);
  if (exponent > 128) {
    return sign | 0x7f800000u;
  }
  if (exponent < -125) {
    return sign | (unsigned int)nearbyint(ldexp(fabs(sample), 149));
  }
  unsigned int fraction = (unsigned int)nearbyint(mantissa * 16777216.0);
  return sign | (((unsigned int)(exponent + 125) << 23) + fraction);
}

static inline void zr_wave_encode(unsigned char *bytes, Wave wave) {
  unsigned int count = wave.frameCount * wave.channels;
  if (wave.sampleSize == 8) {
    memcpy(bytes, wave.data, count);
    return;
  }
  for (unsigned int i = 0; i < count; i++) {
    if (wave.sampleSize == 16) {
      zr_wave_write(bytes + 2 * i, (unsigned int)((short *)wave.data)[i], 2);
    } else {
      zr_wave_write(bytes + 4 * i, zr_float_bits(((float *)wave.data)[i]), 4);
    }
  }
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
    unsigned char *bytes = malloc(n);
    if (!bytes) {
      return false;
    }
    zr_wave_encode(bytes, wave);
    bool saved = SaveFileData(path, bytes, n);
    free(bytes);
    return saved;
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
  zr_wave_encode(bytes + 44, wave);
  bool saved = SaveFileData(path, bytes, length);
  free(bytes);
  return saved;
}

/* Convert interleaved PCM. Resampling linearly interpolates adjacent frames. */
static inline void WaveFormat(Wave *wave, int sampleRate, int sampleSize,
                              int channels) {
  if (!wave || !IsWaveValid(*wave) || sampleRate <= 0 || channels < 1 || channels > 2 ||
      wave->channels > 2 ||
      (wave->sampleSize != 8 && wave->sampleSize != 16 && wave->sampleSize != 32) ||
      (sampleSize != 8 && sampleSize != 16 && sampleSize != 32) ||
      wave->frameCount > 2147483647u / 4 / wave->channels) {
    return;
  }
  if (wave->sampleRate == (unsigned)sampleRate &&
      wave->sampleSize == (unsigned)sampleSize &&
      wave->channels == (unsigned)channels) {
    return;
  }
  double length = ceil((double)wave->frameCount * sampleRate / wave->sampleRate);
  int frameSize = channels * (sampleSize / 8);
  if (length < 1 || length > 2147483647 / frameSize) {
    return;
  }
  int frames = (int)length;
  float *input = LoadWaveSamples(*wave);
  if (!input) {
    return;
  }
  void *output = malloc(frames * frameSize);
  if (!output) {
    UnloadWaveSamples(input);
    return;
  }
  for (int i = 0; i < frames; i++) {
    double t = (double)i * wave->sampleRate / sampleRate;
    int a = (int)t, b = a + 1 < (int)wave->frameCount ? a + 1 : a;
    float frac = t - a;
    for (int j = 0; j < channels; j++) {
      int index = i * channels + j;
      float sample = 0;
      for (int k = 0; k < (int)wave->channels; k++) {
        if (wave->channels == 2 && channels == 2 && j != k) {
          continue;
        }
        float x = input[a * wave->channels + k], y = input[b * wave->channels + k];
        sample += x + (y - x) * frac;
      }
      if (channels == 1 && wave->channels == 2) {
        sample *= 0.5f;
      }
      if (sampleSize == 8) {
        ((unsigned char *)output)[index] =
            (unsigned char)zr_clamp(sample * 128 + 128, 0, 255);
      } else if (sampleSize == 16) {
        ((short *)output)[index] = (short)zr_clamp(sample * 32768, -32768, 32767);
      } else {
        ((float *)output)[index] = sample;
      }
    }
  }
  UnloadWaveSamples(input);
  free(wave->data);
  *wave = (Wave){frames, sampleRate, sampleSize, channels, output};
}
