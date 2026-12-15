/* These functions share the calling C program's stdio namespace. */
#ifndef ZIRAN_STDIO_H
#include <sys/stat.h>
#endif

static inline bool FileExists(const char *path) {
#ifndef ZIRAN_STDIO_H
  struct stat info;
  return path && stat(path, &info) == 0;
#else
  FILE *file = path ? fopen(path, "rb") : NULL;
  if (!file) {
    return false;
  }
  fclose(file);
  return true;
#endif
}

static inline bool IsPathFile(const char *path) {
#ifdef ZIRAN_STDIO_H
  return FileExists(path);
#else
  struct stat info;
  if (!path || stat(path, &info) != 0) {
    return false;
  }
#ifdef _WIN32
  return (info.st_mode & _S_IFMT) == _S_IFREG;
#else
  return S_ISREG(info.st_mode);
#endif
#endif
}

static inline bool IsPathDirectory(const char *path) {
  return !IsPathFile(path);
}

static inline unsigned char *zr_read_file(const char *path, int *size) {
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

static inline bool zr_write_file(const char *path, const void *data, int n) {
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

typedef unsigned char *(*LoadFileDataCallback)(const char *, int *);
static LoadFileDataCallback zr_load_data;

static inline void SetLoadFileDataCallback(LoadFileDataCallback callback) {
  zr_load_data = callback;
}

typedef bool (*SaveFileDataCallback)(const char *, const void *, int);
static SaveFileDataCallback zr_save_data;

static inline void SetSaveFileDataCallback(SaveFileDataCallback callback) {
  zr_save_data = callback;
}

typedef char *(*LoadFileTextCallback)(const char *);
static LoadFileTextCallback zr_load_text;

static inline void SetLoadFileTextCallback(LoadFileTextCallback callback) {
  zr_load_text = callback;
}

typedef bool (*SaveFileTextCallback)(const char *, const char *);
static SaveFileTextCallback zr_save_text;

static inline void SetSaveFileTextCallback(SaveFileTextCallback callback) {
  zr_save_text = callback;
}

static inline unsigned char *LoadFileData(const char *path, int *size) {
  int localSize = 0;
  if (!size) {
    size = &localSize;
  }
  *size = 0;
  return zr_load_data ? zr_load_data(path, size) : zr_read_file(path, size);
}

static inline bool SaveFileData(const char *path, const void *data, int size) {
  return zr_save_data ? zr_save_data(path, data, size)
                      : zr_write_file(path, data, size);
}

static inline char *LoadFileText(const char *path) {
  return zr_load_text ? zr_load_text(path) : (char *)zr_read_file(path, NULL);
}

static inline void UnloadFileText(char *p) {
  free(p);
}

static inline bool SaveFileText(const char *path, const char *text) {
  return zr_save_text ? zr_save_text(path, text)
                      : text && zr_write_file(path, text, (int)strlen(text));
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
