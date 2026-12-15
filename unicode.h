/* Adapted from raylib 6.2 by Ramon Santamaria. Altered for header-only C99 and portable
 * ZX storage. See RAYLIB-LICENSE. */
static int textLineSpacing = 2;
static inline bool IsFontValid(Font font);
static inline void SetTextLineSpacing(int spacing);
static inline int GetGlyphIndex(Font font, int codepoint);
static inline GlyphInfo GetGlyphInfo(Font font, int codepoint);
static inline Rectangle GetGlyphAtlasRec(Font font, int codepoint);
static inline Vector2 MeasureTextEx(Font font, const char *text, float fontSize,
                                    float spacing);
static inline Vector2 MeasureTextCodepoints(Font font, const int *codepoints,
                                            int length, float fontSize, float spacing);
static inline char **LoadTextLines(const char *text, int *count);
static inline void UnloadTextLines(char **lines, int lineCount);
static inline const char *TextFormat(const char *text, ...);
static inline const char *TextRemoveSpaces(const char *text);
static inline char *GetTextBetween(const char *text, const char *begin,
                                   const char *end);
static inline char *TextReplace(const char *text, const char *search,
                                const char *replacement);
static inline char *TextReplaceAlloc(const char *text, const char *search,
                                     const char *replacement);
static inline char *TextReplaceBetween(const char *text, const char *begin,
                                       const char *end, const char *replacement);
static inline char *TextReplaceBetweenAlloc(const char *text, const char *begin,
                                            const char *end, const char *replacement);
static inline char *TextInsert(const char *text, const char *insert, int position);
static inline char *TextInsertAlloc(const char *text, const char *insert, int position);
static inline char *TextJoin(char **textList, int count, const char *delimiter);
static inline char **TextSplit(const char *text, char delimiter, int *count);
static inline char *TextToPascal(const char *text);
static inline char *TextToSnake(const char *text);
static inline char *TextToCamel(const char *text);
static inline char *LoadUTF8(const int *codepoints, int length);
static inline void UnloadUTF8(char *text);
static inline int *LoadCodepoints(const char *text, int *count);
static inline void UnloadCodepoints(int *codepoints);
static inline int GetCodepointCount(const char *text);
static inline const char *CodepointToUTF8(int codepoint, int *utf8Size);
static inline int GetCodepoint(const char *text, int *codepointSize);
static inline int GetCodepointNext(const char *text, int *codepointSize);
static inline int GetCodepointPrevious(const char *text, int *codepointSize);

static inline bool IsFontValid(Font font) {
  return ((font.baseSize > 0) && (font.glyphCount > 0) && (font.recs != NULL) &&
          (font.glyphs != NULL));
}

static inline void SetTextLineSpacing(int spacing) {
  textLineSpacing = spacing;
}

static inline int GetGlyphIndex(Font font, int codepoint) {
  int index = 0;
  if (!IsFontValid(font)) {
    return index;
  }
  int fallbackIndex = 0;
  for (int i = 0; i < font.glyphCount; i++) {
    if (font.glyphs[i].value == 63) {
      fallbackIndex = i;
    }
    if (font.glyphs[i].value == codepoint) {
      index = i;
      break;
    }
  }
  if ((index == 0) && (font.glyphs[0].value != codepoint)) {
    index = fallbackIndex;
  }
  return index;
}

static inline GlyphInfo GetGlyphInfo(Font font, int codepoint) {
  GlyphInfo info = {0};
  info = font.glyphs[GetGlyphIndex(font, codepoint)];
  return info;
}

static inline Rectangle GetGlyphAtlasRec(Font font, int codepoint) {
  Rectangle rec = {0};
  rec = font.recs[GetGlyphIndex(font, codepoint)];
  return rec;
}

static inline Vector2 MeasureTextEx(Font font, const char *text, float fontSize,
                                    float spacing) {
  Vector2 textSize = {0};
  if ((font.texture.id == 0) || (text == NULL) || (text[0] == '\0')) {
    return textSize;
  }
  int size = TextLength(text);
  int tempByteCounter = 0;
  int byteCounter = 0;
  float textWidth = 0.0f;
  float tempTextWidth = 0.0f;
  float textHeight = fontSize;
  float scaleFactor = fontSize / (float)font.baseSize;
  int letter = 0;
  int index = 0;
  for (int i = 0; i < size;) {
    byteCounter++;
    int codepointByteCount = 0;
    letter = GetCodepointNext(&text[i], &codepointByteCount);
    index = GetGlyphIndex(font, letter);
    i += codepointByteCount;
    if (letter != '\n') {
      if (font.glyphs[index].advanceX > 0) {
        textWidth += font.glyphs[index].advanceX;
      } else {
        textWidth += (font.recs[index].width + font.glyphs[index].offsetX);
      }
    } else {
      if (tempTextWidth < textWidth) {
        tempTextWidth = textWidth;
      }
      byteCounter = 0;
      textWidth = 0;
      textHeight += (fontSize + textLineSpacing);
    }
    if (tempByteCounter < byteCounter) {
      tempByteCounter = byteCounter;
    }
  }
  if (tempTextWidth < textWidth) {
    tempTextWidth = textWidth;
  }
  textSize.x = tempTextWidth * scaleFactor + (float)((tempByteCounter - 1) * spacing);
  textSize.y = textHeight;
  return textSize;
}

static inline Vector2 MeasureTextCodepoints(Font font, const int *codepoints,
                                            int length, float fontSize, float spacing) {
  Vector2 textSize = {0};
  if ((font.texture.id == 0) || (codepoints == NULL) || (length == 0)) {
    return textSize;
  }
  float textWidth = 0.0f;
  float tempTextWidth = 0.0f;
  int tempGlyphCounter = 0;
  int glyphCounter = 0;
  float textHeight = fontSize;
  float scaleFactor = fontSize / (float)font.baseSize;
  int letter = 0;
  int index = 0;
  for (int i = 0; i < length; i++) {
    letter = codepoints[i];
    index = GetGlyphIndex(font, letter);
    if (letter != '\n') {
      glyphCounter++;
      if (font.glyphs[index].advanceX > 0) {
        textWidth += font.glyphs[index].advanceX;
      } else {
        textWidth += (font.recs[index].width + font.glyphs[index].offsetX);
      }
    } else {
      if (tempTextWidth < textWidth) {
        tempTextWidth = textWidth;
      }
      textWidth = 0;
      glyphCounter = 0;
      textHeight += (fontSize + textLineSpacing);
    }
    if (tempGlyphCounter < glyphCounter) {
      tempGlyphCounter = glyphCounter;
    }
  }
  if (tempTextWidth < textWidth) {
    tempTextWidth = textWidth;
  }
  textSize.x = tempTextWidth * scaleFactor + (float)((tempGlyphCounter - 1) * spacing);
  textSize.y = textHeight;
  return textSize;
}

static inline char **LoadTextLines(const char *text, int *count) {
  char **lines = NULL;
  int lineCount = 0;
  if (text != NULL) {
    int textLength = TextLength(text);
    lineCount = 1;
    for (int i = 0; i < textLength; i++) {
      if (text[i] == '\n') {
        lineCount++;
      }
    }
    lines = (char **)calloc(lineCount, sizeof(char *));
    for (int i = 0, l = 0, lineLen = 0; i <= textLength; i++) {
      if ((text[i] == '\n') || (text[i] == '\0')) {
        lines[l] = (char *)calloc(lineLen + 1, 1);
        memcpy(lines[l], &text[i - lineLen], lineLen);
        lineLen = 0;
        l++;
      } else {
        lineLen++;
      }
    }
  }
  *count = lineCount;
  return lines;
}

static inline void UnloadTextLines(char **lines, int lineCount) {
  for (int i = 0; i < lineCount; i++) {
    free(lines[i]);
  }
  free(lines);
}

static inline const char *TextFormat(const char *text, ...) {
  static char buffers[4][1024] = {0};
  static int index = 0;
  char *currentBuffer = buffers[index];
  memset(currentBuffer, 0, 1024);
  if (text != NULL) {
    va_list args;
    va_start(args, text);
    int requiredByteCount = vsnprintf(currentBuffer, 1024, text, args);
    va_end(args);
    if (requiredByteCount >= 1024) {
      char *truncBuffer = buffers[index] + 1024 - 4;
      snprintf(truncBuffer, 4, "...");
    }
    index += 1;
    if (index >= 4) {
      index = 0;
    }
  }
  return currentBuffer;
}

static inline const char *TextRemoveSpaces(const char *text) {
  static char buffer[1024] = {0};
  memset(buffer, 0, 1024);
  if (text != NULL) {
    for (int i = 0, j = 0; (i < 1024 - 1) && (text[i] != '\0'); i++) {
      if (text[i] != ' ') {
        buffer[j] = text[i];
        j++;
      }
    }
  }
  return buffer;
}

static inline char *GetTextBetween(const char *text, const char *begin,
                                   const char *end) {
  static char buffer[1024] = {0};
  memset(buffer, 0, 1024);
  int beginIndex = TextFindIndex(text, begin);
  if (beginIndex > -1) {
    int beginLen = TextLength(begin);
    int endIndex = TextFindIndex(text + beginIndex + beginLen, end);
    if (endIndex > -1) {
      endIndex += (beginIndex + beginLen);
      int len = (endIndex - beginIndex - beginLen);
      if (len < (1024 - 1)) {
        memcpy(buffer, text + beginIndex + beginLen, len);
      } else {
        snprintf(buffer, 1024, "%s", text + beginIndex + beginLen);
      }
    }
  }
  return buffer;
}

static inline char *TextReplace(const char *text, const char *search,
                                const char *replacement) {
  static char buffer[1024] = {0};
  memset(buffer, 0, 1024);
  if ((text != NULL) && (search != NULL) && (search[0] != '\0')) {
    if (replacement == NULL) {
      replacement = "";
    }
    char *insertPoint = NULL;
    char *tempPtr = NULL;
    int textLen = 0;
    int searchLen = 0;
    int replaceLen = 0;
    int lastReplacePos = 0;
    int count = 0;
    textLen = TextLength(text);
    searchLen = TextLength(search);
    replaceLen = TextLength(replacement);
    insertPoint = (char *)text;
    for (count = 0; (tempPtr = strstr(insertPoint, search)); count++) {
      insertPoint = tempPtr + searchLen;
    }
    if ((textLen + count * (replaceLen - searchLen)) < (1024 - 1)) {
      tempPtr = buffer;
      while (count > 0) {
        insertPoint = strstr(text, search);
        lastReplacePos = (int)(insertPoint - text);
        memcpy(tempPtr, text, lastReplacePos);
        tempPtr += lastReplacePos;
        if (replaceLen > 0) {
          memcpy(tempPtr, replacement, replaceLen);
          tempPtr += replaceLen;
        }
        text += (lastReplacePos + searchLen);
        count--;
      }
      memcpy(tempPtr, text, TextLength(text));
    }
  }
  return buffer;
}

static inline char *TextReplaceAlloc(const char *text, const char *search,
                                     const char *replacement) {
  char *result = NULL;
  if ((text != NULL) && (search != NULL) && (search[0] != '\0')) {
    if (replacement == NULL) {
      replacement = "";
    }
    char *insertPoint = NULL;
    char *temp = NULL;
    int textLen = 0;
    int searchLen = 0;
    int replaceLen = 0;
    int lastReplacePos = 0;
    int count = 0;
    textLen = TextLength(text);
    searchLen = TextLength(search);
    replaceLen = TextLength(replacement);
    insertPoint = (char *)text;
    for (count = 0; (temp = strstr(insertPoint, search)); count++) {
      insertPoint = temp + searchLen;
    }
    int tempLen = textLen + (replaceLen - searchLen) * count + 1;
    temp = result = (char *)calloc(tempLen, sizeof(char));
    if (result != NULL) {
      while (count > 0) {
        insertPoint = strstr(text, search);
        lastReplacePos = (int)(insertPoint - text);
        memcpy(temp, text, lastReplacePos);
        temp += lastReplacePos;
        if (replaceLen > 0) {
          memcpy(temp, replacement, replaceLen);
          temp += replaceLen;
        }
        text += (lastReplacePos + searchLen);
        count--;
      }
      memcpy(temp, text, TextLength(text));
    }
  }
  return result;
}

static inline char *TextReplaceBetween(const char *text, const char *begin,
                                       const char *end, const char *replacement) {
  static char buffer[1024] = {0};
  memset(buffer, 0, 1024);
  if ((text != NULL) && (begin != NULL) && (end != NULL)) {
    int beginIndex = TextFindIndex(text, begin);
    if (beginIndex > -1) {
      int beginLen = TextLength(begin);
      int endIndex = TextFindIndex(text + beginIndex + beginLen, end);
      if (endIndex > -1) {
        endIndex += (beginIndex + beginLen);
        int textLen = TextLength(text);
        int replaceLen = (replacement == NULL) ? 0 : TextLength(replacement);
        if ((beginIndex + beginLen + replaceLen + (textLen - endIndex)) < (1024 - 1)) {
          strncpy(buffer, text, beginIndex + beginLen);
          if (replacement != NULL) {
            strncpy(buffer + beginIndex + beginLen, replacement, replaceLen);
          }
          strncpy(buffer + beginIndex + beginLen + replaceLen, text + endIndex,
                  textLen - endIndex);
        }
      }
    }
  }
  return buffer;
}

static inline char *TextReplaceBetweenAlloc(const char *text, const char *begin,
                                            const char *end, const char *replacement) {
  char *result = NULL;
  if ((text != NULL) && (begin != NULL) && (end != NULL)) {
    int beginIndex = TextFindIndex(text, begin);
    if (beginIndex > -1) {
      int beginLen = TextLength(begin);
      int endIndex = TextFindIndex(text + beginIndex + beginLen, end);
      if (endIndex > -1) {
        endIndex += (beginIndex + beginLen);
        int textLen = TextLength(text);
        int replaceLen = (replacement == NULL) ? 0 : TextLength(replacement);
        int toreplaceLen = endIndex - beginIndex - beginLen;
        result = (char *)calloc(textLen + replaceLen - toreplaceLen + 1, sizeof(char));
        strncpy(result, text, beginIndex + beginLen);
        if (replacement != NULL) {
          strncpy(result + beginIndex + beginLen, replacement, replaceLen);
        }
        strncpy(result + beginIndex + beginLen + replaceLen, text + endIndex,
                textLen - endIndex);
      }
    }
  }
  return result;
}

static inline char *TextInsert(const char *text, const char *insert, int position) {
  static char buffer[1024] = {0};
  memset(buffer, 0, 1024);
  int textLen = TextLength(text);
  if ((text != NULL) && (insert != NULL) && (position >= 0)) {
    if (position > textLen) {
      position = textLen;
    }
    int insertLen = TextLength(insert);
    if ((textLen + insertLen) < (1024 - 1)) {
      for (int i = 0; i < position; i++) {
        buffer[i] = text[i];
      }
      for (int i = 0; i < insertLen; i++) {
        buffer[i + position] = insert[i];
      }
      for (int i = position; i < textLen; i++) {
        buffer[i + insertLen] = text[i];
      }
      buffer[textLen + insertLen] = '\0';
    }
  }
  return buffer;
}

static inline char *TextInsertAlloc(const char *text, const char *insert,
                                    int position) {
  char *result = NULL;
  int textLen = TextLength(text);
  if ((text != NULL) && (insert != NULL) && (position >= 0)) {
    if (position > textLen) {
      position = textLen;
    }
    int insertLen = TextLength(insert);
    result = (char *)malloc(textLen + insertLen + 1);
    for (int i = 0; i < position; i++) {
      result[i] = text[i];
    }
    for (int i = 0; i < insertLen; i++) {
      result[i + position] = insert[i];
    }
    for (int i = position; i < textLen; i++) {
      result[i + insertLen] = text[i];
    }
    result[textLen + insertLen] = '\0';
  }
  return result;
}

static inline char *TextJoin(char **textList, int count, const char *delimiter) {
  static char buffer[1024] = {0};
  memset(buffer, 0, 1024);
  char *textPtr = buffer;
  int totalLength = 0;
  int delimiterLen = TextLength(delimiter);
  for (int i = 0; i < count; i++) {
    int textLength = TextLength(textList[i]);
    if ((totalLength + textLength + delimiterLen) < 1024) {
      memcpy(textPtr, textList[i], textLength);
      totalLength += textLength;
      textPtr += textLength;
      if ((delimiterLen > 0) && (i < (count - 1))) {
        memcpy(textPtr, delimiter, delimiterLen);
        totalLength += delimiterLen;
        textPtr += delimiterLen;
      }
    }
  }
  return buffer;
}

static inline char **TextSplit(const char *text, char delimiter, int *count) {
  static char *buffers[128] = {NULL};
  static char buffer[1024] = {0};
  memset(buffer, 0, 1024);
  buffers[0] = buffer;
  int counter = 0;
  if (text != NULL) {
    counter = 1;
    for (int i = 0; i < 1024 - 1; i++) {
      buffer[i] = text[i];
      if (buffer[i] == '\0') {
        break;
      } else if (buffer[i] == delimiter) {
        buffer[i] = '\0';
        buffers[counter] = buffer + i + 1;
        counter++;
        if (counter == 128) {
          break;
        }
      }
    }
  }
  *count = counter;
  return buffers;
}

static inline char *TextToPascal(const char *text) {
  static char buffer[1024] = {0};
  memset(buffer, 0, 1024);
  if ((text != NULL) && (text[0] != '\0')) {
    if ((text[0] >= 'a') && (text[0] <= 'z')) {
      buffer[0] = text[0] - 32;
    } else {
      buffer[0] = text[0];
    }
    for (int i = 1, j = 1; (i < 1024 - 1) && (text[j] != '\0'); i++, j++) {
      if (text[j] != '_') {
        buffer[i] = text[j];
      } else {
        while (text[j] == '_') {
          j++;
        }
        if (text[j] == '\0') {
          break;
        }
        if ((text[j] >= 'a') && (text[j] <= 'z')) {
          buffer[i] = text[j] - 32;
        } else {
          buffer[i] = text[j];
        }
      }
    }
  }
  return buffer;
}

static inline char *TextToSnake(const char *text) {
  static char buffer[1024] = {0};
  memset(buffer, 0, 1024);
  if (text != NULL) {
    for (int i = 0, j = 0; (i < 1024 - 1) && (text[j] != '\0'); j++) {
      if (text[j] == ' ') {
        if ((i > 0) && (buffer[i - 1] != '_')) {
          buffer[i] = '_';
          i++;
        }
      } else if ((text[j] >= 'A') && (text[j] <= 'Z')) {
        if ((i > 0) && (buffer[i - 1] != '_')) {
          char prev = text[j - 1];
          char next = text[j + 1];
          if (((prev >= 'a') && (prev <= 'z')) ||
              (((prev >= 'A') && (prev <= 'Z')) && ((next >= 'a') && (next <= 'z')))) {
            if (i < 1024 - 2) {
              buffer[i] = '_';
              i++;
            }
          }
        }
        buffer[i] = text[j] + 32;
        i++;
      } else {
        buffer[i] = text[j];
        i++;
      }
    }
  }
  return buffer;
}

static inline char *TextToCamel(const char *text) {
  static char buffer[1024] = {0};
  memset(buffer, 0, 1024);
  if ((text != NULL) && (text[0] != '\0')) {
    if ((text[0] >= 'A') && (text[0] <= 'Z')) {
      buffer[0] = text[0] + 32;
    } else {
      buffer[0] = text[0];
    }
    for (int i = 1, j = 1; (i < 1024 - 1) && (text[j] != '\0'); i++, j++) {
      if (text[j] != '_') {
        buffer[i] = text[j];
      } else {
        while (text[j] == '_') {
          j++;
        }
        if (text[j] == '\0') {
          break;
        }
        if ((text[j] >= 'a') && (text[j] <= 'z')) {
          buffer[i] = text[j] - 32;
        } else {
          buffer[i] = text[j];
        }
      }
    }
  }
  return buffer;
}

static inline char *LoadUTF8(const int *codepoints, int length) {
  char *text = NULL;
  if ((codepoints != NULL) && (length > 0)) {
    text = (char *)calloc(length * 5, 1);
    const char *utf8 = NULL;
    int size = 0;
    for (int i = 0, bytes = 0; i < length; i++) {
      utf8 = CodepointToUTF8(codepoints[i], &bytes);
      memcpy(text + size, utf8, bytes);
      size += bytes;
    }
    char *temp = (char *)calloc(size + 1, 1);
    memcpy(temp, text, size);
    free(text);
    text = temp;
  }
  return text;
}

static inline void UnloadUTF8(char *text) {
  free(text);
}

static inline int *LoadCodepoints(const char *text, int *count) {
  int *codepoints = NULL;
  int codepointCount = 0;
  if (text != NULL) {
    int textLength = TextLength(text);
    codepoints = (int *)calloc(textLength, sizeof(int));
    int codepointSize = 0;
    for (int i = 0; i < textLength; codepointCount++) {
      codepoints[codepointCount] = GetCodepointNext(text + i, &codepointSize);
      i += codepointSize;
    }
    int *temp = (int *)calloc(codepointCount, sizeof(int));
    for (int i = 0; i < codepointCount; i++) {
      temp[i] = codepoints[i];
    }
    free(codepoints);
    codepoints = temp;
  }
  *count = codepointCount;
  return codepoints;
}

static inline void UnloadCodepoints(int *codepoints) {
  free(codepoints);
}

static inline int GetCodepointCount(const char *text) {
  unsigned int length = 0;
  const char *ptr = text;
  if (ptr != NULL) {
    while (*ptr != '\0') {
      int next = 0;
      GetCodepointNext(ptr, &next);
      ptr += next;
      length++;
    }
  }
  return length;
}

static inline const char *CodepointToUTF8(int codepoint, int *utf8Size) {
  static char utf8[6] = {0};
  memset(utf8, 0, 6);
  int size = 0;
  if (codepoint <= 0x7f) {
    utf8[0] = (char)codepoint;
    size = 1;
  } else if (codepoint <= 0x7ff) {
    utf8[0] = (char)(((codepoint >> 6) & 0x1f) | 0xc0);
    utf8[1] = (char)((codepoint & 0x3f) | 0x80);
    size = 2;
  } else if (codepoint <= 0xffff) {
    utf8[0] = (char)(((codepoint >> 12) & 0x0f) | 0xe0);
    utf8[1] = (char)(((codepoint >> 6) & 0x3f) | 0x80);
    utf8[2] = (char)((codepoint & 0x3f) | 0x80);
    size = 3;
  } else if (codepoint <= 0x10ffff) {
    utf8[0] = (char)(((codepoint >> 18) & 0x07) | 0xf0);
    utf8[1] = (char)(((codepoint >> 12) & 0x3f) | 0x80);
    utf8[2] = (char)(((codepoint >> 6) & 0x3f) | 0x80);
    utf8[3] = (char)((codepoint & 0x3f) | 0x80);
    size = 4;
  }
  *utf8Size = size;
  return utf8;
}

static inline int GetCodepoint(const char *text, int *codepointSize) {
  int codepoint = 0x3f;
  *codepointSize = 1;
  if (text == NULL) {
    return codepoint;
  }
  int octet = (unsigned char)(text[0]);
  if (octet <= 0x7f) {
    codepoint = text[0];
  } else if ((octet & 0xe0) == 0xc0) {
    unsigned char octet1 = text[1];
    if ((octet1 == '\0') || ((octet1 >> 6) != 2)) {
      *codepointSize = 2;
      return codepoint;
    }
    if ((octet >= 0xc2) && (octet <= 0xdf)) {
      codepoint = ((octet & 0x1f) << 6) | (octet1 & 0x3f);
      *codepointSize = 2;
    }
  } else if ((octet & 0xf0) == 0xe0) {
    unsigned char octet1 = text[1];
    unsigned char octet2 = '\0';
    if ((octet1 == '\0') || ((octet1 >> 6) != 2)) {
      *codepointSize = 2;
      return codepoint;
    }
    octet2 = text[2];
    if ((octet2 == '\0') || ((octet2 >> 6) != 2)) {
      *codepointSize = 3;
      return codepoint;
    }
    if (((octet == 0xe0) && !((octet1 >= 0xa0) && (octet1 <= 0xbf))) ||
        ((octet == 0xed) && !((octet1 >= 0x80) && (octet1 <= 0x9f)))) {
      *codepointSize = 2;
      return codepoint;
    }
    if ((octet >= 0xe0) && (octet <= 0xef)) {
      codepoint = ((octet & 0xf) << 12) | ((octet1 & 0x3f) << 6) | (octet2 & 0x3f);
      *codepointSize = 3;
    }
  } else if ((octet & 0xf8) == 0xf0) {
    if (octet > 0xf4) {
      return codepoint;
    }
    unsigned char octet1 = text[1];
    unsigned char octet2 = '\0';
    unsigned char octet3 = '\0';
    if ((octet1 == '\0') || ((octet1 >> 6) != 2)) {
      *codepointSize = 2;
      return codepoint;
    }
    octet2 = text[2];
    if ((octet2 == '\0') || ((octet2 >> 6) != 2)) {
      *codepointSize = 3;
      return codepoint;
    }
    octet3 = text[3];
    if ((octet3 == '\0') || ((octet3 >> 6) != 2)) {
      *codepointSize = 4;
      return codepoint;
    }
    if (((octet == 0xf0) && !((octet1 >= 0x90) && (octet1 <= 0xbf))) ||
        ((octet == 0xf4) && !((octet1 >= 0x80) && (octet1 <= 0x8f)))) {
      *codepointSize = 2;
      return codepoint;
    }
    if (octet >= 0xf0) {
      codepoint = ((octet & 0x7) << 18) | ((octet1 & 0x3f) << 12) |
                  ((octet2 & 0x3f) << 6) | (octet3 & 0x3f);
      *codepointSize = 4;
    }
  }
  if (codepoint > 0x10ffff) {
    codepoint = 0x3f;
  }
  return codepoint;
}

static inline int GetCodepointNext(const char *text, int *codepointSize) {
  const char *ptr = text;
  int codepoint = 0x3f;
  *codepointSize = 1;
  if (text == NULL) {
    return codepoint;
  }
  if (0xf0 == (0xf8 & ptr[0])) {
    if (((ptr[1] & 0xC0) ^ 0x80) || ((ptr[2] & 0xC0) ^ 0x80) ||
        ((ptr[3] & 0xC0) ^ 0x80)) {
      return codepoint;
    }
    codepoint = ((0x07 & ptr[0]) << 18) | ((0x3f & ptr[1]) << 12) |
                ((0x3f & ptr[2]) << 6) | (0x3f & ptr[3]);
    *codepointSize = 4;
  } else if (0xe0 == (0xf0 & ptr[0])) {
    if (((ptr[1] & 0xC0) ^ 0x80) || ((ptr[2] & 0xC0) ^ 0x80)) {
      return codepoint;
    }
    codepoint = ((0x0f & ptr[0]) << 12) | ((0x3f & ptr[1]) << 6) | (0x3f & ptr[2]);
    *codepointSize = 3;
  } else if (0xc0 == (0xe0 & ptr[0])) {
    if ((ptr[1] & 0xC0) ^ 0x80) {
      return codepoint;
    }
    codepoint = ((0x1f & ptr[0]) << 6) | (0x3f & ptr[1]);
    *codepointSize = 2;
  } else if (0x00 == (0x80 & ptr[0])) {
    codepoint = ptr[0];
    *codepointSize = 1;
  }
  return codepoint;
}

static inline int GetCodepointPrevious(const char *text, int *codepointSize) {
  const char *ptr = text;
  int codepoint = 0x3f;
  *codepointSize = 1;
  if (text == NULL) {
    return codepoint;
  }
  do {
    ptr--;
  } while (((0x80 & ptr[0]) != 0) && ((0xc0 & ptr[0]) == 0x80));
  int cpSize = 0;
  codepoint = GetCodepointNext(ptr, &cpSize);
  if (codepoint != 0) {
    *codepointSize = cpSize;
  }
  return codepoint;
}
