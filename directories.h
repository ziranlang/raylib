/* Queries use the caller's stdio namespace, including the image-local current
 * directory on ZX. Directory entries keep the caller's original path prefix. */
#if defined(ZIRAN_STDIO_H) || !defined(_WIN32)
#ifndef ZIRAN_STDIO_H
#include <dirent.h>
#include <unistd.h>
#if defined(__linux__) && !defined(_POSIX_C_SOURCE) && !defined(_GNU_SOURCE)
extern ssize_t readlink(const char *, char *, size_t);
#endif
#endif
typedef struct FilePathList {
  unsigned int count;
  char **paths;
} FilePathList;

static inline bool DirectoryExists(const char *path) {
#ifdef ZIRAN_STDIO_H
  __c_file *dir = __c_stat(path);
  return dir && dir->directory;
#else
  struct stat st;
  return path && !stat(path, &st) && S_ISDIR(st.st_mode);
#endif
}

static inline long GetFileModTime(const char *path) {
#ifdef ZIRAN_STDIO_H
  __c_file *f = __c_stat(path);
  return f ? f->modified : 0;
#else
  struct stat st;
  return path && !stat(path, &st) ? (long)st.st_mtime : 0;
#endif
}

static inline const char *GetWorkingDirectory(void) {
#ifdef ZIRAN_STDIO_H
  return __c_cwd;
#else
  static char path[FILENAME_MAX];
  return getcwd(path, sizeof(path));
#endif
}
#if defined(ZIRAN_STDIO_H) || defined(__linux__)
static inline const char *GetApplicationDirectory(void) {
#ifdef ZIRAN_STDIO_H
  /* The root is where a portable image starts, independent of chdir. */
  return __c_root.name;
#else
  static char path[FILENAME_MAX];
  ssize_t n = readlink("/proc/self/exe", path, sizeof(path));
  if (n <= 0 || (size_t)n >= sizeof(path)) {
    return NULL;
  }
  path[n] = 0;
  char *slash = strrchr(path, '/');
  if (!slash) {
    return NULL;
  }
  slash[1] = 0;
  return path;
#endif
}
#endif
static inline int ChangeDirectory(const char *path) {
  if (!path || !*path) {
    return -1;
  }
#ifdef ZIRAN_STDIO_H
  return __c_chdir(path);
#else
  return chdir(path);
#endif
}

static inline int MakeDirectory(const char *path) {
  if (!path || !*path || strlen(path) >= FILENAME_MAX) {
    return -1;
  }
  char name[FILENAME_MAX];
  strcpy(name, path);
  for (int i = 0;; i++) {
    if (name[i] && name[i] != '/' && name[i] != '\\') {
      continue;
    }
    bool last = !name[i];
    name[i] = 0;
    if (i && !DirectoryExists(name)) {
#ifdef ZIRAN_STDIO_H
      if (__c_mkdir(name)) {
        return -1;
      }
#else
      if (mkdir(name, 0777) && !DirectoryExists(name)) {
        return -1;
      }
#endif
    }
    if (last) {
      return 0;
    }
    name[i] = '/';
  }
}

static inline void UnloadDirectoryFiles(FilePathList list) {
  for (unsigned i = 0; i < list.count; i++) {
    free(list.paths[i]);
  }
  free(list.paths);
}

typedef struct zr_listing {
  FilePathList list;
  unsigned capacity;
  const char *filter;
  bool recurse, collect;
} zr_listing;

static inline bool zr_list_add(zr_listing *scan, const char *path, bool dir) {
  const char *filter = scan->filter;
  bool include = filter && strstr(filter, "*.*");
  if (dir) {
    include = include || (filter && strstr(filter, "DIRS*"));
  } else {
    include =
        include || !filter || strstr(filter, "FILES*") || IsFileExtension(path, filter);
  }
  if (!include) {
    return true;
  }
  FilePathList *list = &scan->list;
  if (scan->collect) {
    if (list->count == scan->capacity) {
      if (scan->capacity > 2147483647 / 2 / sizeof(char *)) {
        return false;
      }
      unsigned next = scan->capacity ? 2 * scan->capacity : 16;
      char **items = realloc(list->paths, next * sizeof(char *));
      if (!items) {
        return false;
      }
      scan->capacity = next;
      list->paths = items;
    }
    char *copy = malloc(strlen(path) + 1);
    if (!copy) {
      return false;
    }
    strcpy(copy, path);
    list->paths[list->count] = copy;
  }
  list->count++;
  return true;
}

typedef struct zr_scan_dir {
  const struct zr_scan_dir *parent;
#ifndef ZIRAN_STDIO_H
  struct stat info;
#endif
} zr_scan_dir;

static inline bool zr_scan_directory(zr_listing *scan, const char *base,
                                     const zr_scan_dir *parent) {
  zr_scan_dir current = {0};
  current.parent = parent;
#ifdef ZIRAN_STDIO_H
  __c_file *folder = __c_stat(base);
  if (!folder || !folder->directory) {
    return true;
  }
#else
  if (stat(base, &current.info)) {
    return true;
  }
  for (const zr_scan_dir *p = parent; p; p = p->parent) {
    if (p->info.st_dev == current.info.st_dev &&
        p->info.st_ino == current.info.st_ino) {
      return true;
    }
  }
  DIR *dir = opendir(base);
  if (!dir) {
    return true;
  }
#endif
  size_t n = strlen(base);
  bool ok = true;
#ifdef ZIRAN_STDIO_H
  for (__c_file *p = __c_files; ok && p; p = p->next) {
    const char *leaf = __c_child(p->name, folder->name);
    if (!leaf) {
      continue;
    }
#else
  struct dirent *entry;
  while (ok && (entry = readdir(dir))) {
    const char *leaf = entry->d_name;
    if (!strcmp(leaf, ".") || !strcmp(leaf, "..")) {
      continue;
    }
#endif
    size_t length = n + strlen(leaf) + 2;
    if (length > FILENAME_MAX) {
      continue;
    }
    char *path = malloc(length);
    if (!path) {
      ok = false;
      break;
    }
    memcpy(path, base, n);
    path[n] = '/';
    strcpy(path + n + 1, leaf);
    bool subdir = DirectoryExists(path);
    ok = zr_list_add(scan, path, subdir);
    if (ok && scan->recurse && subdir) {
      ok = zr_scan_directory(scan, path, &current);
    }
    free(path);
  }
#ifndef ZIRAN_STDIO_H
  closedir(dir);
#endif
  return ok;
}

static inline FilePathList LoadDirectoryFilesEx(const char *base, const char *filter,
                                                bool recurse) {
  zr_listing scan = {0};
  scan.filter = filter && *filter ? filter : NULL;
  scan.recurse = recurse;
  scan.collect = true;
  if (base && !zr_scan_directory(&scan, base, NULL)) {
    UnloadDirectoryFiles(scan.list);
    return (FilePathList){0};
  }
  return scan.list;
}

static inline FilePathList LoadDirectoryFiles(const char *path) {
  return LoadDirectoryFilesEx(path, "*.*", false);
}

static inline unsigned GetDirectoryFileCountEx(const char *base, const char *filter,
                                               bool recurse) {
  zr_listing scan = {0};
  scan.filter = filter;
  scan.recurse = recurse;
  return base && zr_scan_directory(&scan, base, NULL) ? scan.list.count : 0;
}

static inline unsigned GetDirectoryFileCount(const char *path) {
  return GetDirectoryFileCountEx(path, "*.*", false);
}

#endif
static inline bool zr_ensure_parent(const char *to) {
  if (!to || !*to) {
    return false;
  }
  bool ok = true;
#if defined(ZIRAN_STDIO_H) || !defined(_WIN32)
  const char *slash = zr_last_separator(to, "/\\");
  if (slash && slash != to) {
    char parent[FILENAME_MAX];
    size_t len = slash - to;
    if (len >= sizeof(parent)) {
      ok = false;
    } else {
      memcpy(parent, to, len);
      parent[len] = 0;
      ok = MakeDirectory(parent) == 0;
    }
  }
#endif
  return ok;
}

static inline int FileCopy(const char *from, const char *to) {
  int n;
  unsigned char *data = LoadFileData(from, &n);
  if (!data) {
    return -1;
  }
  bool ok = zr_ensure_parent(to) && SaveFileData(to, data, n);
  UnloadFileData(data);
  return ok ? 0 : -1;
}

static inline int FileMove(const char *from, const char *to) {
  if (!IsPathFile(from) || !zr_ensure_parent(to)) {
    return -1;
  }
  return rename(from, to);
}
