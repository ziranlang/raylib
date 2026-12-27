/* AudioStream and Sound layouts, pan curve and playback semantics adapted from
 * raylib 6.2 (RAYLIB-LICENSE). The audio provider owns the PCM and voices. */
typedef void (*AudioCallback)(void *bufferData, unsigned int frames);

typedef struct rAudioProcessor {
  AudioCallback process;
  struct rAudioProcessor *next;
} rAudioProcessor;

typedef struct rAudioBuffer {
  double pcm, voice;
  float volume, pitch, pan;
  /* A stream has two PCM blocks. Track the device cursor separately from
   * the source frame where playback began. */
  double second, submitted, consumed, origin, base;
  unsigned int frames, outputFrames, next, queued;
  bool playing, paused;
  AudioCallback source;
  rAudioProcessor *processors;
  struct rAudioBuffer *nextSource;
  unsigned int rate, bits, channels;
} rAudioBuffer;

typedef struct AudioStream {
  rAudioBuffer *buffer;
  rAudioProcessor *processor;
  unsigned int sampleRate, sampleSize, channels;
} AudioStream;

typedef struct Sound {
  AudioStream stream;
  unsigned int frameCount;
} Sound;

static inline zx_value zr_audio_id(const char *op, double id) {
  zx_value request = zx_audio_command(op);
  zx_set(request, "id", id);
  return request;
}

static inline void zr_audio_control(const char *op, double id) {
  zx_audio_request(zr_audio_id(op, id));
}

static inline bool zr_audio_flag(zx_value request, const char *key) {
  return zxv_truth(zx_get(zx_audio_request(request), key));
}

static inline double zr_audio_number(zx_value request, const char *key) {
  zx_value value = zx_get(zx_audio_request(request), key);
  return zxv_is_number(value) ? zxv_as_number(value) : 0;
}

static inline bool IsAudioDeviceReady(void) {
  return zr_audio_flag(zx_audio_command("deviceReady"), "ready");
}

static inline void InitAudioDevice(void) {
  // The native service acknowledges mixer startup before its output stream
  // opens. A browser waiting for user activation does not acknowledge ready.
  if (!zr_audio_flag(zx_audio_command("deviceOpen"), "ready")) {
    return;
  }
  double deadline = GetTime() + 3;
  while (!IsAudioDeviceReady() && GetTime() < deadline) {
    WaitTime(0.001);
  }
}

static inline void zr_close_mix(void);

static inline void CloseAudioDevice(void) {
  zr_close_mix();
  zx_audio_request(zx_audio_command("deviceClose"));
}

static inline void SetMasterVolume(float volume) {
  zx_value request = zx_audio_command("masterVolume");
  zx_set(request, "volume", zr_clamp(volume, 0, 1));
  zx_audio_request(request);
}

static inline float GetMasterVolume(void) {
  return zr_audio_number(zx_audio_command("masterState"), "volume");
}

static inline bool IsAudioStreamValid(AudioStream stream) {
  return stream.buffer && stream.sampleRate && stream.sampleSize && stream.channels;
}

static inline bool IsSoundValid(Sound sound) {
  return sound.frameCount && IsAudioStreamValid(sound.stream);
}

static inline Sound zr_new_sound(double id, unsigned int frames) {
  Sound sound = {0};
  rAudioBuffer *b = calloc(1, sizeof(rAudioBuffer));
  if (!b) {
    return sound;
  }
  b->pcm = id;
  b->volume = b->pitch = 1;
  sound.stream = (AudioStream){b, NULL, 48000, 32, 2};
  sound.frameCount = frames;
  return sound;
}

static inline Sound LoadSoundFromWave(Wave wave) {
  Sound sound = {0};
  if (!IsWaveValid(wave) || wave.channels > 2 ||
      (wave.sampleSize != 8 && wave.sampleSize != 16 && wave.sampleSize != 32) ||
      wave.frameCount > 2147483647u / 4 / wave.channels || !IsAudioDeviceReady()) {
    return sound;
  }
  bool convert =
      wave.sampleRate != 48000 || wave.channels != 2 || wave.sampleSize != 32;
  if (convert) {
    if (ceil(wave.frameCount * 48000.0 / wave.sampleRate) > 33554432) {
      return sound;
    }
    wave = WaveCopy(wave);
    WaveFormat(&wave, 48000, 32, 2);
    if (!wave.data || wave.sampleRate != 48000 || wave.channels != 2 ||
        wave.sampleSize != 32) {
      UnloadWave(wave);
      return sound;
    }
  }
  double id = zx_audio_pcm_create(wave.data, wave.frameCount);
  if (id) {
    sound = zr_new_sound(id, wave.frameCount);
    if (!sound.stream.buffer) {
      zr_audio_control("unload", id);
    }
  }
  if (convert) {
    UnloadWave(wave);
  }
  return sound;
}

static inline Sound LoadSound(const char *fileName) {
  Wave wave = LoadWave(fileName);
  Sound sound = LoadSoundFromWave(wave);
  UnloadWave(wave);
  return sound;
}

static inline Sound LoadSoundAlias(Sound source) {
  if (!IsSoundValid(source)) {
    return (Sound){0};
  }
  return zr_new_sound(source.stream.buffer->pcm, source.frameCount);
}

static inline void StopSound(Sound sound) {
  rAudioBuffer *b = sound.stream.buffer;
  if (b && b->voice) {
    zr_audio_control("stop", b->voice);
    b->voice = 0;
  }
}

static inline void UnloadSoundAlias(Sound alias) {
  StopSound(alias);
  free(alias.stream.buffer);
}

static inline void UnloadSound(Sound sound) {
  if (sound.stream.buffer) {
    StopSound(sound);
    zr_audio_control("unload", sound.stream.buffer->pcm);
    free(sound.stream.buffer);
  }
}

static inline void UpdateSound(Sound sound, const void *data, int frameCount) {
  if (!IsSoundValid(sound) || !data || frameCount < 0 ||
      (unsigned int)frameCount > sound.frameCount) {
    return;
  }
  StopSound(sound);
  if (frameCount &&
      !zx_audio_pcm_write(sound.stream.buffer->pcm, 0, data, frameCount)) {
    TraceLog(LOG_WARNING, "Could not update sound samples");
  }
}

static inline float zr_pan_gain(float x) {
  return 0.5f * x * (3 - x * x);
}

static inline void zr_voice_params(zx_value request, rAudioBuffer *b) {
  float right = (b->pan + 1) * 0.5f;
  zx_set(request, "rate", b->pitch);
  zx_set(request, "leftGain", zr_pan_gain(1 - right));
  zx_set(request, "rightGain", zr_pan_gain(right));
}

static inline void zr_voice_settings(rAudioBuffer *b) {
  if (!b->voice) {
    return;
  }
  zx_value request = zr_audio_id("voiceState", b->voice);
  zr_voice_params(request, b);
  zx_audio_request(request);
}

static inline void PlaySound(Sound sound) {
  if (!IsSoundValid(sound) || !IsAudioDeviceReady()) {
    return;
  }
  StopSound(sound);
  rAudioBuffer *b = sound.stream.buffer;
  zx_value request = zx_audio_command("play");
  zx_set(request, "sound", b->pcm);
  zx_set(request, "volume", b->volume);
  zr_voice_params(request, b);
  b->voice = zr_audio_number(request, "id");
}

static inline bool IsSoundPlaying(Sound sound) {
  rAudioBuffer *b = sound.stream.buffer;
  return b && b->voice && zr_audio_flag(zr_audio_id("playing", b->voice), "playing");
}

static inline void PauseSound(Sound sound) {
  rAudioBuffer *b = sound.stream.buffer;
  if (b && b->voice) {
    zr_audio_control("pause", b->voice);
  }
}

static inline void ResumeSound(Sound sound) {
  rAudioBuffer *b = sound.stream.buffer;
  if (b && b->voice) {
    zr_audio_control("resume", b->voice);
  }
}

static inline void SetSoundPan(Sound sound, float pan) {
  rAudioBuffer *b = sound.stream.buffer;
  if (b) {
    b->pan = zr_clamp(pan, -1, 1);
    zr_voice_settings(b);
  }
}

static inline void SetSoundPitch(Sound sound, float pitch) {
  rAudioBuffer *b = sound.stream.buffer;
  if (b && pitch > 0) {
    b->pitch = pitch;
    zr_voice_settings(b);
  }
}

static inline void SetSoundVolume(Sound sound, float volume) {
  rAudioBuffer *b = sound.stream.buffer;
  if (b) {
    b->volume = volume;
    if (b->voice) {
      zx_value request = zr_audio_id("volume", b->voice);
      zx_set(request, "volume", volume);
      zx_audio_request(request);
    }
  }
}
