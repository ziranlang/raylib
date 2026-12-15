/* Stream WAV data through the same two PCM blocks as UpdateAudioStream.
 * The input belongs to the decoder. Each block converts only its own frames. */
typedef struct Music {
  AudioStream stream;
  unsigned int frameCount;
  bool looping;
  int ctxType;
  void *ctxData;
} Music;

static inline bool IsMusicValid(Music music) {
  return music.ctxData && music.frameCount && music.stream.sampleRate &&
         music.stream.sampleSize && music.stream.channels;
}

static inline Music LoadMusicStreamFromMemory(const char *type,
                                              const unsigned char *data, int size) {
  Music music = {0};
  Wave wave = zr_read_wave(type, data, size, true);
  if (!IsWaveValid(wave)) {
    return music;
  }
  AudioStream stream = LoadAudioStream(wave.sampleRate, wave.sampleSize, wave.channels);
  if (!stream.buffer) {
    UnloadWave(wave);
    return music;
  }
  return (Music){stream, wave.frameCount, true, 1, wave.data};
}

static inline Music LoadMusicStream(const char *fileName) {
  int size = 0;
  unsigned char *bytes = LoadFileData(fileName, &size);
  Music music = LoadMusicStreamFromMemory(GetFileExtension(fileName), bytes, size);
  UnloadFileData(bytes);
  return music;
}

static inline void UnloadMusicStream(Music music) {
  UnloadAudioStream(music.stream);
  free(music.ctxData);
}

static inline void PlayMusicStream(Music music) {
  PlayAudioStream(music.stream);
}

static inline void PauseMusicStream(Music music) {
  PauseAudioStream(music.stream);
}

static inline void ResumeMusicStream(Music music) {
  ResumeAudioStream(music.stream);
}

static inline void StopMusicStream(Music music) {
  StopAudioStream(music.stream);
}

static inline bool IsMusicStreamPlaying(Music music) {
  return IsAudioStreamPlaying(music.stream);
}

static inline void SetMusicVolume(Music music, float volume) {
  SetAudioStreamVolume(music.stream, volume);
}

static inline void SetMusicPitch(Music music, float pitch) {
  SetAudioStreamPitch(music.stream, pitch);
}

static inline void SetMusicPan(Music music, float pan) {
  SetAudioStreamPan(music.stream, pan);
}

static inline float GetMusicTimeLength(Music music) {
  return music.stream.sampleRate ? (float)music.frameCount / music.stream.sampleRate
                                 : 0;
}

static inline void SeekMusicStream(Music music, float position) {
  rAudioBuffer *b = music.stream.buffer;
  if (!b || !IsMusicValid(music)) {
    return;
  }
  zr_stream_reset(b);
  /* raylib tracks the requested frame independently of the decoder cursor. */
  float frame = position * music.stream.sampleRate;
  b->origin = isfinite(frame) && frame > 0 ? floor(frame) : 0;
}

static inline float GetMusicTimePlayed(Music music) {
  rAudioBuffer *b = music.stream.buffer;
  if (!b || !IsMusicValid(music)) {
    return 0;
  }
  zr_stream_poll(b);
  double frame = b->origin + b->consumed * b->frames / b->outputFrames;
  return fmod(frame, music.frameCount) / music.stream.sampleRate;
}

static inline void UpdateMusicStream(Music music) {
  AudioStream stream = music.stream;
  rAudioBuffer *b = stream.buffer;
  if (!b || !b->playing || !IsMusicValid(music)) {
    return;
  }
  int stride = stream.channels * (stream.sampleSize / 8);
  for (int i = 0; i < 2 && IsAudioStreamProcessed(stream); i++) {
    double start =
        fmin(b->origin, music.frameCount) + b->submitted / b->outputFrames * b->frames;
    if (!music.looping && start >= music.frameCount) {
      if (!b->queued) {
        StopMusicStream(music);
      }
      return;
    }
    unsigned int first = (unsigned int)fmod(start, music.frameCount);
    unsigned int count = b->frames;
    if (!music.looping && count > music.frameCount - first) {
      count = music.frameCount - first;
    }
    unsigned char *buffer = malloc(count * stride);
    if (!buffer) {
      return;
    }
    unsigned int copied = 0;
    while (copied < count) {
      unsigned int take = music.frameCount - first;
      if (take > count - copied) {
        take = count - copied;
      }
      memcpy(buffer + copied * stride, (unsigned char *)music.ctxData + first * stride,
             take * stride);
      copied += take;
      first = 0;
    }
    bool ok = zr_stream_submit(stream, buffer, count);
    free(buffer);
    if (!ok) {
      return;
    }
  }
}
