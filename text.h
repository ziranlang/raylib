/* Byte offsets match the raylib text helpers. Returned scratch strings are
 * valid until the next call to the same helper in this translation unit. */
static inline unsigned int TextLength(const char *s) {
  return s ? (unsigned int)strlen(s) : 0;
}

static inline bool TextIsEqual(const char *a, const char *b) {
  return a && b && strcmp(a, b) == 0;
}

static inline int TextCopy(char *dst, const char *src) {
  int n = TextLength(src);
  if (dst && src) {
    memcpy(dst, src, n + 1);
  }
  return n;
}

static inline void TextAppend(char *dst, const char *src, int *at) {
  if (dst && src && at && *at >= 0) {
    *at += TextCopy(dst + *at, src);
  }
}

static inline int TextFindIndex(const char *s, const char *part) {
  const char *p = s && part ? strstr(s, part) : NULL;
  return p ? (int)(p - s) : -1;
}

static inline int TextToInteger(const char *s) {
  return s ? atoi(s) : 0;
}

static inline float TextToFloat(const char *s) {
  return s ? (float)atof(s) : 0;
}

static inline char *zr_case(char *out, const char *src, int from, int to) {
  int i = 0;
  while (src && src[i] && i < 1023) {
    int c = src[i];
    out[i] = c >= from && c < from + 26 ? c - from + to : c;
    i++;
  }
  out[i] = 0;
  return out;
}

static inline char *TextToUpper(const char *s) {
  static char upper[1024];
  return zr_case(upper, s, 'a', 'A');
}

static inline char *TextToLower(const char *s) {
  static char lower[1024];
  return zr_case(lower, s, 'A', 'a');
}

static inline const char *TextSubtext(const char *s, int at, int count) {
  static char out[1024];
  int n = TextLength(s);
  if (at < 0) {
    at = 0;
  }
  if (count > n - at) {
    count = n - at;
  }
  if (count < 0) {
    count = 0;
  }
  if (count > 1023) {
    count = 1023;
  }
  if (count) {
    memcpy(out, s + at, count);
  }
  out[count] = 0;
  return out;
}

static inline const char *GetFileName(const char *path) {
  const char *base = path;
  for (const char *p = path; p && *p; p++) {
    if (*p == '/' || *p == '\\') {
      base = p + 1;
    }
  }
  return base;
}

static inline const char *GetFileExtension(const char *path) {
  const char *base = GetFileName(path), *ext = NULL;
  for (const char *p = base; p && *p; p++) {
    if (*p == '.' && p != base) {
      ext = p;
    }
  }
  return ext;
}

static inline const char *GetFileNameWithoutExt(const char *path) {
  static char out[4096];
  const char *base = GetFileName(path), *ext = GetFileExtension(path);
  int n = ext ? (int)(ext - base) : (int)TextLength(base);
  if (n > 4095) {
    n = 4095;
  }
  if (n) {
    memcpy(out, base, n);
  }
  out[n] = 0;
  return out;
}

static inline bool IsPathAbsolute(const char *path) {
  return path && path[0] == '/';
}
