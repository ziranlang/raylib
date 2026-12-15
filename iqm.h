/* Inter-Quake Model v2 animation tracks. Decode little-endian channels
 * without imposing a native struct layout or alignment on file contents. */
static inline unsigned zr_iqm_word(const unsigned char *p) {
  return zr_wave_uint(p, 4);
}

static inline float zr_iqm_float(const unsigned char *p) {
  unsigned bits = zr_iqm_word(p), exponent = (bits >> 23) & 255,
           mantissa = bits & 0x7fffff;
  if (exponent == 255) {
    return mantissa ? NAN : ((bits >> 31) ? -INFINITY : INFINITY);
  }
  double value = ldexp(exponent ? mantissa + 8388608 : mantissa,
                       exponent ? (int)exponent - 150 : -149);
  return (bits >> 31) ? -value : value;
}

static inline bool zr_iqm_range(unsigned length, unsigned offset, unsigned count,
                                unsigned stride) {
  return offset <= length && (!stride || count <= (length - offset) / stride);
}

static inline Transform zr_iqm_pose(float *f, Transform *parent) {
  Transform pose = {{f[0], f[1], f[2]}, {f[3], f[4], f[5], f[6]}, {f[7], f[8], f[9]}};
  Quaternion b = pose.rotation;
  float len = sqrt(b.x * b.x + b.y * b.y + b.z * b.z + b.w * b.w);
  if (len > 0) {
    b = (Quaternion){b.x / len, b.y / len, b.z / len, b.w / len};
  }
  pose.rotation = b;
  if (parent) {
    Quaternion a = parent->rotation;
    pose.rotation = (Quaternion){a.w * b.x + a.x * b.w + a.y * b.z - a.z * b.y,
                                 a.w * b.y - a.x * b.z + a.y * b.w + a.z * b.x,
                                 a.w * b.z + a.x * b.y - a.y * b.x + a.z * b.w,
                                 a.w * b.w - a.x * b.x - a.y * b.y - a.z * b.z};
    Transform rigid = *parent;
    rigid.scale = (Vector3){1, 1, 1};
    pose.translation = zr_Vector3Transform(pose.translation, zr_pose_matrix(rigid));
    pose.scale =
        (Vector3){pose.scale.x * parent->scale.x, pose.scale.y * parent->scale.y,
                  pose.scale.z * parent->scale.z};
  }
  return pose;
}

static inline ModelAnimation *zr_decode_iqm(const unsigned char *data, unsigned size,
                                            int *count) {
  if (size < 124 || memcmp(data, "INTERQUAKEMODEL", 16) ||
      zr_iqm_word(data + 16) != 2 || zr_iqm_word(data + 20) != size) {
    return NULL;
  }
  unsigned names = zr_iqm_word(data + 28), text = zr_iqm_word(data + 32);
  unsigned bones = zr_iqm_word(data + 76), poses = zr_iqm_word(data + 80);
  unsigned n = zr_iqm_word(data + 84), clips = zr_iqm_word(data + 88);
  unsigned frames = zr_iqm_word(data + 92), channels = zr_iqm_word(data + 96),
           samples = zr_iqm_word(data + 100);
  if (!n || !bones || !frames || !zr_iqm_range(size, text, names, 1) ||
      !zr_iqm_range(size, poses, bones, 88) || !zr_iqm_range(size, clips, n, 20) ||
      channels > size / 2 || !zr_iqm_range(size, samples, frames, channels * 2) ||
      frames > 2147483647 / sizeof(Transform) / bones ||
      n > 2147483647 / sizeof(ModelAnimation)) {
    return NULL;
  }
  unsigned active = 0;
  for (unsigned i = 0; i < bones; i++) {
    const unsigned char *p = data + poses + 88 * i;
    int parent = (int)zr_iqm_word(p);
    unsigned mask = zr_iqm_word(p + 4);
    if (parent < -1 || parent >= (int)i || mask > 1023) {
      return NULL;
    }
    while (mask) {
      active += mask & 1;
      mask >>= 1;
    }
  }
  if (active != channels) {
    return NULL;
  }
  ModelAnimation *animations = calloc(n, sizeof(ModelAnimation));
  if (!animations) {
    return NULL;
  }
  bool ok = true;
  for (unsigned a = 0; a < n && ok; a++) {
    const unsigned char *clip = data + clips + a * 20;
    unsigned name = zr_iqm_word(clip), start = zr_iqm_word(clip + 4),
             length = zr_iqm_word(clip + 8);
    if (name >= names || start >= frames || !length || length > frames - start) {
      ok = false;
      break;
    }
    ModelAnimation *anim = animations + a;
    anim->boneCount = bones;
    anim->keyframeCount = length;
    for (unsigned j = 0;
         j < sizeof(anim->name) - 1 && j < names - name && data[text + name + j]; j++) {
      anim->name[j] = data[text + name + j];
    }
    anim->keyframePoses = calloc(length, sizeof(ModelAnimPose));
    if (!anim->keyframePoses) {
      ok = false;
      break;
    }
    unsigned cursor = samples + start * channels * 2;
    for (unsigned j = 0; j < length; j++) {
      Transform *frame = calloc(bones, sizeof(Transform));
      if (!frame) {
        ok = false;
        break;
      }
      anim->keyframePoses[j] = frame;
      for (unsigned i = 0; i < bones; i++) {
        const unsigned char *p = data + poses + 88 * i;
        int parent = (int)zr_iqm_word(p);
        unsigned mask = zr_iqm_word(p + 4);
        float f[10];
        for (int k = 0; k < 10; k++) {
          f[k] = zr_iqm_float(p + 8 + 4 * k);
          if (mask & (1u << k)) {
            f[k] += zr_wave_uint(data + cursor, 2) * zr_iqm_float(p + 48 + 4 * k);
            cursor += 2;
          }
        }
        frame[i] = zr_iqm_pose(f, parent < 0 ? NULL : frame + parent);
      }
    }
  }
  if (!ok) {
    UnloadModelAnimations(animations, n);
    return NULL;
  }
  *count = n;
  return animations;
}

static inline ModelAnimation *LoadModelAnimations(const char *fileName,
                                                  int *animCount) {
  if (!animCount) {
    return NULL;
  }
  *animCount = 0;
  if (!fileName || !IsFileExtension(fileName, ".iqm")) {
    return NULL;
  }
  int length = 0;
  unsigned char *data = LoadFileData(fileName, &length);
  if (!data) {
    return NULL;
  }
  ModelAnimation *animations =
      length > 0 ? zr_decode_iqm(data, length, animCount) : NULL;
  UnloadFileData(data);
  return animations;
}
