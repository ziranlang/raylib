/* These functions share the calling C program's stdio namespace. */
static inline bool FileExists(const char *path) {
  FILE *file = path ? fopen(path, "rb") : NULL;
  if (!file) {
    return false;
  }
  fclose(file);
  return true;
}

static inline bool IsPathFile(const char *path) {
  return FileExists(path);
}

static inline bool IsPathDirectory(const char *path) {
  return !IsPathFile(path);
}

static inline unsigned char *LoadFileData(const char *path, int *size) {
  if (size) {
    *size = 0;
  }
  FILE *f = path ? fopen(path, "rb") : NULL;
  if (!f) {
    return NULL;
  }
  long n = fseek(f, 0, SEEK_END) ? -1 : ftell(f);
  if (n < 0 || n >= 2147483647 || fseek(f, 0, SEEK_SET)) {
    fclose(f);
    return NULL;
  }
  unsigned char *p = malloc(n + 1);
  if (p && fread(p, 1, n, f) != (size_t)n) {
    free(p);
    p = NULL;
  }
  fclose(f);
  if (p) {
    p[n] = 0;
    if (size) {
      *size = (int)n;
    }
  }
  return p;
}

static inline void UnloadFileData(unsigned char *data) {
  free(data);
}

static inline bool SaveFileData(const char *path, const void *data, int n) {
  if (!path || n < 0 || (!data && n)) {
    return false;
  }
  FILE *f = fopen(path, "wb");
  if (!f) {
    return false;
  }
  bool ok = fwrite(data, 1, n, f) == (size_t)n;
  return fclose(f) == 0 && ok;
}

static inline char *LoadFileText(const char *path) {
  return (char *)LoadFileData(path, NULL);
}

static inline void UnloadFileText(char *p) {
  free(p);
}

static inline bool SaveFileText(const char *path, const char *text) {
  return text && SaveFileData(path, (void *)text, (int)strlen(text));
}

static inline int FileRename(const char *from, const char *to) {
  return rename(from, to);
}

static inline int FileRemove(const char *path) {
  return remove(path);
}

static inline int FileCopy(const char *from, const char *to) {
  int n;
  unsigned char *data = LoadFileData(from, &n);
  if (!data) {
    return -1;
  }
  int status = SaveFileData(to, data, n) ? 0 : -1;
  free(data);
  return status;
}

static inline int FileMove(const char *from, const char *to) {
  return rename(from, to);
}

static inline int FileTextFindIndex(const char *path, const char *search) {
  char *text = LoadFileText(path);
  if (!text) {
    return -1;
  }
  int i = TextFindIndex(text, search);
  free(text);
  return i;
}

static inline int FileTextReplace(const char *path, const char *search,
                                  const char *replacement) {
  char *text = LoadFileText(path);
  if (!text) {
    return -1;
  }
  char *next = TextReplaceAlloc(text, search, replacement);
  int result = next && SaveFileText(path, next) ? 0 : -1;
  free(text);
  free(next);
  return result;
}
