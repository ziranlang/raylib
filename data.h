/* Adapted from raylib 6.2 by Ramon Santamaria. Altered for header-only C99 and portable
 * ZX storage. See RAYLIB-LICENSE. */
static inline void *MemAlloc(unsigned int size);
static inline void *MemRealloc(void *ptr, unsigned int size);
static inline void MemFree(void *ptr);
static inline const char *zr_last_separator(const char *text, const char *charset);
static inline int GetFileLength(const char *fileName);
static inline bool IsFileExtension(const char *fileName, const char *ext);
static inline bool IsFileHidden(const char *filePath);
static inline bool IsFileNameValid(const char *fileName);
static inline const char *GetDirectoryPath(const char *filePath);
static inline const char *GetPrevDirectoryPath(const char *dirPath);
static inline char *EncodeDataBase64(const unsigned char *data, int dataSize,
                                     int *outputSize);
static inline unsigned char *DecodeDataBase64(const char *text, int *outputSize);
static inline unsigned int ComputeCRC32(const unsigned char *data, int dataSize);
static inline unsigned int *ComputeMD5(const unsigned char *data, int dataSize);
static inline unsigned int *ComputeSHA1(const unsigned char *data, int dataSize);
static inline unsigned int *ComputeSHA256(const unsigned char *data, int dataSize);

static inline void *MemAlloc(unsigned int size) {
  void *ptr = calloc(size, 1);
  return ptr;
}

static inline void *MemRealloc(void *ptr, unsigned int size) {
  void *ret = realloc(ptr, size);
  return ret;
}

static inline void MemFree(void *ptr) {
  free(ptr);
}

static inline const char *zr_last_separator(const char *text, const char *charset) {
  const char *latestMatch = NULL;
  for (; (text != NULL) && ((text = strpbrk(text, charset)) != NULL);
       latestMatch = text++) {
  }
  return latestMatch;
}

static inline int GetFileLength(const char *fileName) {
  int size = 0;
  FILE *file = fopen(fileName, "rb");
  if (file != NULL) {
    fseek(file, 0L, SEEK_END);
    long int fileSize = ftell(file);
    if (fileSize >= 0 && fileSize <= 2147483647) {
      size = (int)fileSize;
    }
    fclose(file);
  }
  return size;
}

static inline bool IsFileExtension(const char *fileName, const char *ext) {
  bool result = false;
  const char *fileExt = GetFileExtension(fileName);
  if (fileExt != NULL) {
    int fileExtLength = (int)strlen(fileExt);
    char fileExtLower[16] = {0};
    for (int i = 0; (i < fileExtLength) && (i < 15); i++) {
      if ((fileExt[i] >= 'A') && (fileExt[i] <= 'Z')) {
        fileExtLower[i] = fileExt[i] + 32;
      } else {
        fileExtLower[i] = fileExt[i];
      }
    }
    int extCount = 1;
    int extLength = (int)strlen(ext);
    char *extList = (char *)calloc(extLength + 1, 1);
    char *extListPtrs[32] = {0};
    memcpy(extList, ext, extLength);
    extListPtrs[0] = extList;
    for (int i = 0; i < extLength; i++) {
      if ((extList[i] >= 'A') && (extList[i] <= 'Z')) {
        extList[i] += 32;
      }
      if (extList[i] == ';') {
        extList[i] = '\0';
        if (extCount < 32) {
          extListPtrs[extCount] = extList + i + 1;
          extCount++;
        }
      }
    }
    for (int i = 0; i < extCount; i++) {
      char *fileExtLowerPtr = fileExtLower;
      if (extListPtrs[i][0] != '.') {
        fileExtLowerPtr++;
      }
      if (strcmp(fileExtLowerPtr, extListPtrs[i]) == 0) {
        result = true;
        break;
      }
    }
    free(extList);
  }
  return result;
}

static inline bool IsFileHidden(const char *filePath) {
  bool result = false;
  const char *basePath = strrchr(filePath, '/');
  basePath = ((basePath != NULL) ? basePath + 1 : filePath);
  if ((basePath[0] == '.') && (strcmp(basePath, ".") != 0) &&
      (strcmp(basePath, "..") != 0)) {
    result = true;
  }
  return result;
}

static inline bool IsFileNameValid(const char *fileName) {
  bool valid = true;
  if ((fileName != NULL) && (fileName[0] != '\0')) {
    int fileNameLength = (int)strlen(fileName);
    bool allPeriods = true;
    for (int i = 0; i < fileNameLength; i++) {
      if ((fileName[i] == '<') || (fileName[i] == '>') || (fileName[i] == ':') ||
          (fileName[i] == '\"') || (fileName[i] == '/') || (fileName[i] == '\\') ||
          (fileName[i] == '|') || (fileName[i] == '?') || (fileName[i] == '*')) {
        valid = false;
        break;
      }
      if ((unsigned char)fileName[i] < 32) {
        valid = false;
        break;
      }
      if (fileName[i] != '.') {
        allPeriods = false;
      }
    }
    if (allPeriods) {
      valid = false;
    }
  }
  return valid;
}

static inline const char *GetDirectoryPath(const char *filePath) {
  const char *lastSlash = NULL;
  static char dirPath[4096] = {0};
  memset(dirPath, 0, 4096);
  if ((filePath[1] != ':') && (filePath[0] != '\\') && (filePath[0] != '/')) {
    dirPath[0] = '.';
    dirPath[1] = '/';
  }
  lastSlash = zr_last_separator(filePath, "\\/");
  if (lastSlash != NULL) {
    if (lastSlash == filePath) {
      dirPath[0] = filePath[0];
      dirPath[1] = '\0';
    } else {
      char *dirPathPtr = dirPath;
      if ((filePath[1] != ':') && (filePath[0] != '\\') && (filePath[0] != '/')) {
        dirPathPtr += 2;
      }
      memcpy(dirPathPtr, filePath, strlen(filePath) - (strlen(lastSlash) - 1));
      dirPath[strlen(filePath) - strlen(lastSlash) +
              (((filePath[1] != ':') && (filePath[0] != '\\') && (filePath[0] != '/'))
                   ? 2
                   : 0)] = '\0';
    }
  }
  return dirPath;
}

static inline const char *GetPrevDirectoryPath(const char *dirPath) {
  static char prevDirPath[4096] = {0};
  memset(prevDirPath, 0, 4096);
  const int lastIndex = (int)strlen(dirPath) - 1;
  bool isFile = IsPathFile(dirPath);
  for (int i = lastIndex; i >= 0; i--) {
    if ((dirPath[i] == '\\') || (dirPath[i] == '/')) {
      if ((i == 0) || ((i == 2) && (dirPath[1] == ':'))) {
        i += 1;
      } else if (i == lastIndex) {
        continue;
      }
      if (!isFile) {
        memcpy(prevDirPath, dirPath, i);
        break;
      } else {
        isFile = false;
      }
    }
  }
  return prevDirPath;
}

static inline char *EncodeDataBase64(const unsigned char *data, int dataSize,
                                     int *outputSize) {
  static const char base64EncodeTable[] =
      "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
  int paddedSize = dataSize;
  while (paddedSize % 3 != 0) {
    paddedSize++;
  }
  int estimatedOutputSize = 4 * (paddedSize / 3);
  int padding = paddedSize - dataSize;
  estimatedOutputSize += 1;
  char *encodedData = (char *)calloc(estimatedOutputSize, 1);
  if (encodedData == NULL) {
    return NULL;
  }
  int outputCount = 0;
  for (int i = 0; i < dataSize;) {
    unsigned int octetA = 0;
    unsigned int octetB = 0;
    unsigned int octetC = 0;
    unsigned int octetPack = 0;
    octetA = data[i];
    octetB = ((i + 1) < dataSize) ? data[i + 1] : 0;
    octetC = ((i + 2) < dataSize) ? data[i + 2] : 0;
    octetPack = (octetA << 16) | (octetB << 8) | octetC;
    encodedData[outputCount + 0] =
        (unsigned char)(base64EncodeTable[(octetPack >> 18) & 0x3f]);
    encodedData[outputCount + 1] =
        (unsigned char)(base64EncodeTable[(octetPack >> 12) & 0x3f]);
    encodedData[outputCount + 2] =
        (unsigned char)(base64EncodeTable[(octetPack >> 6) & 0x3f]);
    encodedData[outputCount + 3] = (unsigned char)(base64EncodeTable[octetPack & 0x3f]);
    outputCount += 4;
    i += 3;
  }
  for (int p = 0; p < padding; p++) {
    encodedData[outputCount - p - 1] = '=';
  }
  encodedData[outputCount] = '\0';
  outputCount++;
  if (outputCount != estimatedOutputSize) {
    free(encodedData);
    return NULL;
  }
  *outputSize = estimatedOutputSize;
  return encodedData;
}

static inline unsigned char *DecodeDataBase64(const char *text, int *outputSize) {
  static const unsigned char base64DecodeTable[256] = {
      ['A'] = 0,  ['B'] = 1,  ['C'] = 2,  ['D'] = 3,  ['E'] = 4,  ['F'] = 5,
      ['G'] = 6,  ['H'] = 7,  ['I'] = 8,  ['J'] = 9,  ['K'] = 10, ['L'] = 11,
      ['M'] = 12, ['N'] = 13, ['O'] = 14, ['P'] = 15, ['Q'] = 16, ['R'] = 17,
      ['S'] = 18, ['T'] = 19, ['U'] = 20, ['V'] = 21, ['W'] = 22, ['X'] = 23,
      ['Y'] = 24, ['Z'] = 25, ['a'] = 26, ['b'] = 27, ['c'] = 28, ['d'] = 29,
      ['e'] = 30, ['f'] = 31, ['g'] = 32, ['h'] = 33, ['i'] = 34, ['j'] = 35,
      ['k'] = 36, ['l'] = 37, ['m'] = 38, ['n'] = 39, ['o'] = 40, ['p'] = 41,
      ['q'] = 42, ['r'] = 43, ['s'] = 44, ['t'] = 45, ['u'] = 46, ['v'] = 47,
      ['w'] = 48, ['x'] = 49, ['y'] = 50, ['z'] = 51, ['0'] = 52, ['1'] = 53,
      ['2'] = 54, ['3'] = 55, ['4'] = 56, ['5'] = 57, ['6'] = 58, ['7'] = 59,
      ['8'] = 60, ['9'] = 61, ['+'] = 62, ['/'] = 63};
  *outputSize = 0;
  if (text == NULL) {
    return NULL;
  }
  int dataSize = (int)strlen(text);
  int ending = dataSize - 1;
  int padding = 0;
  while (ending >= 0 && text[ending] == '=') {
    padding++;
    ending--;
  }
  int estimatedOutputSize = 3 * (dataSize / 4) - padding;
  int maxOutputSize = 3 * (dataSize / 4);
  unsigned char *decodedData = (unsigned char *)calloc(maxOutputSize, 1);
  if (decodedData == NULL) {
    return NULL;
  }
  int outputCount = 0;
  for (int i = 0; i < dataSize;) {
    if ((i + 2) >= dataSize) {
      break;
    }
    unsigned int sixtetA = base64DecodeTable[(unsigned char)text[i]];
    unsigned int sixtetB = base64DecodeTable[(unsigned char)text[i + 1]];
    unsigned int sixtetC = (((i + 2) < dataSize) && (unsigned char)text[i + 2] != '=')
                               ? base64DecodeTable[(unsigned char)text[i + 2]]
                               : 0;
    unsigned int sixtetD = (((i + 3) < dataSize) && (unsigned char)text[i + 3] != '=')
                               ? base64DecodeTable[(unsigned char)text[i + 3]]
                               : 0;
    unsigned int octetPack =
        (sixtetA << 18) | (sixtetB << 12) | (sixtetC << 6) | sixtetD;
    if ((outputCount + 3) > maxOutputSize) {
      break;
    }
    decodedData[outputCount + 0] = (octetPack >> 16) & 0xff;
    decodedData[outputCount + 1] = (octetPack >> 8) & 0xff;
    decodedData[outputCount + 2] = octetPack & 0xff;
    outputCount += 3;
    i += 4;
  }
  if (padding > 2 || estimatedOutputSize != (outputCount - padding)) {
    free(decodedData);
    return NULL;
  }
  *outputSize = estimatedOutputSize;
  return decodedData;
}

static inline unsigned int ComputeCRC32(const unsigned char *data, int dataSize) {
  static unsigned int crcTable[256] = {
      0x00000000, 0x77073096, 0xee0e612c, 0x990951ba, 0x076dc419, 0x706af48f,
      0xe963a535, 0x9e6495a3, 0x0edb8832, 0x79dcb8a4, 0xe0d5e91e, 0x97d2d988,
      0x09b64c2b, 0x7eb17cbd, 0xe7b82d07, 0x90bf1d91, 0x1db71064, 0x6ab020f2,
      0xf3b97148, 0x84be41de, 0x1adad47d, 0x6ddde4eb, 0xf4d4b551, 0x83d385c7,
      0x136c9856, 0x646ba8c0, 0xfd62f97a, 0x8a65c9ec, 0x14015c4f, 0x63066cd9,
      0xfa0f3d63, 0x8d080df5, 0x3b6e20c8, 0x4c69105e, 0xd56041e4, 0xa2677172,
      0x3c03e4d1, 0x4b04d447, 0xd20d85fd, 0xa50ab56b, 0x35b5a8fa, 0x42b2986c,
      0xdbbbc9d6, 0xacbcf940, 0x32d86ce3, 0x45df5c75, 0xdcd60dcf, 0xabd13d59,
      0x26d930ac, 0x51de003a, 0xc8d75180, 0xbfd06116, 0x21b4f4b5, 0x56b3c423,
      0xcfba9599, 0xb8bda50f, 0x2802b89e, 0x5f058808, 0xc60cd9b2, 0xb10be924,
      0x2f6f7c87, 0x58684c11, 0xc1611dab, 0xb6662d3d, 0x76dc4190, 0x01db7106,
      0x98d220bc, 0xefd5102a, 0x71b18589, 0x06b6b51f, 0x9fbfe4a5, 0xe8b8d433,
      0x7807c9a2, 0x0f00f934, 0x9609a88e, 0xe10e9818, 0x7f6a0dbb, 0x086d3d2d,
      0x91646c97, 0xe6635c01, 0x6b6b51f4, 0x1c6c6162, 0x856530d8, 0xf262004e,
      0x6c0695ed, 0x1b01a57b, 0x8208f4c1, 0xf50fc457, 0x65b0d9c6, 0x12b7e950,
      0x8bbeb8ea, 0xfcb9887c, 0x62dd1ddf, 0x15da2d49, 0x8cd37cf3, 0xfbd44c65,
      0x4db26158, 0x3ab551ce, 0xa3bc0074, 0xd4bb30e2, 0x4adfa541, 0x3dd895d7,
      0xa4d1c46d, 0xd3d6f4fb, 0x4369e96a, 0x346ed9fc, 0xad678846, 0xda60b8d0,
      0x44042d73, 0x33031de5, 0xaa0a4c5f, 0xdd0d7cc9, 0x5005713c, 0x270241aa,
      0xbe0b1010, 0xc90c2086, 0x5768b525, 0x206f85b3, 0xb966d409, 0xce61e49f,
      0x5edef90e, 0x29d9c998, 0xb0d09822, 0xc7d7a8b4, 0x59b33d17, 0x2eb40d81,
      0xb7bd5c3b, 0xc0ba6cad, 0xedb88320, 0x9abfb3b6, 0x03b6e20c, 0x74b1d29a,
      0xead54739, 0x9dd277af, 0x04db2615, 0x73dc1683, 0xe3630b12, 0x94643b84,
      0x0d6d6a3e, 0x7a6a5aa8, 0xe40ecf0b, 0x9309ff9d, 0x0a00ae27, 0x7d079eb1,
      0xf00f9344, 0x8708a3d2, 0x1e01f268, 0x6906c2fe, 0xf762575d, 0x806567cb,
      0x196c3671, 0x6e6b06e7, 0xfed41b76, 0x89d32be0, 0x10da7a5a, 0x67dd4acc,
      0xf9b9df6f, 0x8ebeeff9, 0x17b7be43, 0x60b08ed5, 0xd6d6a3e8, 0xa1d1937e,
      0x38d8c2c4, 0x4fdff252, 0xd1bb67f1, 0xa6bc5767, 0x3fb506dd, 0x48b2364b,
      0xd80d2bda, 0xaf0a1b4c, 0x36034af6, 0x41047a60, 0xdf60efc3, 0xa867df55,
      0x316e8eef, 0x4669be79, 0xcb61b38c, 0xbc66831a, 0x256fd2a0, 0x5268e236,
      0xcc0c7795, 0xbb0b4703, 0x220216b9, 0x5505262f, 0xc5ba3bbe, 0xb2bd0b28,
      0x2bb45a92, 0x5cb36a04, 0xc2d7ffa7, 0xb5d0cf31, 0x2cd99e8b, 0x5bdeae1d,
      0x9b64c2b0, 0xec63f226, 0x756aa39c, 0x026d930a, 0x9c0906a9, 0xeb0e363f,
      0x72076785, 0x05005713, 0x95bf4a82, 0xe2b87a14, 0x7bb12bae, 0x0cb61b38,
      0x92d28e9b, 0xe5d5be0d, 0x7cdcefb7, 0x0bdbdf21, 0x86d3d2d4, 0xf1d4e242,
      0x68ddb3f8, 0x1fda836e, 0x81be16cd, 0xf6b9265b, 0x6fb077e1, 0x18b74777,
      0x88085ae6, 0xff0f6a70, 0x66063bca, 0x11010b5c, 0x8f659eff, 0xf862ae69,
      0x616bffd3, 0x166ccf45, 0xa00ae278, 0xd70dd2ee, 0x4e048354, 0x3903b3c2,
      0xa7672661, 0xd06016f7, 0x4969474d, 0x3e6e77db, 0xaed16a4a, 0xd9d65adc,
      0x40df0b66, 0x37d83bf0, 0xa9bcae53, 0xdebb9ec5, 0x47b2cf7f, 0x30b5ffe9,
      0xbdbdf21c, 0xcabac28a, 0x53b39330, 0x24b4a3a6, 0xbad03605, 0xcdd70693,
      0x54de5729, 0x23d967bf, 0xb3667a2e, 0xc4614ab8, 0x5d681b02, 0x2a6f2b94,
      0xb40bbe37, 0xc30c8ea1, 0x5a05df1b, 0x2d02ef8d};
  unsigned int crc = ~0u;
  for (int i = 0; i < dataSize; i++) {
    crc = (crc >> 8) ^ crcTable[data[i] ^ (crc & 0xff)];
  }
  return ~crc;
}

static inline unsigned int *ComputeMD5(const unsigned char *data, int dataSize) {
  static unsigned int hash[4] = {0};
  unsigned int r[] = {7, 12, 17, 22, 7, 12, 17, 22, 7, 12, 17, 22, 7, 12, 17, 22,
                      5, 9,  14, 20, 5, 9,  14, 20, 5, 9,  14, 20, 5, 9,  14, 20,
                      4, 11, 16, 23, 4, 11, 16, 23, 4, 11, 16, 23, 4, 11, 16, 23,
                      6, 10, 15, 21, 6, 10, 15, 21, 6, 10, 15, 21, 6, 10, 15, 21};
  unsigned int k[] = {
      0xd76aa478, 0xe8c7b756, 0x242070db, 0xc1bdceee, 0xf57c0faf, 0x4787c62a,
      0xa8304613, 0xfd469501, 0x698098d8, 0x8b44f7af, 0xffff5bb1, 0x895cd7be,
      0x6b901122, 0xfd987193, 0xa679438e, 0x49b40821, 0xf61e2562, 0xc040b340,
      0x265e5a51, 0xe9b6c7aa, 0xd62f105d, 0x02441453, 0xd8a1e681, 0xe7d3fbc8,
      0x21e1cde6, 0xc33707d6, 0xf4d50d87, 0x455a14ed, 0xa9e3e905, 0xfcefa3f8,
      0x676f02d9, 0x8d2a4c8a, 0xfffa3942, 0x8771f681, 0x6d9d6122, 0xfde5380c,
      0xa4beea44, 0x4bdecfa9, 0xf6bb4b60, 0xbebfbc70, 0x289b7ec6, 0xeaa127fa,
      0xd4ef3085, 0x04881d05, 0xd9d4d039, 0xe6db99e5, 0x1fa27cf8, 0xc4ac5665,
      0xf4292244, 0x432aff97, 0xab9423a7, 0xfc93a039, 0x655b59c3, 0x8f0ccc92,
      0xffeff47d, 0x85845dd1, 0x6fa87e4f, 0xfe2ce6e0, 0xa3014314, 0x4e0811a1,
      0xf7537e82, 0xbd3af235, 0x2ad7d2bb, 0xeb86d391};
  hash[0] = 0x67452301;
  hash[1] = 0xefcdab89;
  hash[2] = 0x98badcfe;
  hash[3] = 0x10325476;
  int newDataSize = ((((dataSize + 8) / 64) + 1) * 64) - 8;
  unsigned char *msg = (unsigned char *)calloc(newDataSize + 64, 1);
  memcpy(msg, data, dataSize);
  msg[dataSize] = 128;
  unsigned int bitsLen = 8 * dataSize;
  memcpy(msg + newDataSize, &bitsLen, 4);
  for (int offset = 0; offset < newDataSize; offset += 64) {
    unsigned int *w = (unsigned int *)(msg + offset);
    unsigned int a = hash[0];
    unsigned int b = hash[1];
    unsigned int c = hash[2];
    unsigned int d = hash[3];
    for (int i = 0; i < 64; i++) {
      unsigned int f = 0;
      unsigned int g = 0;
      if (i < 16) {
        f = (b & c) | ((~b) & d);
        g = i;
      } else if (i < 32) {
        f = (d & b) | ((~d) & c);
        g = (5 * i + 1) % 16;
      } else if (i < 48) {
        f = b ^ c ^ d;
        g = (3 * i + 5) % 16;
      } else {
        f = c ^ (b | (~d));
        g = (7 * i) % 16;
      }
      unsigned int temp = d;
      d = c;
      c = b;
      b = b + ((((a + f + k[i] + w[g])) << (r[i])) |
               (((a + f + k[i] + w[g])) >> (32 - (r[i]))));
      a = temp;
    }
    hash[0] += a;
    hash[1] += b;
    hash[2] += c;
    hash[3] += d;
  }
  free(msg);
  return hash;
}

static inline unsigned int *ComputeSHA1(const unsigned char *data, int dataSize) {
  static unsigned int hash[5] = {0};
  hash[0] = 0x67452301;
  hash[1] = 0xEFCDAB89;
  hash[2] = 0x98BADCFE;
  hash[3] = 0x10325476;
  hash[4] = 0xC3D2E1F0;
  int newDataSize = ((((dataSize + 8) / 64) + 1) * 64);
  unsigned char *msg = (unsigned char *)calloc(newDataSize, 1);
  memcpy(msg, data, dataSize);
  msg[dataSize] = 128;
  unsigned long long bitsLen = 8ULL * dataSize;
  msg[newDataSize - 1] = (unsigned char)(bitsLen);
  msg[newDataSize - 2] = (unsigned char)(bitsLen >> 8);
  msg[newDataSize - 3] = (unsigned char)(bitsLen >> 16);
  msg[newDataSize - 4] = (unsigned char)(bitsLen >> 24);
  msg[newDataSize - 5] = (unsigned char)(bitsLen >> 32);
  msg[newDataSize - 6] = (unsigned char)(bitsLen >> 40);
  msg[newDataSize - 7] = (unsigned char)(bitsLen >> 48);
  msg[newDataSize - 8] = (unsigned char)(bitsLen >> 56);
  for (int offset = 0; offset < newDataSize; offset += 64) {
    unsigned int w[80] = {0};
    for (int i = 0; i < 16; i++) {
      w[i] = ((unsigned int)msg[offset + (i * 4) + 0] << 24) |
             ((unsigned int)msg[offset + (i * 4) + 1] << 16) |
             ((unsigned int)msg[offset + (i * 4) + 2] << 8) |
             ((unsigned int)msg[offset + (i * 4) + 3]);
    }
    for (int i = 16; i < 80; i++) {
      w[i] = (((w[i - 3] ^ w[i - 8] ^ w[i - 14] ^ w[i - 16]) << (1)) |
              ((w[i - 3] ^ w[i - 8] ^ w[i - 14] ^ w[i - 16]) >> (32 - (1))));
    }
    unsigned int a = hash[0];
    unsigned int b = hash[1];
    unsigned int c = hash[2];
    unsigned int d = hash[3];
    unsigned int e = hash[4];
    for (int i = 0; i < 80; i++) {
      unsigned int f = 0;
      unsigned int k = 0;
      if (i < 20) {
        f = (b & c) | ((~b) & d);
        k = 0x5A827999;
      } else if (i < 40) {
        f = b ^ c ^ d;
        k = 0x6ED9EBA1;
      } else if (i < 60) {
        f = (b & c) | (b & d) | (c & d);
        k = 0x8F1BBCDC;
      } else {
        f = b ^ c ^ d;
        k = 0xCA62C1D6;
      }
      unsigned int temp = (((a) << (5)) | ((a) >> (32 - (5)))) + f + e + k + w[i];
      e = d;
      d = c;
      c = (((b) << (30)) | ((b) >> (32 - (30))));
      b = a;
      a = temp;
    }
    hash[0] += a;
    hash[1] += b;
    hash[2] += c;
    hash[3] += d;
    hash[4] += e;
  }
  free(msg);
  return hash;
}

static inline unsigned int *ComputeSHA256(const unsigned char *data, int dataSize) {
  static const unsigned int k[64] = {
      0x428a2f98, 0x71374491, 0xb5c0fbcf, 0xe9b5dba5, 0x3956c25b, 0x59f111f1,
      0x923f82a4, 0xab1c5ed5, 0xd807aa98, 0x12835b01, 0x243185be, 0x550c7dc3,
      0x72be5d74, 0x80deb1fe, 0x9bdc06a7, 0xc19bf174, 0xe49b69c1, 0xefbe4786,
      0x0fc19dc6, 0x240ca1cc, 0x2de92c6f, 0x4a7484aa, 0x5cb0a9dc, 0x76f988da,
      0x983e5152, 0xa831c66d, 0xb00327c8, 0xbf597fc7, 0xc6e00bf3, 0xd5a79147,
      0x06ca6351, 0x14292967, 0x27b70a85, 0x2e1b2138, 0x4d2c6dfc, 0x53380d13,
      0x650a7354, 0x766a0abb, 0x81c2c92e, 0x92722c85, 0xa2bfe8a1, 0xa81a664b,
      0xc24b8b70, 0xc76c51a3, 0xd192e819, 0xd6990624, 0xf40e3585, 0x106aa070,
      0x19a4c116, 0x1e376c08, 0x2748774c, 0x34b0bcb5, 0x391c0cb3, 0x4ed8aa4a,
      0x5b9cca4f, 0x682e6ff3, 0x748f82ee, 0x78a5636f, 0x84c87814, 0x8cc70208,
      0x90befffa, 0xa4506ceb, 0xbef9a3f7, 0xc67178f2};
  static unsigned int hash[8] = {0};
  hash[0] = 0x6A09e667;
  hash[1] = 0xbb67ae85;
  hash[2] = 0x3c6ef372;
  hash[3] = 0xa54ff53a;
  hash[4] = 0x510e527f;
  hash[5] = 0x9b05688c;
  hash[6] = 0x1f83d9ab;
  hash[7] = 0x5be0cd19;
  const unsigned long long bitLen = 8ULL * dataSize;
  unsigned long long paddedSize = dataSize + sizeof(bitLen);
  paddedSize += (64 - (paddedSize % 64));
  unsigned char *buffer = (unsigned char *)calloc(paddedSize, sizeof(unsigned char));
  memcpy(buffer, data, dataSize);
  buffer[dataSize] = 0x80;
  for (int i = 1; i <= sizeof(bitLen); i++) {
    buffer[(paddedSize - sizeof(bitLen)) + (i - 1)] =
        (bitLen >> (8 * (sizeof(bitLen) - i))) & 0xFF;
  }
  for (unsigned long long blockN = 0; blockN < paddedSize / 64; blockN++) {
    unsigned int a = hash[0];
    unsigned int b = hash[1];
    unsigned int c = hash[2];
    unsigned int d = hash[3];
    unsigned int e = hash[4];
    unsigned int f = hash[5];
    unsigned int g = hash[6];
    unsigned int h = hash[7];
    unsigned char *block = buffer + (blockN * 64);
    unsigned int w[64] = {0};
    for (int i = 0; i < 16; i++) {
      w[i] = ((unsigned int)block[i * 4 + 0] << 24) |
             ((unsigned int)block[i * 4 + 1] << 16) |
             ((unsigned int)block[i * 4 + 2] << 8) | ((unsigned int)block[i * 4 + 3]);
    }
    for (int t = 16; t < 64; t++) {
      w[t] = (((w[t - 2] >> 17) | (w[t - 2] << ((sizeof(unsigned int) * 8) - 17))) ^
              ((w[t - 2] >> 19) | (w[t - 2] << ((sizeof(unsigned int) * 8) - 19))) ^
              (w[t - 2] >> 10)) +
             w[t - 7] +
             (((w[t - 15] >> 7) | (w[t - 15] << ((sizeof(unsigned int) * 8) - 7))) ^
              ((w[t - 15] >> 18) | (w[t - 15] << ((sizeof(unsigned int) * 8) - 18))) ^
              (w[t - 15] >> 3)) +
             w[t - 16];
    }
    for (int t = 0; t < 64; t++) {
      unsigned int e1 = (((e >> 6) | (e << ((sizeof(unsigned int) * 8) - 6))) ^
                         ((e >> 11) | (e << ((sizeof(unsigned int) * 8) - 11))) ^
                         ((e >> 25) | (e << ((sizeof(unsigned int) * 8) - 25))));
      unsigned int ch = ((e & f) ^ (~e & g));
      unsigned int t1 = (h + e1 + ch + k[t] + w[t]);
      unsigned int e0 = (((a >> 2) | (a << ((sizeof(unsigned int) * 8) - 2))) ^
                         ((a >> 13) | (a << ((sizeof(unsigned int) * 8) - 13))) ^
                         ((a >> 22) | (a << ((sizeof(unsigned int) * 8) - 22))));
      unsigned int maj = ((a & b) ^ (a & c) ^ (b & c));
      unsigned int t2 = e0 + maj;
      h = g;
      g = f;
      f = e;
      e = d + t1;
      d = c;
      c = b;
      b = a;
      a = t1 + t2;
    }
    hash[0] += a;
    hash[1] += b;
    hash[2] += c;
    hash[3] += d;
    hash[4] += e;
    hash[5] += f;
    hash[6] += g;
    hash[7] += h;
  }
  free(buffer);
  return hash;
}

static inline bool IsWaveValid(Wave wave);
static inline void UnloadWave(Wave wave);
static inline Wave WaveCopy(Wave wave);
static inline void WaveCrop(Wave *wave, int initFrame, int finalFrame);
static inline float *LoadWaveSamples(Wave wave);
static inline void UnloadWaveSamples(float *samples);

static inline bool IsWaveValid(Wave wave) {
  bool result = false;
  if ((wave.data != NULL) && (wave.frameCount > 0) && (wave.sampleRate > 0) &&
      (wave.sampleSize > 0) && (wave.channels > 0)) {
    result = true;
  }
  return result;
}

static inline void UnloadWave(Wave wave) {
  free(wave.data);
}

static inline Wave WaveCopy(Wave wave) {
  Wave newWave = {0};
  if (!IsWaveValid(wave) || wave.sampleSize % 8 ||
      wave.frameCount > 2147483647u / (wave.sampleSize / 8) / wave.channels) {
    return newWave;
  }
  unsigned int bytes = wave.frameCount * wave.channels * (wave.sampleSize / 8);
  newWave.data = malloc(bytes);
  if (newWave.data != NULL) {
    memcpy(newWave.data, wave.data, bytes);
    newWave.frameCount = wave.frameCount;
    newWave.sampleRate = wave.sampleRate;
    newWave.sampleSize = wave.sampleSize;
    newWave.channels = wave.channels;
  }
  return newWave;
}

static inline void WaveCrop(Wave *wave, int initFrame, int finalFrame) {
  if (wave && wave->data && (initFrame >= 0) && (initFrame < finalFrame) &&
      ((unsigned int)finalFrame <= wave->frameCount)) {
    int frameCount = finalFrame - initFrame;
    void *data = malloc(frameCount * wave->channels * wave->sampleSize / 8);
    if (!data) {
      return;
    }
    memcpy(data,
           (unsigned char *)wave->data +
               (initFrame * wave->channels * wave->sampleSize / 8),
           frameCount * wave->channels * wave->sampleSize / 8);
    free(wave->data);
    wave->data = data;
    wave->frameCount = (unsigned int)frameCount;
  }
}

static inline float *LoadWaveSamples(Wave wave) {
  if (!IsWaveValid(wave)) {
    return NULL;
  }
  float *samples = (float *)malloc(wave.frameCount * wave.channels * sizeof(float));
  if (!samples) {
    return NULL;
  }
  for (unsigned int i = 0; i < wave.frameCount * wave.channels; i++) {
    if (wave.sampleSize == 8) {
      samples[i] = (float)(((unsigned char *)wave.data)[i] - 128) / 128.0f;
    } else if (wave.sampleSize == 16) {
      samples[i] = (float)(((short *)wave.data)[i]) / 32768.0f;
    } else if (wave.sampleSize == 32) {
      samples[i] = ((float *)wave.data)[i];
    }
  }
  return samples;
}

static inline void UnloadWaveSamples(float *samples) {
  free(samples);
}
