/* rlgl blend factors and equations use the OpenGL numeric values. */
#define RL_ZERO 0
#define RL_ONE 1
#define RL_SRC_COLOR 0x0300
#define RL_ONE_MINUS_SRC_COLOR 0x0301
#define RL_SRC_ALPHA 0x0302
#define RL_ONE_MINUS_SRC_ALPHA 0x0303
#define RL_DST_ALPHA 0x0304
#define RL_ONE_MINUS_DST_ALPHA 0x0305
#define RL_DST_COLOR 0x0306
#define RL_ONE_MINUS_DST_COLOR 0x0307
#define RL_SRC_ALPHA_SATURATE 0x0308
#define RL_CONSTANT_COLOR 0x8001
#define RL_ONE_MINUS_CONSTANT_COLOR 0x8002
#define RL_CONSTANT_ALPHA 0x8003
#define RL_ONE_MINUS_CONSTANT_ALPHA 0x8004
#define RL_FUNC_ADD 0x8006
#define RL_MIN 0x8007
#define RL_MAX 0x8008
#define RL_FUNC_SUBTRACT 0x800A
#define RL_FUNC_REVERSE_SUBTRACT 0x800B

typedef struct {
  int src, dst, equation;
} zr_blend_rule;

typedef struct {
  zr_blend_rule rgb, alpha;
} zr_blend_pair;

static int zr_blend_mode;
static zr_blend_pair zr_custom, zr_separate, zr_blending;

static inline bool zr_valid_factor(int f) {
  return f == RL_ZERO || f == RL_ONE ||
         (f >= RL_SRC_COLOR && f <= RL_SRC_ALPHA_SATURATE) ||
         (f >= RL_CONSTANT_COLOR && f <= RL_ONE_MINUS_CONSTANT_ALPHA);
}

static inline bool zr_valid_rule(zr_blend_rule r) {
  return zr_valid_factor(r.src) && zr_valid_factor(r.dst) &&
         ((r.equation >= RL_FUNC_ADD && r.equation <= RL_MAX) ||
          r.equation == RL_FUNC_SUBTRACT || r.equation == RL_FUNC_REVERSE_SUBTRACT);
}

static inline void rlSetBlendFactors(int src, int dst, int equation) {
  zr_blend_rule rule = {src, dst, equation};
  if (zr_valid_rule(rule)) {
    zr_custom = (zr_blend_pair){rule, rule};
  }
}

static inline void rlSetBlendFactorsSeparate(int srcRGB, int dstRGB, int srcAlpha,
                                             int dstAlpha, int eqRGB, int eqAlpha) {
  zr_blend_pair rules = {{srcRGB, dstRGB, eqRGB}, {srcAlpha, dstAlpha, eqAlpha}};
  if (zr_valid_rule(rules.rgb) && zr_valid_rule(rules.alpha)) {
    zr_separate = rules;
  }
}

static inline void BeginBlendMode(int mode) {
  if (mode < BLEND_ALPHA || mode > BLEND_CUSTOM_SEPARATE) {
    return;
  }
  if (mode == BLEND_CUSTOM || mode == BLEND_CUSTOM_SEPARATE) {
    zr_blending = mode == BLEND_CUSTOM ? zr_custom : zr_separate;
  }
  zr_blend_mode = mode;
}

static inline void EndBlendMode(void) {
  zr_blend_mode = BLEND_ALPHA;
}

static inline int zr_factor(int factor, int s, int d, int sa, int da, bool alpha) {
  switch (factor) {
  case RL_SRC_COLOR:
    return s;
  case RL_ONE_MINUS_SRC_COLOR:
    return 255 - s;
  case RL_DST_COLOR:
    return d;
  case RL_ONE_MINUS_DST_COLOR:
    return 255 - d;
  case RL_SRC_ALPHA:
    return sa;
  case RL_ONE_MINUS_SRC_ALPHA:
    return 255 - sa;
  case RL_DST_ALPHA:
    return da;
  case RL_ONE_MINUS_DST_ALPHA:
    return 255 - da;
  case RL_SRC_ALPHA_SATURATE:
    return alpha ? 255 : (sa < 255 - da ? sa : 255 - da);
  // rlgl leaves the constant blend color at transparent black.
  case RL_ONE:
  case RL_ONE_MINUS_CONSTANT_COLOR:
  case RL_ONE_MINUS_CONSTANT_ALPHA:
    return 255;
  default:
    return 0;
  }
}

static inline int zr_blend_channel(int s, int d, int sa, int da, bool alpha) {
  zr_blend_rule r = alpha ? zr_blending.alpha : zr_blending.rgb;
  if (r.equation == RL_MIN) {
    return s < d ? s : d;
  }
  if (r.equation == RL_MAX) {
    return s > d ? s : d;
  }
  int left = (s * zr_factor(r.src, s, d, sa, da, alpha) + 127) / 255;
  int right = (d * zr_factor(r.dst, s, d, sa, da, alpha) + 127) / 255;
  if (r.equation == RL_FUNC_SUBTRACT) {
    return left - right;
  }
  if (r.equation == RL_FUNC_REVERSE_SUBTRACT) {
    return right - left;
  }
  return left + right;
}
