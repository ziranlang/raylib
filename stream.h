/* Two independently refillable PCM blocks. Source frames use the requested
 * rate and format, while queue positions are in 48 kHz stereo frames. */
static int zr_stream_size;

static inline void SetAudioStreamBufferSizeDefault(int size) {
  if (size >= 0) {
    zr_stream_size = size;
  }
}

static inline AudioStream LoadAudioStream(unsigned int rate, unsigned int bits,
                                          unsigned int channels) {
  AudioStream stream = {0};
  if (!rate || (bits != 8 && bits != 16 && bits != 32) || !channels || channels > 2 ||
      !IsAudioDeviceReady()) {
    return stream;
  }
  int n = zr_stream_size ? zr_stream_size : 12800;
  if (n < 480) {
    n = 480;
  }
  double output = ceil(n * 48000.0 / rate);
  if (n > 2147483647 / 8 || output < 1 || output > 2147483647 / 8) {
    return stream;
  }
  rAudioBuffer *b = calloc(1, sizeof(rAudioBuffer));
  if (!b) {
    return stream;
  }
  b->rate = rate;
  b->bits = bits;
  b->channels = channels;
  b->frames = n;
  b->outputFrames = (unsigned int)output;
  b->volume = b->pitch = 1;
  b->pcm = zx_audio_pcm_begin(b->outputFrames);
  if (b->pcm) {
    b->second = zx_audio_pcm_begin(b->outputFrames);
  }
  if (!b->second) {
    if (b->pcm) {
      zr_audio_control("unload", b->pcm);
    }
    free(b);
    return stream;
  }
  return (AudioStream){b, NULL, rate, bits, channels};
}

static inline void zr_stream_reset(rAudioBuffer *b) {
  if (b->voice) {
    zr_audio_control("stop", b->voice);
  }
  b->voice = 0;
  b->submitted = b->consumed = 0;
  b->queued = b->next = 0;
}

static inline void StopAudioStream(AudioStream stream) {
  rAudioBuffer *b = stream.buffer;
  if (!b) {
    return;
  }
  zr_stream_reset(b);
  b->playing = b->paused = false;
  b->origin = 0;
}

static rAudioBuffer *zr_sources;
static rAudioProcessor *zr_mixed, *zr_mix_next;
static bool zr_processing_mix;
static inline void zr_stream_fill(rAudioBuffer *b);

static inline void zr_stream_pump(void) {
  for (rAudioBuffer *b = zr_sources; b; b = b->nextSource) {
    zr_stream_fill(b);
  }
  if (!zr_processing_mix && !zx_audio_mix_pump()) {
    TraceLog(LOG_ERROR, "Mixed audio processing failed. Reopen the audio device.");
  }
}

static inline void SetAudioStreamCallback(AudioStream stream, AudioCallback callback) {
  rAudioBuffer *b = stream.buffer;
  if (!b || !b->second) {
    return;
  }
  if (!b->source && callback) {
    b->nextSource = zr_sources;
    zr_sources = b;
    zr_pump_audio = zr_stream_pump;
  } else if (b->source && !callback) {
    rAudioBuffer **link = &zr_sources;
    while (*link && *link != b) {
      link = &(*link)->nextSource;
    }
    if (*link) {
      *link = b->nextSource;
    }
    b->nextSource = NULL;
    if (!zr_sources && !zr_mixed) {
      zr_pump_audio = NULL;
    }
  }
  b->source = callback;
  zr_stream_fill(b);
}

static inline void zr_mix_block(void *data, unsigned int frames) {
  zr_processing_mix = true;
  // A callback may remove itself or a later registration. Advance the
  // cursor before invoking it and unlink removed successors below.
  zr_mix_next = zr_mixed;
  while (zr_mix_next) {
    AudioCallback process = zr_mix_next->process;
    zr_mix_next = zr_mix_next->next;
    process(data, frames);
  }
  zr_processing_mix = false;
}

static inline bool zr_attach_processor(rAudioProcessor **link, AudioCallback process) {
  if (!process) {
    return false;
  }
  while (*link) {
    link = &(*link)->next;
  }
  rAudioProcessor *node = calloc(1, sizeof(rAudioProcessor));
  if (!node) {
    return false;
  }
  node->process = process;
  *link = node;
  return true;
}

static inline void zr_detach_processor(rAudioProcessor **link, AudioCallback process) {
  while (*link) {
    rAudioProcessor *node = *link;
    if (node->process == process) {
      *link = node->next;
      if (node == zr_mix_next) {
        zr_mix_next = node->next;
      }
      free(node);
    } else {
      link = &node->next;
    }
  }
}

static inline void AttachAudioStreamProcessor(AudioStream stream,
                                              AudioCallback process) {
  if (stream.buffer && stream.buffer->second) {
    zr_attach_processor(&stream.buffer->processors, process);
  }
}

static inline void DetachAudioStreamProcessor(AudioStream stream,
                                              AudioCallback process) {
  if (stream.buffer && process) {
    zr_detach_processor(&stream.buffer->processors, process);
  }
}

static inline void AttachAudioMixedProcessor(AudioCallback process) {
  if (!process || zr_processing_mix || !IsAudioDeviceReady()) {
    return;
  }
  bool first = !zr_mixed;
  if (!zr_attach_processor(&zr_mixed, process)) {
    return;
  }
  if (first && !zx_audio_mix_begin(zr_mix_block)) {
    zr_detach_processor(&zr_mixed, process);
    TraceLog(LOG_WARNING, "Could not process mixed audio");
    return;
  }
  zr_pump_audio = zr_stream_pump;
}

static inline void DetachAudioMixedProcessor(AudioCallback process) {
  if (!zr_mixed || !process) {
    return;
  }
  zr_detach_processor(&zr_mixed, process);
  if (!zr_mixed) {
    if (!zx_audio_mix_end()) {
      TraceLog(LOG_ERROR, "Mixed audio processing failed. Reopen the audio device.");
    }
    if (!zr_sources) {
      zr_pump_audio = NULL;
    }
  }
}

static inline void zr_close_mix(void) {
  while (zr_mixed) {
    DetachAudioMixedProcessor(zr_mixed->process);
  }
}

static inline void UnloadAudioStream(AudioStream stream) {
  rAudioBuffer *b = stream.buffer;
  if (!b) {
    return;
  }
  StopAudioStream(stream);
  SetAudioStreamCallback(stream, NULL);
  while (b->processors) {
    DetachAudioStreamProcessor(stream, b->processors->process);
  }
  zr_audio_control("unload", b->pcm);
  zr_audio_control("unload", b->second);
  free(b);
}

static inline void PlayAudioStream(AudioStream stream) {
  rAudioBuffer *b = stream.buffer;
  if (!b || !IsAudioDeviceReady()) {
    return;
  }
  zr_stream_reset(b);
  b->playing = true;
  b->paused = false;
  zr_stream_fill(b);
}

static inline void PauseAudioStream(AudioStream stream) {
  rAudioBuffer *b = stream.buffer;
  if (!b || !b->playing) {
    return;
  }
  if (b->voice) {
    zr_audio_control("pause", b->voice);
  }
  b->paused = true;
}

static inline void ResumeAudioStream(AudioStream stream) {
  rAudioBuffer *b = stream.buffer;
  if (!b || !b->playing) {
    return;
  }
  if (b->voice) {
    zr_audio_control("resume", b->voice);
  }
  b->paused = false;
  zr_stream_fill(b);
}

static inline bool IsAudioStreamPlaying(AudioStream stream) {
  rAudioBuffer *b = stream.buffer;
  zr_stream_fill(b);
  return b && b->playing && !b->paused && IsAudioDeviceReady();
}

static inline void SetAudioStreamVolume(AudioStream stream, float v) {
  SetSoundVolume((Sound){stream, 0}, v);
}

static inline void SetAudioStreamPan(AudioStream stream, float v) {
  SetSoundPan((Sound){stream, 0}, v);
}

static inline void SetAudioStreamPitch(AudioStream stream, float v) {
  SetSoundPitch((Sound){stream, 0}, v);
}

/* A voice reports cumulative positions across queued blocks. A drained
 * queue starts a new voice at the preceding submission boundary. */
static inline void zr_stream_poll(rAudioBuffer *b) {
  if (!b->voice || !b->queued) {
    return;
  }
  zx_value reply = zx_audio_request(zr_audio_id("tell", b->voice));
  zx_value cursor = zx_get(reply, "frames");
  if (!zxv_is_number(cursor)) {
    b->consumed = b->submitted;
    b->voice = 0;
    b->queued = 0;
    return;
  }
  double played = b->base + zxv_as_number(cursor);
  if (played > b->consumed) {
    b->consumed = played;
  }
  while (b->queued && b->consumed >= b->submitted - (b->queued - 1) * b->outputFrames) {
    b->queued--;
  }
  if (!b->queued) {
    zr_audio_control("stop", b->voice);
    b->voice = 0;
  }
}

static inline bool IsAudioStreamProcessed(AudioStream stream) {
  rAudioBuffer *b = stream.buffer;
  if (!b) {
    return false;
  }
  zr_stream_poll(b);
  return b->queued < 2;
}

static inline bool zr_stream_submit(AudioStream stream, const void *data, int frames) {
  rAudioBuffer *b = stream.buffer;
  if (!b || (!data && !b->source) || frames < 0 || (unsigned)frames > b->frames ||
      !IsAudioStreamProcessed(stream)) {
    return false;
  }
  int bytes = stream.channels * (stream.sampleSize / 8);
  Wave wave = {b->frames, stream.sampleRate, stream.sampleSize, stream.channels,
               calloc(b->frames, bytes)};
  if (!wave.data) {
    return false;
  }
  /* Unsigned 8-bit PCM is silent at the midpoint. */
  if (stream.sampleSize == 8 && (unsigned)frames < b->frames) {
    memset((unsigned char *)wave.data + frames * bytes, 128,
           (b->frames - frames) * bytes);
  }
  if (data) {
    memcpy(wave.data, data, frames * bytes);
  } else {
    b->source(wave.data, wave.frameCount);
  }
  WaveFormat(&wave, 48000, 32, 2);
  double id = b->next ? b->second : b->pcm;
  bool ok = wave.sampleRate == 48000 && wave.sampleSize == 32 && wave.channels == 2 &&
            wave.frameCount == b->outputFrames;
  if (ok) {
    for (rAudioProcessor *node = b->processors; node; node = node->next) {
      node->process(wave.data, wave.frameCount);
    }
    ok = zx_audio_pcm_write(id, 0, wave.data, wave.frameCount);
  }
  UnloadWave(wave);
  if (!ok) {
    return false;
  }
  if (b->playing) {
    zr_stream_poll(b);
    zx_value part = zx_object();
    zx_set(part, "sound", id);
    zx_value parts = zx_array();
    zx_set(parts, 0, part);
    if (b->voice) {
      zx_value q = zr_audio_id("queue", b->voice);
      zx_set(q, "parts", parts);
      if (zr_audio_number(q, "queued") <= 0) {
        return false;
      }
    } else {
      zx_value q = zx_audio_command("play");
      zx_set(q, "queue", zx_bool(1));
      zx_set(q, "parts", parts);
      zx_set(q, "volume", b->volume);
      zx_set(q, "paused", zx_bool(b->paused));
      zr_voice_params(q, b);
      b->base = b->submitted;
      b->voice = zr_audio_number(q, "id");
      if (!b->voice) {
        b->playing = false;
        return false;
      }
    }
  }
  b->next = 1 - b->next;
  b->queued++;
  b->submitted += b->outputFrames;
  return true;
}

/* Refill at most two blocks per turn even if rendering them took longer
 * than playback. A paused stream must not advance its source. */
static inline void zr_stream_fill(rAudioBuffer *b) {
  if (!b || !b->source || !b->playing || b->paused) {
    return;
  }
  AudioStream stream = {b, NULL, b->rate, b->bits, b->channels};
  for (int i = 0; i < 2; i++) {
    if (!zr_stream_submit(stream, NULL, b->frames)) {
      break;
    }
  }
}

static inline void UpdateAudioStream(AudioStream stream, const void *data, int frames) {
  if (!data || !zr_stream_submit(stream, data, frames)) {
    TraceLog(LOG_WARNING, "Could not enqueue audio frames");
  }
}
