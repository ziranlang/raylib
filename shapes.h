/* Adapted from raylib 6.2 by Ramon Santamaria. Altered for header-only C99 and portable
 * ZX storage. See RAYLIB-LICENSE. */
static Texture2D texShapes = {1, 1, 1, 1, 7};
static Rectangle texShapesRec = {0, 0, 1, 1};
static inline void SetShapesTexture(Texture2D texture, Rectangle rec);
static inline Texture2D GetShapesTexture(void);
static inline Rectangle GetShapesTextureRectangle(void);
static inline void DrawPixel(int posX, int posY, Color color);
static inline void DrawPixelV(Vector2 position, Color color);
static inline void DrawLine(int startPosX, int startPosY, int endPosX, int endPosY,
                            Color color);
static inline void DrawLineEx(Vector2 startPos, Vector2 endPos, float thick,
                              Color color);
static inline void DrawLineV(Vector2 startPos, Vector2 endPos, Color color);
static inline void DrawLineStrip(const Vector2 *points, int pointCount, Color color);
static inline void DrawLineBezier(Vector2 startPos, Vector2 endPos, float thick,
                                  Color color);
static inline void DrawLineDashed(Vector2 startPos, Vector2 endPos, int dashSize,
                                  int spaceSize, Color color);
static inline void DrawTriangle(Vector2 v1, Vector2 v2, Vector2 v3, Color color);
static inline void DrawTriangleGradient(Vector2 v1, Vector2 v2, Vector2 v3, Color c1,
                                        Color c2, Color c3);
static inline void DrawTriangleLines(Vector2 v1, Vector2 v2, Vector2 v3, Color color);
static inline void DrawTriangleLinesEx(Vector2 v1, Vector2 v2, Vector2 v3, float thick,
                                       Color color);
static inline void DrawTriangleFan(const Vector2 *points, int pointCount, Color color);
static inline void DrawTriangleStrip(const Vector2 *points, int pointCount,
                                     Color color);
static inline void DrawRectangle(int posX, int posY, int width, int height,
                                 Color color);
static inline void DrawRectangleV(Vector2 position, Vector2 size, Color color);
static inline void DrawRectangleRec(Rectangle rec, Color color);
static inline void DrawRectanglePro(Rectangle rec, Vector2 origin, float rotation,
                                    Color color);
static inline void DrawRectangleGradientV(int posX, int posY, int width, int height,
                                          Color top, Color bottom);
static inline void DrawRectangleGradientH(int posX, int posY, int width, int height,
                                          Color left, Color right);
static inline void DrawRectangleGradientEx(Rectangle rec, Color col1, Color col2,
                                           Color col3, Color col4);
static inline void DrawRectangleLines(int posX, int posY, int width, int height,
                                      Color color);
static inline void DrawRectangleLinesEx(Rectangle rec, float thick, Color color);
static inline void DrawRectangleRounded(Rectangle rec, float roundness, int segments,
                                        Color color);
static inline void DrawRectangleRoundedLines(Rectangle rec, float roundness,
                                             int segments, Color color);
static inline void DrawRectangleRoundedLinesEx(Rectangle rec, float roundness,
                                               int segments, float thick, Color color);
static inline void DrawPoly(Vector2 center, int sides, float radius, float rotation,
                            Color color);
static inline void DrawPolyLines(Vector2 center, int sides, float radius,
                                 float rotation, Color color);
static inline void DrawPolyLinesEx(Vector2 center, int sides, float radius,
                                   float rotation, float thick, Color color);
static inline void DrawCircle(int centerX, int centerY, float radius, Color color);
static inline void DrawCircleV(Vector2 center, float radius, Color color);
static inline void DrawCircleGradient(Vector2 center, float radius, Color inner,
                                      Color outer);
static inline void DrawCircleSector(Vector2 center, float radius, float startAngle,
                                    float endAngle, int segments, Color color);
static inline void DrawCircleSectorLines(Vector2 center, float radius, float startAngle,
                                         float endAngle, int segments, Color color);
static inline void DrawCircleSectorLinesEx(Vector2 center, float radius,
                                           float startAngle, float endAngle,
                                           int segments, float thick, Color color);
static inline void DrawCircleLines(int centerX, int centerY, float radius, Color color);
static inline void DrawCircleLinesV(Vector2 center, float radius, Color color);
static inline void DrawCircleLinesEx(Vector2 center, float radius, float thick,
                                     Color color);
static inline void DrawEllipse(int centerX, int centerY, float radiusH, float radiusV,
                               Color color);
static inline void DrawEllipseV(Vector2 center, float radiusH, float radiusV,
                                Color color);
static inline void DrawEllipseLines(int centerX, int centerY, float radiusH,
                                    float radiusV, Color color);
static inline void DrawEllipseLinesV(Vector2 center, float radiusH, float radiusV,
                                     Color color);
static inline void DrawEllipseLinesEx(Vector2 center, float radiusH, float radiusV,
                                      float thick, Color color);
static inline void DrawRing(Vector2 center, float innerRadius, float outerRadius,
                            float startAngle, float endAngle, int segments,
                            Color color);
static inline void DrawRingLines(Vector2 center, float innerRadius, float outerRadius,
                                 float startAngle, float endAngle, int segments,
                                 Color color);
static inline void DrawRingLinesEx(Vector2 center, float innerRadius, float outerRadius,
                                   float startAngle, float endAngle, int segments,
                                   float thick, Color color);
static inline void DrawSplineLinear(const Vector2 *points, int pointCount, float thick,
                                    Color color);
static inline void DrawSplineBasis(const Vector2 *points, int pointCount, float thick,
                                   Color color);
static inline void DrawSplineCatmullRom(const Vector2 *points, int pointCount,
                                        float thick, Color color);
static inline void DrawSplineBezierQuadratic(const Vector2 *points, int pointCount,
                                             float thick, Color color);
static inline void DrawSplineBezierCubic(const Vector2 *points, int pointCount,
                                         float thick, Color color);
static inline void DrawSplineSegmentLinear(Vector2 p1, Vector2 p2, float thick,
                                           Color color);
static inline void DrawSplineSegmentBasis(Vector2 p1, Vector2 p2, Vector2 p3,
                                          Vector2 p4, float thick, Color color);
static inline void DrawSplineSegmentCatmullRom(Vector2 p1, Vector2 p2, Vector2 p3,
                                               Vector2 p4, float thick, Color color);
static inline void DrawSplineSegmentBezierQuadratic(Vector2 p1, Vector2 c2, Vector2 p3,
                                                    float thick, Color color);
static inline void DrawSplineSegmentBezierCubic(Vector2 p1, Vector2 c2, Vector2 c3,
                                                Vector2 p4, float thick, Color color);
static inline float EaseCubicInOut(float t, float b, float c, float d);

static inline void SetShapesTexture(Texture2D texture, Rectangle rec) {
  if ((texture.id == 0) || (rec.width == 0) || (rec.height == 0)) {
    texShapes = (Texture2D){1, 1, 1, 1, 7};
    texShapesRec = (Rectangle){0.0f, 0.0f, 1.0f, 1.0f};
  } else {
    texShapes = texture;
    texShapesRec = rec;
  }
}

static inline Texture2D GetShapesTexture(void) {
  return texShapes;
}

static inline Rectangle GetShapesTextureRectangle(void) {
  return texShapesRec;
}

static inline void DrawPixel(int posX, int posY, Color color) {
  DrawPixelV((Vector2){(float)posX, (float)posY}, color);
}

static inline void DrawPixelV(Vector2 position, Color color) {
  rlSetTexture(GetShapesTexture().id);
  Rectangle shapeRect = GetShapesTextureRectangle();
  rlBegin(RL_QUADS);
  rlColor4ub(color.r, color.g, color.b, color.a);
  rlTexCoord2f(shapeRect.x / texShapes.width, shapeRect.y / texShapes.height);
  rlVertex2f(position.x, position.y);
  rlTexCoord2f(shapeRect.x / texShapes.width,
               (shapeRect.y + shapeRect.height) / texShapes.height);
  rlVertex2f(position.x, position.y + 1);
  rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
               (shapeRect.y + shapeRect.height) / texShapes.height);
  rlVertex2f(position.x + 1, position.y + 1);
  rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
               shapeRect.y / texShapes.height);
  rlVertex2f(position.x + 1, position.y);
  rlEnd();
  rlSetTexture(0);
}

static inline void DrawLine(int startPosX, int startPosY, int endPosX, int endPosY,
                            Color color) {
  rlBegin(RL_LINES);
  rlColor4ub(color.r, color.g, color.b, color.a);
  rlVertex2f((float)startPosX, (float)startPosY);
  rlVertex2f((float)endPosX, (float)endPosY);
  rlEnd();
}

static inline void DrawLineEx(Vector2 startPos, Vector2 endPos, float thick,
                              Color color) {
  Vector2 delta = {endPos.x - startPos.x, endPos.y - startPos.y};
  float length = sqrt(delta.x * delta.x + delta.y * delta.y);
  if ((length > 0) && (thick > 0)) {
    float scale = thick / (2 * length);
    Vector2 radius = {-scale * delta.y, scale * delta.x};
    Vector2 strip[4] = {{startPos.x - radius.x, startPos.y - radius.y},
                        {startPos.x + radius.x, startPos.y + radius.y},
                        {endPos.x - radius.x, endPos.y - radius.y},
                        {endPos.x + radius.x, endPos.y + radius.y}};
    DrawTriangleStrip(strip, 4, color);
  }
}

static inline void DrawLineV(Vector2 startPos, Vector2 endPos, Color color) {
  rlBegin(RL_LINES);
  rlColor4ub(color.r, color.g, color.b, color.a);
  rlVertex2f(startPos.x, startPos.y);
  rlVertex2f(endPos.x, endPos.y);
  rlEnd();
}

static inline void DrawLineStrip(const Vector2 *points, int pointCount, Color color) {
  if (pointCount < 2) {
    return;
  }
  rlBegin(RL_LINES);
  rlColor4ub(color.r, color.g, color.b, color.a);
  for (int i = 0; i < pointCount - 1; i++) {
    rlVertex2f(points[i].x, points[i].y);
    rlVertex2f(points[i + 1].x, points[i + 1].y);
  }
  rlEnd();
}

static inline void DrawLineBezier(Vector2 startPos, Vector2 endPos, float thick,
                                  Color color) {
  Vector2 previous = startPos;
  Vector2 current = {0};
  Vector2 points[2 * 24 + 2] = {0};
  for (int i = 1; i <= 24; i++) {
    current.y = EaseCubicInOut((float)i, startPos.y, endPos.y - startPos.y, (float)24);
    current.x = previous.x + (endPos.x - startPos.x) / (float)24;
    float dy = current.y - previous.y;
    float dx = current.x - previous.x;
    float size = 0.5f * thick / sqrt(dx * dx + dy * dy);
    if (i == 1) {
      points[0].x = previous.x + dy * size;
      points[0].y = previous.y - dx * size;
      points[1].x = previous.x - dy * size;
      points[1].y = previous.y + dx * size;
    }
    points[2 * i + 1].x = current.x - dy * size;
    points[2 * i + 1].y = current.y + dx * size;
    points[2 * i].x = current.x + dy * size;
    points[2 * i].y = current.y - dx * size;
    previous = current;
  }
  DrawTriangleStrip(points, 2 * 24 + 2, color);
}

static inline void DrawLineDashed(Vector2 startPos, Vector2 endPos, int dashSize,
                                  int spaceSize, Color color) {
  float dx = endPos.x - startPos.x;
  float dy = endPos.y - startPos.y;
  float lineLength = sqrt(dx * dx + dy * dy);
  if ((lineLength < (dashSize + spaceSize)) || (dashSize <= 0)) {
    DrawLineV(startPos, endPos, color);
    return;
  }
  float invLineLength = 1.0f / lineLength;
  float dirX = dx * invLineLength;
  float dirY = dy * invLineLength;
  Vector2 currentPos = startPos;
  float distanceTraveled = 0;
  rlBegin(RL_LINES);
  rlColor4ub(color.r, color.g, color.b, color.a);
  while (distanceTraveled < lineLength) {
    float dashEndDist = distanceTraveled + dashSize;
    if (dashEndDist > lineLength) {
      dashEndDist = lineLength;
    }
    Vector2 dashEndPos = {startPos.x + dashEndDist * dirX,
                          startPos.y + dashEndDist * dirY};
    rlVertex2f(currentPos.x, currentPos.y);
    rlVertex2f(dashEndPos.x, dashEndPos.y);
    distanceTraveled = dashEndDist + spaceSize;
    currentPos.x = startPos.x + distanceTraveled * dirX;
    currentPos.y = startPos.y + distanceTraveled * dirY;
  }
  rlEnd();
}

static inline void DrawTriangle(Vector2 v1, Vector2 v2, Vector2 v3, Color color) {
  DrawTriangleGradient(v1, v2, v3, color, color, color);
}

static inline void DrawTriangleGradient(Vector2 v1, Vector2 v2, Vector2 v3, Color c1,
                                        Color c2, Color c3) {
  rlSetTexture(GetShapesTexture().id);
  Rectangle shapeRect = GetShapesTextureRectangle();
  rlBegin(RL_QUADS);
  rlColor4ub(c1.r, c1.g, c1.b, c1.a);
  rlTexCoord2f(shapeRect.x / texShapes.width, shapeRect.y / texShapes.height);
  rlVertex2f(v1.x, v1.y);
  rlColor4ub(c2.r, c2.g, c2.b, c2.a);
  rlTexCoord2f(shapeRect.x / texShapes.width,
               (shapeRect.y + shapeRect.height) / texShapes.height);
  rlVertex2f(v2.x, v2.y);
  rlColor4ub(c3.r, c3.g, c3.b, c3.a);
  rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
               (shapeRect.y + shapeRect.height) / texShapes.height);
  rlVertex2f(v3.x, v3.y);
  rlColor4ub(c3.r, c3.g, c3.b, c3.a);
  rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
               shapeRect.y / texShapes.height);
  rlVertex2f(v3.x, v3.y);
  rlEnd();
  rlSetTexture(0);
}

static inline void DrawTriangleLines(Vector2 v1, Vector2 v2, Vector2 v3, Color color) {
  rlBegin(RL_LINES);
  rlColor4ub(color.r, color.g, color.b, color.a);
  rlVertex2f(v1.x, v1.y);
  rlVertex2f(v2.x, v2.y);
  rlVertex2f(v2.x, v2.y);
  rlVertex2f(v3.x, v3.y);
  rlVertex2f(v3.x, v3.y);
  rlVertex2f(v1.x, v1.y);
  rlEnd();
}

static inline void DrawTriangleLinesEx(Vector2 v1, Vector2 v2, Vector2 v3, float thick,
                                       Color color) {
  Vector2 e1 = {v2.x - v3.x, v2.y - v3.y};
  Vector2 e2 = {v3.x - v1.x, v3.y - v1.y};
  Vector2 e3 = {v1.x - v2.x, v1.y - v2.y};
  float e1Length = sqrt(e1.x * e1.x + e1.y * e1.y);
  float e2Length = sqrt(e2.x * e2.x + e2.y * e2.y);
  float e3Length = sqrt(e3.x * e3.x + e3.y * e3.y);
  float perimeter = e1Length + e2Length + e3Length;
  float semiperimeter = perimeter / 2.0f;
  Vector2 incenter = {(e1Length * v1.x + e2Length * v2.x + e3Length * v3.x) / perimeter,
                      (e1Length * v1.y + e2Length * v2.y + e3Length * v3.y) /
                          perimeter};
  float inradius = sqrt(((semiperimeter - e1Length) * (semiperimeter - e2Length) *
                         (semiperimeter - e3Length)) /
                        semiperimeter);
  float scale = 1.0f - thick / inradius;
  if (scale <= 0.0f) {
    DrawTriangle(v1, v2, v3, color);
    return;
  }
  Vector2 v4 = {incenter.x + (v1.x - incenter.x) * scale,
                incenter.y + (v1.y - incenter.y) * scale};
  Vector2 v5 = {incenter.x + (v2.x - incenter.x) * scale,
                incenter.y + (v2.y - incenter.y) * scale};
  Vector2 v6 = {incenter.x + (v3.x - incenter.x) * scale,
                incenter.y + (v3.y - incenter.y) * scale};
  if (thick < 0.0f) {
    Vector2 temp = v1;
    v1 = v4;
    v4 = temp;
    temp = v2;
    v2 = v5;
    v5 = temp;
    temp = v3;
    v3 = v6;
    v6 = temp;
  }
  rlSetTexture(GetShapesTexture().id);
  Rectangle shapeRect = GetShapesTextureRectangle();
  rlBegin(RL_QUADS);
  rlColor4ub(color.r, color.g, color.b, color.a);
  rlTexCoord2f(shapeRect.x / texShapes.width, shapeRect.y / texShapes.height);
  rlVertex2f(v1.x, v1.y);
  rlTexCoord2f(shapeRect.x / texShapes.width,
               (shapeRect.y + shapeRect.height) / texShapes.height);
  rlVertex2f(v2.x, v2.y);
  rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
               (shapeRect.y + shapeRect.height) / texShapes.height);
  rlVertex2f(v5.x, v5.y);
  rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
               shapeRect.y / texShapes.height);
  rlVertex2f(v4.x, v4.y);
  rlTexCoord2f(shapeRect.x / texShapes.width, shapeRect.y / texShapes.height);
  rlVertex2f(v2.x, v2.y);
  rlTexCoord2f(shapeRect.x / texShapes.width,
               (shapeRect.y + shapeRect.height) / texShapes.height);
  rlVertex2f(v3.x, v3.y);
  rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
               (shapeRect.y + shapeRect.height) / texShapes.height);
  rlVertex2f(v6.x, v6.y);
  rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
               shapeRect.y / texShapes.height);
  rlVertex2f(v5.x, v5.y);
  rlTexCoord2f(shapeRect.x / texShapes.width, shapeRect.y / texShapes.height);
  rlVertex2f(v3.x, v3.y);
  rlTexCoord2f(shapeRect.x / texShapes.width,
               (shapeRect.y + shapeRect.height) / texShapes.height);
  rlVertex2f(v1.x, v1.y);
  rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
               (shapeRect.y + shapeRect.height) / texShapes.height);
  rlVertex2f(v4.x, v4.y);
  rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
               shapeRect.y / texShapes.height);
  rlVertex2f(v6.x, v6.y);
  rlEnd();
  rlSetTexture(0);
}

static inline void DrawTriangleFan(const Vector2 *points, int pointCount, Color color) {
  if (pointCount >= 3) {
    rlSetTexture(GetShapesTexture().id);
    Rectangle shapeRect = GetShapesTextureRectangle();
    rlBegin(RL_QUADS);
    rlColor4ub(color.r, color.g, color.b, color.a);
    for (int i = 1; i < pointCount - 1; i++) {
      rlTexCoord2f(shapeRect.x / texShapes.width, shapeRect.y / texShapes.height);
      rlVertex2f(points[0].x, points[0].y);
      rlTexCoord2f(shapeRect.x / texShapes.width,
                   (shapeRect.y + shapeRect.height) / texShapes.height);
      rlVertex2f(points[i].x, points[i].y);
      rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
                   (shapeRect.y + shapeRect.height) / texShapes.height);
      rlVertex2f(points[i + 1].x, points[i + 1].y);
      rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
                   shapeRect.y / texShapes.height);
      rlVertex2f(points[i + 1].x, points[i + 1].y);
    }
    rlEnd();
    rlSetTexture(0);
  }
}

static inline void DrawTriangleStrip(const Vector2 *points, int pointCount,
                                     Color color) {
  if (pointCount >= 3) {
    rlBegin(RL_TRIANGLES);
    rlColor4ub(color.r, color.g, color.b, color.a);
    for (int i = 2; i < pointCount; i++) {
      if ((i % 2) == 0) {
        rlVertex2f(points[i].x, points[i].y);
        rlVertex2f(points[i - 2].x, points[i - 2].y);
        rlVertex2f(points[i - 1].x, points[i - 1].y);
      } else {
        rlVertex2f(points[i].x, points[i].y);
        rlVertex2f(points[i - 1].x, points[i - 1].y);
        rlVertex2f(points[i - 2].x, points[i - 2].y);
      }
    }
    rlEnd();
  }
}

static inline void DrawRectangle(int posX, int posY, int width, int height,
                                 Color color) {
  DrawRectangleV((Vector2){(float)posX, (float)posY},
                 (Vector2){(float)width, (float)height}, color);
}

static inline void DrawRectangleV(Vector2 position, Vector2 size, Color color) {
  DrawRectanglePro((Rectangle){position.x, position.y, size.x, size.y},
                   (Vector2){0.0f, 0.0f}, 0.0f, color);
}

static inline void DrawRectangleRec(Rectangle rec, Color color) {
  DrawRectanglePro(rec, (Vector2){0.0f, 0.0f}, 0.0f, color);
}

static inline void DrawRectanglePro(Rectangle rec, Vector2 origin, float rotation,
                                    Color color) {
  Vector2 topLeft = {0};
  Vector2 topRight = {0};
  Vector2 bottomLeft = {0};
  Vector2 bottomRight = {0};
  if (rotation == 0.0f) {
    float x = rec.x - origin.x;
    float y = rec.y - origin.y;
    topLeft = (Vector2){x, y};
    topRight = (Vector2){x + rec.width, y};
    bottomLeft = (Vector2){x, y + rec.height};
    bottomRight = (Vector2){x + rec.width, y + rec.height};
  } else {
    float sinRotation = sin(rotation * DEG2RAD);
    float cosRotation = cos(rotation * DEG2RAD);
    float x = rec.x;
    float y = rec.y;
    float dx = -origin.x;
    float dy = -origin.y;
    topLeft.x = x + dx * cosRotation - dy * sinRotation;
    topLeft.y = y + dx * sinRotation + dy * cosRotation;
    topRight.x = x + (dx + rec.width) * cosRotation - dy * sinRotation;
    topRight.y = y + (dx + rec.width) * sinRotation + dy * cosRotation;
    bottomLeft.x = x + dx * cosRotation - (dy + rec.height) * sinRotation;
    bottomLeft.y = y + dx * sinRotation + (dy + rec.height) * cosRotation;
    bottomRight.x =
        x + (dx + rec.width) * cosRotation - (dy + rec.height) * sinRotation;
    bottomRight.y =
        y + (dx + rec.width) * sinRotation + (dy + rec.height) * cosRotation;
  }
  rlSetTexture(GetShapesTexture().id);
  Rectangle shapeRect = GetShapesTextureRectangle();
  rlBegin(RL_QUADS);
  rlColor4ub(color.r, color.g, color.b, color.a);
  rlTexCoord2f(shapeRect.x / texShapes.width, shapeRect.y / texShapes.height);
  rlVertex2f(topLeft.x, topLeft.y);
  rlTexCoord2f(shapeRect.x / texShapes.width,
               (shapeRect.y + shapeRect.height) / texShapes.height);
  rlVertex2f(bottomLeft.x, bottomLeft.y);
  rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
               (shapeRect.y + shapeRect.height) / texShapes.height);
  rlVertex2f(bottomRight.x, bottomRight.y);
  rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
               shapeRect.y / texShapes.height);
  rlVertex2f(topRight.x, topRight.y);
  rlEnd();
  rlSetTexture(0);
}

static inline void DrawRectangleGradientV(int posX, int posY, int width, int height,
                                          Color top, Color bottom) {
  DrawRectangleGradientEx(
      (Rectangle){(float)posX, (float)posY, (float)width, (float)height}, top, bottom,
      bottom, top);
}

static inline void DrawRectangleGradientH(int posX, int posY, int width, int height,
                                          Color left, Color right) {
  DrawRectangleGradientEx(
      (Rectangle){(float)posX, (float)posY, (float)width, (float)height}, left, left,
      right, right);
}

static inline void DrawRectangleGradientEx(Rectangle rec, Color col1, Color col2,
                                           Color col3, Color col4) {
  rlSetTexture(GetShapesTexture().id);
  Rectangle shapeRect = GetShapesTextureRectangle();
  rlBegin(RL_QUADS);
  rlColor4ub(col1.r, col1.g, col1.b, col1.a);
  rlTexCoord2f(shapeRect.x / texShapes.width, shapeRect.y / texShapes.height);
  rlVertex2f(rec.x, rec.y);
  rlColor4ub(col2.r, col2.g, col2.b, col2.a);
  rlTexCoord2f(shapeRect.x / texShapes.width,
               (shapeRect.y + shapeRect.height) / texShapes.height);
  rlVertex2f(rec.x, rec.y + rec.height);
  rlColor4ub(col3.r, col3.g, col3.b, col3.a);
  rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
               (shapeRect.y + shapeRect.height) / texShapes.height);
  rlVertex2f(rec.x + rec.width, rec.y + rec.height);
  rlColor4ub(col4.r, col4.g, col4.b, col4.a);
  rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
               shapeRect.y / texShapes.height);
  rlVertex2f(rec.x + rec.width, rec.y);
  rlEnd();
  rlSetTexture(0);
}

static inline void DrawRectangleLines(int posX, int posY, int width, int height,
                                      Color color) {
  Matrix mat = rlGetMatrixTransform();
  float xOffset = 0.5f / mat.m0;
  float yOffset = 0.5f / mat.m5;
  rlBegin(RL_LINES);
  rlColor4ub(color.r, color.g, color.b, color.a);
  rlVertex2f((float)posX + xOffset, (float)posY + yOffset);
  rlVertex2f((float)posX + (float)width - xOffset, (float)posY + yOffset);
  rlVertex2f((float)posX + (float)width - xOffset, (float)posY + yOffset);
  rlVertex2f((float)posX + (float)width - xOffset,
             (float)posY + (float)height - yOffset);
  rlVertex2f((float)posX + (float)width - xOffset,
             (float)posY + (float)height - yOffset);
  rlVertex2f((float)posX + xOffset, (float)posY + (float)height - yOffset);
  rlVertex2f((float)posX + xOffset, (float)posY + (float)height - yOffset);
  rlVertex2f((float)posX + xOffset, (float)posY + yOffset);
  rlEnd();
}

static inline void DrawRectangleLinesEx(Rectangle rec, float thick, Color color) {
  if ((thick > rec.width / 2) || (thick > rec.height / 2)) {
    if (rec.width >= rec.height) {
      thick = rec.height / 2;
    } else if (rec.width <= rec.height) {
      thick = rec.width / 2;
    }
  }
  if (thick > 0.0f) {
    Rectangle top = {rec.x, rec.y, rec.width, thick};
    Rectangle bottom = {rec.x, rec.y - thick + rec.height, rec.width, thick};
    Rectangle left = {rec.x, rec.y + thick, thick, rec.height - thick * 2.0f};
    Rectangle right = {rec.x - thick + rec.width, rec.y + thick, thick,
                       rec.height - thick * 2.0f};
    DrawRectangleRec(top, color);
    DrawRectangleRec(bottom, color);
    DrawRectangleRec(left, color);
    DrawRectangleRec(right, color);
  } else {
    thick *= -1.0f;
    Rectangle top = {rec.x - thick, rec.y - thick, rec.width + thick * 2.0f, thick};
    Rectangle bottom = {rec.x - thick, rec.y + rec.height, rec.width + thick * 2.0f,
                        thick};
    Rectangle left = {rec.x - thick, rec.y, thick, rec.height};
    Rectangle right = {rec.x + rec.width, rec.y, thick, rec.height};
    DrawRectangleRec(top, color);
    DrawRectangleRec(bottom, color);
    DrawRectangleRec(left, color);
    DrawRectangleRec(right, color);
  }
}

static inline void DrawRectangleRounded(Rectangle rec, float roundness, int segments,
                                        Color color) {
  if (roundness <= 0.0f) {
    DrawRectangleRec(rec, color);
    return;
  }
  if (roundness >= 1.0f) {
    roundness = 1.0f;
  }
  float radius = (rec.width > rec.height) ? (rec.height * roundness) / 2
                                          : (rec.width * roundness) / 2;
  if (radius <= 0.0f) {
    return;
  }
  if (segments < 1) {
    float th = acos(2 * pow(1 - 0.5f / radius, 2) - 1);
    segments = (int)ceil((2 * PI / th) / 4.0f);
    if (segments <= 0) {
      segments = 4;
    }
  }
  float stepLength = 90.0f / (float)segments;
  float x0 = rec.x + radius;
  float x1 = (rec.x + rec.width) - radius;
  float x2 = rec.x + rec.width;
  float x3 = rec.x;
  float y0 = rec.y;
  float y1 = rec.y + radius;
  float y2 = (rec.y + rec.height) - radius;
  float y3 = rec.y + rec.height;
  Vector2 points[12] = {{x0, y0}, {x1, y0}, {x2, y1}, {x2, y2}, {x1, y3}, {x0, y3},
                        {x3, y2}, {x3, y1}, {x0, y1}, {x1, y1}, {x1, y2}, {x0, y2}};
  Vector2 centers[4] = {points[8], points[9], points[10], points[11]};
  const float angles[4] = {180.0f, 270.0f, 0.0f, 90.0f};
  rlSetTexture(GetShapesTexture().id);
  Rectangle shapeRect = GetShapesTextureRectangle();
  rlBegin(RL_QUADS);
  for (int k = 0; k < 4; k++) {
    float angle = angles[k];
    Vector2 center = centers[k];
    for (int i = 0; i < segments / 2; i++) {
      rlColor4ub(color.r, color.g, color.b, color.a);
      rlTexCoord2f(shapeRect.x / texShapes.width, shapeRect.y / texShapes.height);
      rlVertex2f(center.x, center.y);
      rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
                   shapeRect.y / texShapes.height);
      rlVertex2f(center.x + cos(DEG2RAD * (angle + stepLength * 2)) * radius,
                 center.y + sin(DEG2RAD * (angle + stepLength * 2)) * radius);
      rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
                   (shapeRect.y + shapeRect.height) / texShapes.height);
      rlVertex2f(center.x + cos(DEG2RAD * (angle + stepLength)) * radius,
                 center.y + sin(DEG2RAD * (angle + stepLength)) * radius);
      rlTexCoord2f(shapeRect.x / texShapes.width,
                   (shapeRect.y + shapeRect.height) / texShapes.height);
      rlVertex2f(center.x + cos(DEG2RAD * angle) * radius,
                 center.y + sin(DEG2RAD * angle) * radius);
      angle += (stepLength * 2);
    }
    if ((segments % 2) == 1) {
      rlColor4ub(color.r, color.g, color.b, color.a);
      rlTexCoord2f(shapeRect.x / texShapes.width, shapeRect.y / texShapes.height);
      rlVertex2f(center.x, center.y);
      rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
                   (shapeRect.y + shapeRect.height) / texShapes.height);
      rlVertex2f(center.x + cos(DEG2RAD * (angle + stepLength)) * radius,
                 center.y + sin(DEG2RAD * (angle + stepLength)) * radius);
      rlTexCoord2f(shapeRect.x / texShapes.width,
                   (shapeRect.y + shapeRect.height) / texShapes.height);
      rlVertex2f(center.x + cos(DEG2RAD * angle) * radius,
                 center.y + sin(DEG2RAD * angle) * radius);
      rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
                   shapeRect.y / texShapes.height);
      rlVertex2f(center.x, center.y);
    }
  }
  rlColor4ub(color.r, color.g, color.b, color.a);
  rlTexCoord2f(shapeRect.x / texShapes.width, shapeRect.y / texShapes.height);
  rlVertex2f(points[0].x, points[0].y);
  rlTexCoord2f(shapeRect.x / texShapes.width,
               (shapeRect.y + shapeRect.height) / texShapes.height);
  rlVertex2f(points[8].x, points[8].y);
  rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
               (shapeRect.y + shapeRect.height) / texShapes.height);
  rlVertex2f(points[9].x, points[9].y);
  rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
               shapeRect.y / texShapes.height);
  rlVertex2f(points[1].x, points[1].y);
  rlColor4ub(color.r, color.g, color.b, color.a);
  rlTexCoord2f(shapeRect.x / texShapes.width, shapeRect.y / texShapes.height);
  rlVertex2f(points[2].x, points[2].y);
  rlTexCoord2f(shapeRect.x / texShapes.width,
               (shapeRect.y + shapeRect.height) / texShapes.height);
  rlVertex2f(points[9].x, points[9].y);
  rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
               (shapeRect.y + shapeRect.height) / texShapes.height);
  rlVertex2f(points[10].x, points[10].y);
  rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
               shapeRect.y / texShapes.height);
  rlVertex2f(points[3].x, points[3].y);
  rlColor4ub(color.r, color.g, color.b, color.a);
  rlTexCoord2f(shapeRect.x / texShapes.width, shapeRect.y / texShapes.height);
  rlVertex2f(points[11].x, points[11].y);
  rlTexCoord2f(shapeRect.x / texShapes.width,
               (shapeRect.y + shapeRect.height) / texShapes.height);
  rlVertex2f(points[5].x, points[5].y);
  rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
               (shapeRect.y + shapeRect.height) / texShapes.height);
  rlVertex2f(points[4].x, points[4].y);
  rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
               shapeRect.y / texShapes.height);
  rlVertex2f(points[10].x, points[10].y);
  rlColor4ub(color.r, color.g, color.b, color.a);
  rlTexCoord2f(shapeRect.x / texShapes.width, shapeRect.y / texShapes.height);
  rlVertex2f(points[7].x, points[7].y);
  rlTexCoord2f(shapeRect.x / texShapes.width,
               (shapeRect.y + shapeRect.height) / texShapes.height);
  rlVertex2f(points[6].x, points[6].y);
  rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
               (shapeRect.y + shapeRect.height) / texShapes.height);
  rlVertex2f(points[11].x, points[11].y);
  rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
               shapeRect.y / texShapes.height);
  rlVertex2f(points[8].x, points[8].y);
  rlColor4ub(color.r, color.g, color.b, color.a);
  rlTexCoord2f(shapeRect.x / texShapes.width, shapeRect.y / texShapes.height);
  rlVertex2f(points[8].x, points[8].y);
  rlTexCoord2f(shapeRect.x / texShapes.width,
               (shapeRect.y + shapeRect.height) / texShapes.height);
  rlVertex2f(points[11].x, points[11].y);
  rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
               (shapeRect.y + shapeRect.height) / texShapes.height);
  rlVertex2f(points[10].x, points[10].y);
  rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
               shapeRect.y / texShapes.height);
  rlVertex2f(points[9].x, points[9].y);
  rlEnd();
  rlSetTexture(0);
}

static inline void DrawRectangleRoundedLines(Rectangle rec, float roundness,
                                             int segments, Color color) {
  if (roundness <= 0.0f) {
    DrawRectangleLines((int)rec.x, (int)rec.y, (int)rec.width, (int)rec.height, color);
    return;
  }
  if (roundness >= 1.0f) {
    roundness = 1.0f;
  }
  float radius = (rec.width > rec.height) ? (rec.height * roundness) / 2
                                          : (rec.width * roundness) / 2;
  if (radius <= 0.0f) {
    return;
  }
  if (segments < 1) {
    float th = acos(2 * pow(1 - 0.5f / radius, 2) - 1);
    segments = (int)ceil((2 * PI / th) / 4.0f);
    if (segments <= 0) {
      segments = 4;
    }
  }
  float stepLength = 90.0f / (float)segments;
  float x0 = rec.x + radius + 0.5f;
  float x1 = (rec.x + rec.width) - radius - 0.5f;
  float x2 = (rec.x + rec.width) - 0.5f;
  float x3 = rec.x + 0.5f;
  float y0 = rec.y + 0.5f;
  float y1 = rec.y + radius + 0.5f;
  float y2 = (rec.y + rec.height) - radius - 0.5f;
  float y3 = (rec.y + rec.height) - 0.5f;
  Vector2 points[8] = {
      {x0, y0}, {x1, y0}, {x2, y1}, {x2, y2}, {x1, y3}, {x0, y3}, {x3, y2}, {x3, y1},
  };
  Vector2 centers[4] = {{x0, y1}, {x1, y1}, {x1, y2}, {x0, y2}};
  const float angles[4] = {180.0f, 270.0f, 0.0f, 90.0f};
  rlBegin(RL_LINES);
  for (int k = 0; k < 4; k++) {
    float angle = angles[k];
    Vector2 center = centers[k];
    for (int i = 0; i < segments; i++) {
      rlColor4ub(color.r, color.g, color.b, color.a);
      rlVertex2f(center.x + cos(DEG2RAD * angle) * radius,
                 center.y + sin(DEG2RAD * angle) * radius);
      rlVertex2f(center.x + cos(DEG2RAD * (angle + stepLength)) * radius,
                 center.y + sin(DEG2RAD * (angle + stepLength)) * radius);
      angle += stepLength;
    }
  }
  for (int i = 0; i < 8; i += 2) {
    rlColor4ub(color.r, color.g, color.b, color.a);
    rlVertex2f(points[i].x, points[i].y);
    rlVertex2f(points[i + 1].x, points[i + 1].y);
  }
  rlEnd();
}

static inline void DrawRectangleRoundedLinesEx(Rectangle rec, float roundness,
                                               int segments, float thick, Color color) {
  if (roundness <= 0.0f) {
    DrawRectangleLinesEx(rec, thick, color);
    return;
  }
  if (roundness >= 1.0f) {
    roundness = 1.0f;
  }
  float roundedOutlineThick = 0.0f;
  float outerRadius = 0.0f;
  float innerRadius = 0.0f;
  if (thick >= 0.0f) {
    float radius = (rec.width > rec.height) ? (rec.height * roundness) / 2
                                            : (rec.width * roundness) / 2;
    if (radius <= 0.0f) {
      return;
    }
    outerRadius = radius;
    innerRadius = outerRadius - thick;
    if (innerRadius <= 0.0f) {
      innerRadius = 0.0f;
      roundedOutlineThick = outerRadius;
      DrawRectangleLinesEx((Rectangle){rec.x + outerRadius, rec.y + outerRadius,
                                       rec.width - outerRadius * 2.0f,
                                       rec.height - outerRadius * 2.0f},
                           thick - outerRadius, color);
    } else {
      roundedOutlineThick = thick;
    }
    if (segments < 1) {
      float th = acos(2 * pow(1 - 0.5f / outerRadius, 2) - 1);
      segments = (int)ceil((2 * PI / th) / 4.0f);
      if (segments <= 0) {
        segments = 4;
      }
    }
  } else {
    float radius = (rec.width > rec.height) ? (rec.height * roundness) / 2
                                            : (rec.width * roundness) / 2;
    if (radius <= 0.0f) {
      return;
    }
    rec.x += thick;
    rec.y += thick;
    rec.width -= thick * 2.0f;
    rec.height -= thick * 2.0f;
    innerRadius = radius;
    outerRadius = innerRadius - thick;
    roundedOutlineThick = -thick;
    if (segments < 1) {
      float th = acos(2 * pow(1 - 0.5f / innerRadius, 2) - 1);
      segments = (int)ceil((2 * PI / th) / 4.0f);
      if (segments <= 0) {
        segments = 4;
      }
    }
  }
  float stepLength = 90.0f / (float)segments;
  float x0 = rec.x + outerRadius;
  float x1 = (rec.x + rec.width) - outerRadius;
  float x2 = rec.x + rec.width;
  float x3 = rec.x;
  float x4 = (rec.x + rec.width) - roundedOutlineThick;
  float x5 = rec.x + roundedOutlineThick;
  float y0 = rec.y;
  float y1 = rec.y + outerRadius;
  float y2 = (rec.y + rec.height) - outerRadius;
  float y3 = rec.y + rec.height;
  float y4 = rec.y + roundedOutlineThick;
  float y5 = (rec.y + rec.height) - roundedOutlineThick;
  Vector2 points[16] = {{x0, y0}, {x1, y0}, {x2, y1}, {x2, y2}, {x1, y3}, {x0, y3},
                        {x3, y2}, {x3, y1}, {x0, y4}, {x1, y4}, {x4, y1}, {x4, y2},
                        {x1, y5}, {x0, y5}, {x5, y2}, {x5, y1}};
  Vector2 centers[4] = {{x0, y1}, {x1, y1}, {x1, y2}, {x0, y2}};
  const float angles[4] = {180.0f, 270.0f, 0.0f, 90.0f};
  rlSetTexture(GetShapesTexture().id);
  Rectangle shapeRect = GetShapesTextureRectangle();
  rlBegin(RL_QUADS);
  for (int k = 0; k < 4; k++) {
    float angle = angles[k];
    Vector2 center = centers[k];
    for (int i = 0; i < segments; i++) {
      rlColor4ub(color.r, color.g, color.b, color.a);
      rlTexCoord2f(shapeRect.x / texShapes.width, shapeRect.y / texShapes.height);
      rlVertex2f(center.x + cos(DEG2RAD * angle) * innerRadius,
                 center.y + sin(DEG2RAD * angle) * innerRadius);
      rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
                   shapeRect.y / texShapes.height);
      rlVertex2f(center.x + cos(DEG2RAD * (angle + stepLength)) * innerRadius,
                 center.y + sin(DEG2RAD * (angle + stepLength)) * innerRadius);
      rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
                   (shapeRect.y + shapeRect.height) / texShapes.height);
      rlVertex2f(center.x + cos(DEG2RAD * (angle + stepLength)) * outerRadius,
                 center.y + sin(DEG2RAD * (angle + stepLength)) * outerRadius);
      rlTexCoord2f(shapeRect.x / texShapes.width,
                   (shapeRect.y + shapeRect.height) / texShapes.height);
      rlVertex2f(center.x + cos(DEG2RAD * angle) * outerRadius,
                 center.y + sin(DEG2RAD * angle) * outerRadius);
      angle += stepLength;
    }
  }
  rlColor4ub(color.r, color.g, color.b, color.a);
  rlTexCoord2f(shapeRect.x / texShapes.width, shapeRect.y / texShapes.height);
  rlVertex2f(points[0].x, points[0].y);
  rlTexCoord2f(shapeRect.x / texShapes.width,
               (shapeRect.y + shapeRect.height) / texShapes.height);
  rlVertex2f(points[8].x, points[8].y);
  rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
               (shapeRect.y + shapeRect.height) / texShapes.height);
  rlVertex2f(points[9].x, points[9].y);
  rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
               shapeRect.y / texShapes.height);
  rlVertex2f(points[1].x, points[1].y);
  rlColor4ub(color.r, color.g, color.b, color.a);
  rlTexCoord2f(shapeRect.x / texShapes.width, shapeRect.y / texShapes.height);
  rlVertex2f(points[2].x, points[2].y);
  rlTexCoord2f(shapeRect.x / texShapes.width,
               (shapeRect.y + shapeRect.height) / texShapes.height);
  rlVertex2f(points[10].x, points[10].y);
  rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
               (shapeRect.y + shapeRect.height) / texShapes.height);
  rlVertex2f(points[11].x, points[11].y);
  rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
               shapeRect.y / texShapes.height);
  rlVertex2f(points[3].x, points[3].y);
  rlColor4ub(color.r, color.g, color.b, color.a);
  rlTexCoord2f(shapeRect.x / texShapes.width, shapeRect.y / texShapes.height);
  rlVertex2f(points[13].x, points[13].y);
  rlTexCoord2f(shapeRect.x / texShapes.width,
               (shapeRect.y + shapeRect.height) / texShapes.height);
  rlVertex2f(points[5].x, points[5].y);
  rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
               (shapeRect.y + shapeRect.height) / texShapes.height);
  rlVertex2f(points[4].x, points[4].y);
  rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
               shapeRect.y / texShapes.height);
  rlVertex2f(points[12].x, points[12].y);
  rlColor4ub(color.r, color.g, color.b, color.a);
  rlTexCoord2f(shapeRect.x / texShapes.width, shapeRect.y / texShapes.height);
  rlVertex2f(points[15].x, points[15].y);
  rlTexCoord2f(shapeRect.x / texShapes.width,
               (shapeRect.y + shapeRect.height) / texShapes.height);
  rlVertex2f(points[7].x, points[7].y);
  rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
               (shapeRect.y + shapeRect.height) / texShapes.height);
  rlVertex2f(points[6].x, points[6].y);
  rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
               shapeRect.y / texShapes.height);
  rlVertex2f(points[14].x, points[14].y);
  rlEnd();
  rlSetTexture(0);
}

static inline void DrawPoly(Vector2 center, int sides, float radius, float rotation,
                            Color color) {
  if (sides < 3) {
    sides = 3;
  }
  float centralAngle = rotation * DEG2RAD;
  float angleStep = 360.0f / (float)sides * DEG2RAD;
  rlSetTexture(GetShapesTexture().id);
  Rectangle shapeRect = GetShapesTextureRectangle();
  rlBegin(RL_QUADS);
  for (int i = 0; i < sides; i++) {
    rlColor4ub(color.r, color.g, color.b, color.a);
    float nextAngle = centralAngle + angleStep;
    rlTexCoord2f(shapeRect.x / texShapes.width, shapeRect.y / texShapes.height);
    rlVertex2f(center.x, center.y);
    rlTexCoord2f(shapeRect.x / texShapes.width,
                 (shapeRect.y + shapeRect.height) / texShapes.height);
    rlVertex2f(center.x + cos(centralAngle) * radius,
               center.y + sin(centralAngle) * radius);
    rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
                 shapeRect.y / texShapes.height);
    rlVertex2f(center.x + cos(nextAngle) * radius, center.y + sin(nextAngle) * radius);
    rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
                 (shapeRect.y + shapeRect.height) / texShapes.height);
    rlVertex2f(center.x + cos(centralAngle) * radius,
               center.y + sin(centralAngle) * radius);
    centralAngle = nextAngle;
  }
  rlEnd();
  rlSetTexture(0);
}

static inline void DrawPolyLines(Vector2 center, int sides, float radius,
                                 float rotation, Color color) {
  if (sides < 3) {
    sides = 3;
  }
  float centralAngle = rotation * DEG2RAD;
  float angleStep = 360.0f / (float)sides * DEG2RAD;
  rlBegin(RL_LINES);
  for (int i = 0; i < sides; i++) {
    rlColor4ub(color.r, color.g, color.b, color.a);
    rlVertex2f(center.x + cos(centralAngle) * radius,
               center.y + sin(centralAngle) * radius);
    rlVertex2f(center.x + cos(centralAngle + angleStep) * radius,
               center.y + sin(centralAngle + angleStep) * radius);
    centralAngle += angleStep;
  }
  rlEnd();
}

static inline void DrawPolyLinesEx(Vector2 center, int sides, float radius,
                                   float rotation, float thick, Color color) {
  if (sides < 3) {
    sides = 3;
  }
  float centralAngle = rotation * DEG2RAD;
  float exteriorAngle = 360.0f / (float)sides * DEG2RAD;
  float apothem = radius * cos(DEG2RAD * 180.0f / (float)sides);
  float outerRadius = 0.0f;
  float innerRadius = 0.0f;
  if (thick >= 0.0f) {
    outerRadius = radius;
    innerRadius = fmax(0.0f, radius - thick * (radius / apothem));
  } else {
    thick *= -1.0f;
    outerRadius = radius + thick * (radius / apothem);
    innerRadius = radius;
  }
  rlSetTexture(GetShapesTexture().id);
  Rectangle shapeRect = GetShapesTextureRectangle();
  rlBegin(RL_QUADS);
  for (int i = 0; i < sides; i++) {
    rlColor4ub(color.r, color.g, color.b, color.a);
    float nextAngle = centralAngle + exteriorAngle;
    rlTexCoord2f(shapeRect.x / texShapes.width,
                 (shapeRect.y + shapeRect.height) / texShapes.height);
    rlVertex2f(center.x + cos(centralAngle) * outerRadius,
               center.y + sin(centralAngle) * outerRadius);
    rlTexCoord2f(shapeRect.x / texShapes.width, shapeRect.y / texShapes.height);
    rlVertex2f(center.x + cos(centralAngle) * innerRadius,
               center.y + sin(centralAngle) * innerRadius);
    rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
                 (shapeRect.y + shapeRect.height) / texShapes.height);
    rlVertex2f(center.x + cos(nextAngle) * innerRadius,
               center.y + sin(nextAngle) * innerRadius);
    rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
                 shapeRect.y / texShapes.height);
    rlVertex2f(center.x + cos(nextAngle) * outerRadius,
               center.y + sin(nextAngle) * outerRadius);
    centralAngle = nextAngle;
  }
  rlEnd();
  rlSetTexture(0);
}

static inline void DrawCircle(int centerX, int centerY, float radius, Color color) {
  DrawCircleV((Vector2){(float)centerX, (float)centerY}, radius, color);
}

static inline void DrawCircleV(Vector2 center, float radius, Color color) {
  DrawCircleSector(center, radius, 0, 360, 36, color);
}

static inline void DrawCircleGradient(Vector2 center, float radius, Color inner,
                                      Color outer) {
  rlBegin(RL_TRIANGLES);
  for (int i = 0; i < 360; i += 10) {
    rlColor4ub(inner.r, inner.g, inner.b, inner.a);
    rlVertex2f(center.x, center.y);
    rlColor4ub(outer.r, outer.g, outer.b, outer.a);
    rlVertex2f(center.x + cos(DEG2RAD * (i + 10)) * radius,
               center.y + sin(DEG2RAD * (i + 10)) * radius);
    rlColor4ub(outer.r, outer.g, outer.b, outer.a);
    rlVertex2f(center.x + cos(DEG2RAD * i) * radius,
               center.y + sin(DEG2RAD * i) * radius);
  }
  rlEnd();
}

static inline void DrawCircleSector(Vector2 center, float radius, float startAngle,
                                    float endAngle, int segments, Color color) {
  if (startAngle == endAngle) {
    return;
  }
  if (radius <= 0.0f) {
    return;
  }
  if (endAngle < startAngle) {
    float tmp = startAngle;
    startAngle = endAngle;
    endAngle = tmp;
  }
  if (endAngle - startAngle >= 360.0f) {
    endAngle = startAngle + 360.0f;
  }
  int minSegments = (int)ceil((endAngle - startAngle) / 90);
  if (segments < minSegments) {
    float th = acos(2 * pow(1 - 0.5f / radius, 2) - 1);
    segments = (int)ceil((endAngle - startAngle) * (2 * PI / th) / 360.0f);
    if (segments <= 0) {
      segments = minSegments;
    }
  }
  float stepLength = (endAngle - startAngle) / (float)segments;
  float angle = startAngle;
  rlSetTexture(GetShapesTexture().id);
  Rectangle shapeRect = GetShapesTextureRectangle();
  rlBegin(RL_QUADS);
  for (int i = 0; i < segments / 2; i++) {
    rlColor4ub(color.r, color.g, color.b, color.a);
    rlTexCoord2f(shapeRect.x / texShapes.width, shapeRect.y / texShapes.height);
    rlVertex2f(center.x, center.y);
    rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
                 shapeRect.y / texShapes.height);
    rlVertex2f(center.x + cos(DEG2RAD * (angle + stepLength * 2.0f)) * radius,
               center.y + sin(DEG2RAD * (angle + stepLength * 2.0f)) * radius);
    rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
                 (shapeRect.y + shapeRect.height) / texShapes.height);
    rlVertex2f(center.x + cos(DEG2RAD * (angle + stepLength)) * radius,
               center.y + sin(DEG2RAD * (angle + stepLength)) * radius);
    rlTexCoord2f(shapeRect.x / texShapes.width,
                 (shapeRect.y + shapeRect.height) / texShapes.height);
    rlVertex2f(center.x + cos(DEG2RAD * angle) * radius,
               center.y + sin(DEG2RAD * angle) * radius);
    angle += (stepLength * 2.0f);
  }
  if ((((unsigned int)segments) % 2) == 1) {
    rlColor4ub(color.r, color.g, color.b, color.a);
    rlTexCoord2f(shapeRect.x / texShapes.width, shapeRect.y / texShapes.height);
    rlVertex2f(center.x, center.y);
    rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
                 (shapeRect.y + shapeRect.height) / texShapes.height);
    rlVertex2f(center.x + cos(DEG2RAD * (angle + stepLength)) * radius,
               center.y + sin(DEG2RAD * (angle + stepLength)) * radius);
    rlTexCoord2f(shapeRect.x / texShapes.width,
                 (shapeRect.y + shapeRect.height) / texShapes.height);
    rlVertex2f(center.x + cos(DEG2RAD * angle) * radius,
               center.y + sin(DEG2RAD * angle) * radius);
    rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
                 shapeRect.y / texShapes.height);
    rlVertex2f(center.x, center.y);
  }
  rlEnd();
  rlSetTexture(0);
}

static inline void DrawCircleSectorLines(Vector2 center, float radius, float startAngle,
                                         float endAngle, int segments, Color color) {
  if (startAngle == endAngle) {
    return;
  }
  if (radius <= 0.0f) {
    return;
  }
  if (endAngle < startAngle) {
    float tmp = startAngle;
    startAngle = endAngle;
    endAngle = tmp;
  }
  bool showCapLines = true;
  if (endAngle - startAngle >= 360.0f) {
    showCapLines = false;
    endAngle = startAngle + 360.0f;
  }
  int minSegments = (int)ceil((endAngle - startAngle) / 90);
  if (segments < minSegments) {
    float th = acos(2 * pow(1 - 0.5f / radius, 2) - 1);
    segments = (int)ceil((endAngle - startAngle) * (2 * PI / th) / 360.0f);
    if (segments <= 0) {
      segments = minSegments;
    }
  }
  float stepLength = (endAngle - startAngle) / (float)segments;
  float angle = startAngle;
  rlBegin(RL_LINES);
  if (showCapLines) {
    rlColor4ub(color.r, color.g, color.b, color.a);
    rlVertex2f(center.x, center.y);
    rlVertex2f(center.x + cos(DEG2RAD * angle) * radius,
               center.y + sin(DEG2RAD * angle) * radius);
  }
  for (int i = 0; i < segments; i++) {
    rlColor4ub(color.r, color.g, color.b, color.a);
    rlVertex2f(center.x + cos(DEG2RAD * angle) * radius,
               center.y + sin(DEG2RAD * angle) * radius);
    rlVertex2f(center.x + cos(DEG2RAD * (angle + stepLength)) * radius,
               center.y + sin(DEG2RAD * (angle + stepLength)) * radius);
    angle += stepLength;
  }
  if (showCapLines) {
    rlColor4ub(color.r, color.g, color.b, color.a);
    rlVertex2f(center.x, center.y);
    rlVertex2f(center.x + cos(DEG2RAD * angle) * radius,
               center.y + sin(DEG2RAD * angle) * radius);
  }
  rlEnd();
}

static inline void DrawCircleSectorLinesEx(Vector2 center, float radius,
                                           float startAngle, float endAngle,
                                           int segments, float thick, Color color) {
  if (startAngle == endAngle) {
    return;
  }
  if (radius <= 0.0f) {
    return;
  }
  if (endAngle < startAngle) {
    float tmp = startAngle;
    startAngle = endAngle;
    endAngle = tmp;
  }
  bool showCapLines = true;
  if (endAngle - startAngle >= 360.0f) {
    showCapLines = thick >= 0.0f;
    endAngle = startAngle + 360.0f;
  }
  int minSegments = (int)ceil((endAngle - startAngle) / 90);
  if (segments < minSegments) {
    float th = acos(2 * pow(1 - 0.5f / radius, 2) - 1);
    segments = (int)ceil((endAngle - startAngle) * (2 * PI / th) / 360.0f);
    if (segments <= 0) {
      segments = minSegments;
    }
  }
  float stepLength = (endAngle - startAngle) / (float)segments;
  float angle = startAngle;
  float apothem =
      radius * cos(DEG2RAD * ((endAngle - startAngle) / 2.0f) / (float)segments);
  float radiusThick = thick * (radius / apothem);
  float outerRadius = radius;
  float innerRadius = radius - radiusThick;
  if (thick >= 0.0f) {
    if (thick >= innerRadius) {
      DrawCircleSector(center, radius, startAngle, endAngle, segments, color);
      return;
    }
  } else {
    float tmp = outerRadius;
    outerRadius = innerRadius;
    innerRadius = tmp;
  }
  Vector2 c0 = {0};
  Vector2 c1 = {0};
  Vector2 c2 = {0};
  Vector2 c3 = {0};
  Vector2 c4 = {0};
  Vector2 c5 = {0};
  int stepsBeforeC1 = 0;
  bool s1OutsideOfCircle = false;
  int stepsBeforeC0 = 0;
  if (showCapLines) {
    if (thick >= 0.0f) {
      c2 = (Vector2){center.x + cos(DEG2RAD * startAngle) * innerRadius,
                     center.y + sin(DEG2RAD * startAngle) * innerRadius};
      c5 = (Vector2){center.x + cos(DEG2RAD * endAngle) * innerRadius,
                     center.y + sin(DEG2RAD * endAngle) * innerRadius};
      float c1Angle = RAD2DEG * asin(thick / innerRadius);
      if (c1Angle / stepLength >= (float)segments) {
        DrawCircleSector(center, radius, startAngle, endAngle, segments, color);
        return;
      }
      stepsBeforeC1 = (int)(c1Angle / stepLength);
      float vertexAngleBeforeC1 = stepLength * (float)stepsBeforeC1;
      float vertexAngleAfterC1 = stepLength * ((float)(stepsBeforeC1 + 1));
      Vector2 p1 = {cos(DEG2RAD * vertexAngleBeforeC1) * innerRadius,
                    sin(DEG2RAD * vertexAngleBeforeC1) * innerRadius};
      Vector2 p2 = {cos(DEG2RAD * vertexAngleAfterC1) * innerRadius,
                    sin(DEG2RAD * vertexAngleAfterC1) * innerRadius};
      float t = (p1.y - thick) / (p1.y - p2.y);
      Vector2 vertexBeforeCap1Vertex = {
          center.x + cos(DEG2RAD * (startAngle + vertexAngleBeforeC1)) * innerRadius,
          center.y + sin(DEG2RAD * (startAngle + vertexAngleBeforeC1)) * innerRadius};
      Vector2 vertexAfterCap1Vertex = {
          center.x + cos(DEG2RAD * (startAngle + vertexAngleAfterC1)) * innerRadius,
          center.y + sin(DEG2RAD * (startAngle + vertexAngleAfterC1)) * innerRadius};
      c1.x = vertexBeforeCap1Vertex.x +
             (vertexAfterCap1Vertex.x - vertexBeforeCap1Vertex.x) * t;
      c1.y = vertexBeforeCap1Vertex.y +
             (vertexAfterCap1Vertex.y - vertexBeforeCap1Vertex.y) * t;
      Vector2 vertexBeforeCap2Vertex = {
          center.x + cos(DEG2RAD * (endAngle - vertexAngleBeforeC1)) * innerRadius,
          center.y + sin(DEG2RAD * (endAngle - vertexAngleBeforeC1)) * innerRadius};
      Vector2 vertexAfterCap2Vertex = {
          center.x + cos(DEG2RAD * (endAngle - vertexAngleAfterC1)) * innerRadius,
          center.y + sin(DEG2RAD * (endAngle - vertexAngleAfterC1)) * innerRadius};
      c4.x = vertexBeforeCap2Vertex.x +
             (vertexAfterCap2Vertex.x - vertexBeforeCap2Vertex.x) * t;
      c4.y = vertexBeforeCap2Vertex.y +
             (vertexAfterCap2Vertex.y - vertexBeforeCap2Vertex.y) * t;
      float innerAngleBetweenCapEnds =
          ((endAngle - 90.0f) - (startAngle + 90.0f)) / 2.0f;
      float s1Length = thick / cos(DEG2RAD * innerAngleBetweenCapEnds);
      if ((innerAngleBetweenCapEnds < 90.0f) && (s1Length <= innerRadius)) {
        float betweenStartAndEndAngle = (endAngle + startAngle) / 2.0f;
        c0 = (Vector2){center.x + cos(DEG2RAD * betweenStartAndEndAngle) * s1Length,
                       center.y + sin(DEG2RAD * betweenStartAndEndAngle) * s1Length};
        c3 = c0;
        p1 = (Vector2){c1.x - center.x, c1.y - center.y};
        p2 = (Vector2){c0.x - center.x, c0.y - center.y};
        float dot = p1.x * p2.x + p1.y * p2.y;
        float det = p1.x * p2.y - p1.y * p2.x;
        float c1ToS1Angle = atan2(det, dot);
        if (c1ToS1Angle < 0.0f) {
          DrawCircleSector(center, radius, startAngle, endAngle, segments, color);
          return;
        }
      } else {
        if (endAngle - startAngle <= 180.0f) {
          DrawCircleSector(center, radius, startAngle, endAngle, segments, color);
          return;
        }
        s1OutsideOfCircle = true;
        stepsBeforeC0 =
            (int)((180.0f + RAD2DEG * asin(thick / -innerRadius)) / stepLength);
        float vertexAngleBeforeC0 = stepLength * (float)stepsBeforeC0;
        float vertexAngleAfterC0 = stepLength * ((float)(stepsBeforeC0 + 1));
        p1 = (Vector2){cos(DEG2RAD * vertexAngleBeforeC0) * innerRadius,
                       sin(DEG2RAD * vertexAngleBeforeC0) * innerRadius};
        p2 = (Vector2){cos(DEG2RAD * vertexAngleAfterC0) * innerRadius,
                       sin(DEG2RAD * vertexAngleAfterC0) * innerRadius};
        t = (p1.y - thick) / (p1.y - p2.y);
        vertexBeforeCap1Vertex = (Vector2){
            center.x + cos(DEG2RAD * (startAngle + vertexAngleBeforeC0)) * innerRadius,
            center.y + sin(DEG2RAD * (startAngle + vertexAngleBeforeC0)) * innerRadius};
        vertexAfterCap1Vertex = (Vector2){
            center.x + cos(DEG2RAD * (startAngle + vertexAngleAfterC0)) * innerRadius,
            center.y + sin(DEG2RAD * (startAngle + vertexAngleAfterC0)) * innerRadius};
        c0.x = vertexBeforeCap1Vertex.x +
               (vertexAfterCap1Vertex.x - vertexBeforeCap1Vertex.x) * t;
        c0.y = vertexBeforeCap1Vertex.y +
               (vertexAfterCap1Vertex.y - vertexBeforeCap1Vertex.y) * t;
        vertexBeforeCap2Vertex = (Vector2){
            center.x + cos(DEG2RAD * (endAngle - vertexAngleBeforeC0)) * innerRadius,
            center.y + sin(DEG2RAD * (endAngle - vertexAngleBeforeC0)) * innerRadius};
        vertexAfterCap2Vertex = (Vector2){
            center.x + cos(DEG2RAD * (endAngle - vertexAngleAfterC0)) * innerRadius,
            center.y + sin(DEG2RAD * (endAngle - vertexAngleAfterC0)) * innerRadius};
        c3.x = vertexBeforeCap2Vertex.x +
               (vertexAfterCap2Vertex.x - vertexBeforeCap2Vertex.x) * t;
        c3.y = vertexBeforeCap2Vertex.y +
               (vertexAfterCap2Vertex.y - vertexBeforeCap2Vertex.y) * t;
      }
    } else {
      float outerAngleBetweenCapEnds =
          ((endAngle + 90.0f) - (startAngle - 90.0f)) / 2.0f;
      float s1Length = thick / cos(DEG2RAD * outerAngleBetweenCapEnds);
      float betweenStartAndEndAngle = 180.0f + (endAngle + startAngle) / 2.0f;
      c0 = (Vector2){center.x + cos(DEG2RAD * betweenStartAndEndAngle) * s1Length,
                     center.y + sin(DEG2RAD * betweenStartAndEndAngle) * s1Length};
      c3 = c0;
      c2 = (Vector2){center.x + cos(DEG2RAD * startAngle) * outerRadius,
                     center.y + sin(DEG2RAD * startAngle) * outerRadius};
      c5 = (Vector2){center.x + cos(DEG2RAD * endAngle) * outerRadius,
                     center.y + sin(DEG2RAD * endAngle) * outerRadius};
      Vector2 c0Translated = {c0.x - center.x, c0.y - center.y};
      Vector2 circleVertex1 = {c2.x - center.x, c2.y - center.y};
      Vector2 circleVertex2 = {cos(DEG2RAD * (startAngle + stepLength)) * outerRadius,
                               sin(DEG2RAD * (startAngle + stepLength)) * outerRadius};
      float tempX = c0Translated.x;
      c0Translated.x = cos(-DEG2RAD * startAngle) * tempX -
                       sin(-DEG2RAD * startAngle) * c0Translated.y;
      c0Translated.y = sin(-DEG2RAD * startAngle) * tempX +
                       cos(-DEG2RAD * startAngle) * c0Translated.y;
      tempX = circleVertex1.x;
      circleVertex1.x = cos(-DEG2RAD * startAngle) * tempX -
                        sin(-DEG2RAD * startAngle) * circleVertex1.y;
      circleVertex1.y = sin(-DEG2RAD * startAngle) * tempX +
                        cos(-DEG2RAD * startAngle) * circleVertex1.y;
      tempX = circleVertex2.x;
      circleVertex2.x = cos(-DEG2RAD * startAngle) * tempX -
                        sin(-DEG2RAD * startAngle) * circleVertex2.y;
      circleVertex2.y = sin(-DEG2RAD * startAngle) * tempX +
                        cos(-DEG2RAD * startAngle) * circleVertex2.y;
      float rise = circleVertex1.y - circleVertex2.y;
      float run = circleVertex1.x - circleVertex2.x;
      float c1Rise = c0Translated.y - circleVertex1.y;
      float c1Run = (c1Rise / rise) * run;
      float c1DistanceFromC0 = (circleVertex1.x + c1Run) - c0Translated.x;
      c1 = (Vector2){c0.x + cos(DEG2RAD * startAngle) * c1DistanceFromC0,
                     c0.y + sin(DEG2RAD * startAngle) * c1DistanceFromC0};
      c4 = (Vector2){c0.x + cos(DEG2RAD * endAngle) * c1DistanceFromC0,
                     c0.y + sin(DEG2RAD * endAngle) * c1DistanceFromC0};
      if (c1DistanceFromC0 < 0.0f) {
        Vector2 circleVertex3 = {c5.x - center.x, c5.y - center.y};
        Vector2 circleVertex4 = {cos(DEG2RAD * (endAngle - stepLength)) * outerRadius,
                                 sin(DEG2RAD * (endAngle - stepLength)) * outerRadius};
        tempX = circleVertex3.x;
        circleVertex3.x = cos(-DEG2RAD * startAngle) * tempX -
                          sin(-DEG2RAD * startAngle) * circleVertex3.y;
        circleVertex3.y = sin(-DEG2RAD * startAngle) * tempX +
                          cos(-DEG2RAD * startAngle) * circleVertex3.y;
        tempX = circleVertex4.x;
        circleVertex4.x = cos(-DEG2RAD * startAngle) * tempX -
                          sin(-DEG2RAD * startAngle) * circleVertex4.y;
        circleVertex4.y = sin(-DEG2RAD * startAngle) * tempX +
                          cos(-DEG2RAD * startAngle) * circleVertex4.y;
        Vector2 c1Translated = {c0Translated.x + c1DistanceFromC0, c0Translated.y};
        circleVertex1.x -= circleVertex2.x;
        circleVertex1.y -= circleVertex2.y;
        circleVertex3.x -= circleVertex2.x;
        circleVertex3.y -= circleVertex2.y;
        circleVertex4.x -= circleVertex2.x;
        circleVertex4.y -= circleVertex2.y;
        c1Translated.x -= circleVertex2.x;
        c1Translated.y -= circleVertex2.y;
        float theta = atan2(circleVertex1.y, circleVertex1.x);
        tempX = circleVertex1.x;
        circleVertex1.x = cos(-theta) * tempX - sin(-theta) * circleVertex1.y;
        circleVertex1.y = sin(-theta) * tempX + cos(-theta) * circleVertex1.y;
        tempX = circleVertex3.x;
        circleVertex3.x = cos(-theta) * tempX - sin(-theta) * circleVertex3.y;
        circleVertex3.y = sin(-theta) * tempX + cos(-theta) * circleVertex3.y;
        tempX = circleVertex4.x;
        circleVertex4.x = cos(-theta) * tempX - sin(-theta) * circleVertex4.y;
        circleVertex4.y = sin(-theta) * tempX + cos(-theta) * circleVertex4.y;
        tempX = c1Translated.x;
        c1Translated.x = cos(-theta) * tempX - sin(-theta) * c1Translated.y;
        c1Translated.y = sin(-theta) * tempX + cos(-theta) * c1Translated.y;
        rise = circleVertex3.y - circleVertex4.y;
        run = circleVertex3.x - circleVertex4.x;
        float targetRise = -circleVertex3.y;
        float targetX = circleVertex3.x + (targetRise / rise) * run;
        float t = (c1Translated.x - targetX) / (c1Translated.x - circleVertex1.x);
        c1 = (Vector2){c1.x + (c2.x - c1.x) * t, c1.y + (c2.y - c1.y) * t};
        c4 = c1;
        c0 = c1;
        c3 = c1;
      }
      Vector2 temp = c0;
      c0 = c2;
      c2 = temp;
      temp = c3;
      c3 = c5;
      c5 = temp;
    }
  }
  rlSetTexture(GetShapesTexture().id);
  Rectangle shapeRect = GetShapesTextureRectangle();
  rlBegin(RL_QUADS);
  rlColor4ub(color.r, color.g, color.b, color.a);
  for (int i = 0; i < segments; i++) {
    rlTexCoord2f(shapeRect.x / texShapes.width,
                 (shapeRect.y + shapeRect.height) / texShapes.height);
    rlVertex2f(center.x + cos(DEG2RAD * angle) * outerRadius,
               center.y + sin(DEG2RAD * angle) * outerRadius);
    rlTexCoord2f(shapeRect.x / texShapes.width, shapeRect.y / texShapes.height);
    rlVertex2f(center.x + cos(DEG2RAD * angle) * innerRadius,
               center.y + sin(DEG2RAD * angle) * innerRadius);
    rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
                 shapeRect.y / texShapes.height);
    rlVertex2f(center.x + cos(DEG2RAD * (angle + stepLength)) * innerRadius,
               center.y + sin(DEG2RAD * (angle + stepLength)) * innerRadius);
    rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
                 (shapeRect.y + shapeRect.height) / texShapes.height);
    rlVertex2f(center.x + cos(DEG2RAD * (angle + stepLength)) * outerRadius,
               center.y + sin(DEG2RAD * (angle + stepLength)) * outerRadius);
    angle += stepLength;
  }
  if (showCapLines) {
    rlTexCoord2f(shapeRect.x / texShapes.width,
                 (shapeRect.y + shapeRect.height) / texShapes.height);
    rlVertex2f(center.x, center.y);
    rlTexCoord2f(shapeRect.x / texShapes.width, shapeRect.y / texShapes.height);
    rlVertex2f(c0.x, c0.y);
    rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
                 shapeRect.y / texShapes.height);
    rlVertex2f(c1.x, c1.y);
    rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
                 (shapeRect.y + shapeRect.height) / texShapes.height);
    rlVertex2f(c2.x, c2.y);
    rlTexCoord2f(shapeRect.x / texShapes.width,
                 (shapeRect.y + shapeRect.height) / texShapes.height);
    rlVertex2f(center.x, center.y);
    rlTexCoord2f(shapeRect.x / texShapes.width, shapeRect.y / texShapes.height);
    rlVertex2f(c5.x, c5.y);
    rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
                 shapeRect.y / texShapes.height);
    rlVertex2f(c4.x, c4.y);
    rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
                 (shapeRect.y + shapeRect.height) / texShapes.height);
    rlVertex2f(c3.x, c3.y);
    if (thick >= 0.0f) {
      if (stepsBeforeC1 > 0) {
        angle = 0;
        for (int i = 0; i < stepsBeforeC1 / 2; i++) {
          rlTexCoord2f(shapeRect.x / texShapes.width,
                       (shapeRect.y + shapeRect.height) / texShapes.height);
          rlVertex2f(c1.x, c1.y);
          rlTexCoord2f(shapeRect.x / texShapes.width, shapeRect.y / texShapes.height);
          rlVertex2f(
              center.x + cos(DEG2RAD * (startAngle + (angle + stepLength * 2.0f))) *
                             innerRadius,
              center.y + sin(DEG2RAD * (startAngle + (angle + stepLength * 2.0f))) *
                             innerRadius);
          rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
                       shapeRect.y / texShapes.height);
          rlVertex2f(center.x + cos(DEG2RAD * (startAngle + (angle + stepLength))) *
                                    innerRadius,
                     center.y + sin(DEG2RAD * (startAngle + (angle + stepLength))) *
                                    innerRadius);
          rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
                       (shapeRect.y + shapeRect.height) / texShapes.height);
          rlVertex2f(center.x + cos(DEG2RAD * (startAngle + angle)) * innerRadius,
                     center.y + sin(DEG2RAD * (startAngle + angle)) * innerRadius);
          rlTexCoord2f(shapeRect.x / texShapes.width,
                       (shapeRect.y + shapeRect.height) / texShapes.height);
          rlVertex2f(c4.x, c4.y);
          rlTexCoord2f(shapeRect.x / texShapes.width, shapeRect.y / texShapes.height);
          rlVertex2f(center.x + cos(DEG2RAD * (endAngle - angle)) * innerRadius,
                     center.y + sin(DEG2RAD * (endAngle - angle)) * innerRadius);
          rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
                       shapeRect.y / texShapes.height);
          rlVertex2f(center.x +
                         cos(DEG2RAD * (endAngle - (angle + stepLength))) * innerRadius,
                     center.y + sin(DEG2RAD * (endAngle - (angle + stepLength))) *
                                    innerRadius);
          rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
                       (shapeRect.y + shapeRect.height) / texShapes.height);
          rlVertex2f(
              center.x +
                  cos(DEG2RAD * (endAngle - (angle + stepLength * 2.0f))) * innerRadius,
              center.y + sin(DEG2RAD * (endAngle - (angle + stepLength * 2.0f))) *
                             innerRadius);
          angle += stepLength * 2.0f;
        }
        if ((stepsBeforeC1 % 2) == 1) {
          rlTexCoord2f(shapeRect.x / texShapes.width,
                       (shapeRect.y + shapeRect.height) / texShapes.height);
          rlVertex2f(c1.x, c1.y);
          rlTexCoord2f(shapeRect.x / texShapes.width, shapeRect.y / texShapes.height);
          rlVertex2f(c1.x, c1.y);
          rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
                       shapeRect.y / texShapes.height);
          rlVertex2f(center.x + cos(DEG2RAD * (startAngle + (angle + stepLength))) *
                                    innerRadius,
                     center.y + sin(DEG2RAD * (startAngle + (angle + stepLength))) *
                                    innerRadius);
          rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
                       (shapeRect.y + shapeRect.height) / texShapes.height);
          rlVertex2f(center.x + cos(DEG2RAD * (startAngle + angle)) * innerRadius,
                     center.y + sin(DEG2RAD * (startAngle + angle)) * innerRadius);
          rlTexCoord2f(shapeRect.x / texShapes.width,
                       (shapeRect.y + shapeRect.height) / texShapes.height);
          rlVertex2f(c4.x, c4.y);
          rlTexCoord2f(shapeRect.x / texShapes.width, shapeRect.y / texShapes.height);
          rlVertex2f(c4.x, c4.y);
          rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
                       shapeRect.y / texShapes.height);
          rlVertex2f(center.x + cos(DEG2RAD * (endAngle - angle)) * innerRadius,
                     center.y + sin(DEG2RAD * (endAngle - angle)) * innerRadius);
          rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
                       (shapeRect.y + shapeRect.height) / texShapes.height);
          rlVertex2f(center.x +
                         cos(DEG2RAD * (endAngle - (angle + stepLength))) * innerRadius,
                     center.y + sin(DEG2RAD * (endAngle - (angle + stepLength))) *
                                    innerRadius);
        }
      }
      if (s1OutsideOfCircle) {
        int verticesBetweenC0andC3 = (segments - stepsBeforeC0 * 2) - 1;
        if (verticesBetweenC0andC3 == 0) {
          rlTexCoord2f(shapeRect.x / texShapes.width,
                       (shapeRect.y + shapeRect.height) / texShapes.height);
          rlVertex2f(center.x, center.y);
          rlTexCoord2f(shapeRect.x / texShapes.width, shapeRect.y / texShapes.height);
          rlVertex2f(center.x, center.y);
          rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
                       shapeRect.y / texShapes.height);
          rlVertex2f(c3.x, c3.y);
          rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
                       (shapeRect.y + shapeRect.height) / texShapes.height);
          rlVertex2f(c0.x, c0.y);
        } else {
          rlTexCoord2f(shapeRect.x / texShapes.width,
                       (shapeRect.y + shapeRect.height) / texShapes.height);
          rlVertex2f(center.x, center.y);
          rlTexCoord2f(shapeRect.x / texShapes.width, shapeRect.y / texShapes.height);
          rlVertex2f(center.x, center.y);
          rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
                       shapeRect.y / texShapes.height);
          rlVertex2f(
              center.x + cos(DEG2RAD *
                             (startAngle + stepLength * (float)(stepsBeforeC0 + 1))) *
                             innerRadius,
              center.y + sin(DEG2RAD *
                             (startAngle + stepLength * (float)(stepsBeforeC0 + 1))) *
                             innerRadius);
          rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
                       (shapeRect.y + shapeRect.height) / texShapes.height);
          rlVertex2f(c0.x, c0.y);
          rlTexCoord2f(shapeRect.x / texShapes.width,
                       (shapeRect.y + shapeRect.height) / texShapes.height);
          rlVertex2f(center.x, center.y);
          rlTexCoord2f(shapeRect.x / texShapes.width, shapeRect.y / texShapes.height);
          rlVertex2f(center.x, center.y);
          rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
                       shapeRect.y / texShapes.height);
          rlVertex2f(c3.x, c3.y);
          rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
                       (shapeRect.y + shapeRect.height) / texShapes.height);
          rlVertex2f(
              center.x +
                  cos(DEG2RAD * (endAngle - stepLength * (float)(stepsBeforeC0 + 1))) *
                      innerRadius,
              center.y +
                  sin(DEG2RAD * (endAngle - stepLength * (float)(stepsBeforeC0 + 1))) *
                      innerRadius);
          verticesBetweenC0andC3 -= 1;
          angle = startAngle + stepLength * (stepsBeforeC0 + 1);
          for (int i = 0; i < verticesBetweenC0andC3 / 2; i++) {
            rlTexCoord2f(shapeRect.x / texShapes.width,
                         (shapeRect.y + shapeRect.height) / texShapes.height);
            rlVertex2f(center.x, center.y);
            rlTexCoord2f(shapeRect.x / texShapes.width, shapeRect.y / texShapes.height);
            rlVertex2f(
                center.x + cos(DEG2RAD * (angle + stepLength * 2.0f)) * innerRadius,
                center.y + sin(DEG2RAD * (angle + stepLength * 2.0f)) * innerRadius);
            rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
                         shapeRect.y / texShapes.height);
            rlVertex2f(center.x + cos(DEG2RAD * (angle + stepLength)) * innerRadius,
                       center.y + sin(DEG2RAD * (angle + stepLength)) * innerRadius);
            rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
                         (shapeRect.y + shapeRect.height) / texShapes.height);
            rlVertex2f(center.x + cos(DEG2RAD * angle) * innerRadius,
                       center.y + sin(DEG2RAD * angle) * innerRadius);
            angle += stepLength * 2.0f;
          }
          if ((verticesBetweenC0andC3 % 2) == 1) {
            rlTexCoord2f(shapeRect.x / texShapes.width,
                         (shapeRect.y + shapeRect.height) / texShapes.height);
            rlVertex2f(center.x, center.y);
            rlTexCoord2f(shapeRect.x / texShapes.width, shapeRect.y / texShapes.height);
            rlVertex2f(center.x, center.y);
            rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
                         shapeRect.y / texShapes.height);
            rlVertex2f(center.x + cos(DEG2RAD * (angle + stepLength)) * innerRadius,
                       center.y + sin(DEG2RAD * (angle + stepLength)) * innerRadius);
            rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
                         (shapeRect.y + shapeRect.height) / texShapes.height);
            rlVertex2f(center.x + cos(DEG2RAD * angle) * innerRadius,
                       center.y + sin(DEG2RAD * angle) * innerRadius);
          }
        }
      }
    }
  }
  rlEnd();
  rlSetTexture(0);
}

static inline void DrawCircleLines(int centerX, int centerY, float radius,
                                   Color color) {
  DrawCircleLinesV((Vector2){(float)centerX, (float)centerY}, radius, color);
}

static inline void DrawCircleLinesV(Vector2 center, float radius, Color color) {
  rlBegin(RL_LINES);
  rlColor4ub(color.r, color.g, color.b, color.a);
  for (int i = 0; i < 360; i += 10) {
    rlVertex2f(center.x + cos(DEG2RAD * i) * radius,
               center.y + sin(DEG2RAD * i) * radius);
    rlVertex2f(center.x + cos(DEG2RAD * (i + 10)) * radius,
               center.y + sin(DEG2RAD * (i + 10)) * radius);
  }
  rlEnd();
}

static inline void DrawCircleLinesEx(Vector2 center, float radius, float thick,
                                     Color color) {
  DrawRing(center, radius - thick, radius, 0.0f, 360.0f, 36, color);
}

static inline void DrawEllipse(int centerX, int centerY, float radiusH, float radiusV,
                               Color color) {
  DrawEllipseV((Vector2){(float)centerX, (float)centerY}, radiusH, radiusV, color);
}

static inline void DrawEllipseV(Vector2 center, float radiusH, float radiusV,
                                Color color) {
  rlBegin(RL_TRIANGLES);
  for (int i = 0; i < 360; i += 10) {
    rlColor4ub(color.r, color.g, color.b, color.a);
    rlVertex2f(center.x, center.y);
    rlVertex2f(center.x + cos(DEG2RAD * (i + 10)) * radiusH,
               center.y + sin(DEG2RAD * (i + 10)) * radiusV);
    rlVertex2f(center.x + cos(DEG2RAD * i) * radiusH,
               center.y + sin(DEG2RAD * i) * radiusV);
  }
  rlEnd();
}

static inline void DrawEllipseLines(int centerX, int centerY, float radiusH,
                                    float radiusV, Color color) {
  DrawEllipseLinesV((Vector2){(float)centerX, (float)centerY}, radiusH, radiusV, color);
}

static inline void DrawEllipseLinesV(Vector2 center, float radiusH, float radiusV,
                                     Color color) {
  rlBegin(RL_LINES);
  for (int i = 0; i < 360; i += 10) {
    rlColor4ub(color.r, color.g, color.b, color.a);
    rlVertex2f(center.x + cos(DEG2RAD * (i + 10)) * radiusH,
               center.y + sin(DEG2RAD * (i + 10)) * radiusV);
    rlVertex2f(center.x + cos(DEG2RAD * i) * radiusH,
               center.y + sin(DEG2RAD * i) * radiusV);
  }
  rlEnd();
}

static inline void DrawEllipseLinesEx(Vector2 center, float radiusH, float radiusV,
                                      float thick, Color color) {
  float outerRadiusH = radiusH;
  float innerRadiusH = radiusH - thick;
  float outerRadiusV = radiusV;
  float innerRadiusV = radiusV - thick;
  if (thick >= 0.0f) {
    if ((innerRadiusH <= 0.0f) || (innerRadiusV <= 0.0f)) {
      DrawEllipseV(center, radiusH, radiusV, color);
      return;
    }
  } else {
    float tmp = outerRadiusH;
    outerRadiusH = innerRadiusH;
    innerRadiusH = tmp;
    tmp = outerRadiusV;
    outerRadiusV = innerRadiusV;
    innerRadiusV = tmp;
  }
  rlSetTexture(GetShapesTexture().id);
  Rectangle shapeRect = GetShapesTextureRectangle();
  rlBegin(RL_QUADS);
  rlColor4ub(color.r, color.g, color.b, color.a);
  for (int i = 0; i < 360; i += 10) {
    rlTexCoord2f(shapeRect.x / texShapes.width, shapeRect.y / texShapes.height);
    rlVertex2f(center.x + cos(DEG2RAD * i) * innerRadiusH,
               center.y + sin(DEG2RAD * i) * innerRadiusV);
    rlTexCoord2f(shapeRect.x / texShapes.width,
                 (shapeRect.y + shapeRect.height) / texShapes.height);
    rlVertex2f(center.x + cos(DEG2RAD * (i + 10)) * innerRadiusH,
               center.y + sin(DEG2RAD * (i + 10)) * innerRadiusV);
    rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
                 (shapeRect.y + shapeRect.height) / texShapes.height);
    rlVertex2f(center.x + cos(DEG2RAD * (i + 10)) * outerRadiusH,
               center.y + sin(DEG2RAD * (i + 10)) * outerRadiusV);
    rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
                 shapeRect.y / texShapes.height);
    rlVertex2f(center.x + cos(DEG2RAD * i) * outerRadiusH,
               center.y + sin(DEG2RAD * i) * outerRadiusV);
  }
  rlEnd();
  rlSetTexture(0);
}

static inline void DrawRing(Vector2 center, float innerRadius, float outerRadius,
                            float startAngle, float endAngle, int segments,
                            Color color) {
  if (startAngle == endAngle) {
    return;
  }
  if (outerRadius < innerRadius) {
    float tmp = outerRadius;
    outerRadius = innerRadius;
    innerRadius = tmp;
  }
  if (outerRadius <= 0.0f) {
    return;
  }
  if (endAngle < startAngle) {
    float tmp = startAngle;
    startAngle = endAngle;
    endAngle = tmp;
  }
  if (endAngle - startAngle >= 360.0f) {
    endAngle = startAngle + 360.0f;
  }
  int minSegments = (int)ceil((endAngle - startAngle) / 90);
  if (segments < minSegments) {
    float th = acos(2 * pow(1 - 0.5f / outerRadius, 2) - 1);
    segments = (int)ceil((endAngle - startAngle) * (2 * PI / th) / 360.0f);
    if (segments <= 0) {
      segments = minSegments;
    }
  }
  if (innerRadius <= 0.0f) {
    DrawCircleSector(center, outerRadius, startAngle, endAngle, segments, color);
    return;
  }
  float stepLength = (endAngle - startAngle) / (float)segments;
  float angle = startAngle;
  rlSetTexture(GetShapesTexture().id);
  Rectangle shapeRect = GetShapesTextureRectangle();
  rlBegin(RL_QUADS);
  for (int i = 0; i < segments; i++) {
    rlColor4ub(color.r, color.g, color.b, color.a);
    rlTexCoord2f(shapeRect.x / texShapes.width,
                 (shapeRect.y + shapeRect.height) / texShapes.height);
    rlVertex2f(center.x + cos(DEG2RAD * angle) * outerRadius,
               center.y + sin(DEG2RAD * angle) * outerRadius);
    rlTexCoord2f(shapeRect.x / texShapes.width, shapeRect.y / texShapes.height);
    rlVertex2f(center.x + cos(DEG2RAD * angle) * innerRadius,
               center.y + sin(DEG2RAD * angle) * innerRadius);
    rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
                 shapeRect.y / texShapes.height);
    rlVertex2f(center.x + cos(DEG2RAD * (angle + stepLength)) * innerRadius,
               center.y + sin(DEG2RAD * (angle + stepLength)) * innerRadius);
    rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
                 (shapeRect.y + shapeRect.height) / texShapes.height);
    rlVertex2f(center.x + cos(DEG2RAD * (angle + stepLength)) * outerRadius,
               center.y + sin(DEG2RAD * (angle + stepLength)) * outerRadius);
    angle += stepLength;
  }
  rlEnd();
  rlSetTexture(0);
}

static inline void DrawRingLines(Vector2 center, float innerRadius, float outerRadius,
                                 float startAngle, float endAngle, int segments,
                                 Color color) {
  if (startAngle == endAngle) {
    return;
  }
  if (outerRadius < innerRadius) {
    float tmp = outerRadius;
    outerRadius = innerRadius;
    innerRadius = tmp;
  }
  if (outerRadius <= 0.0f) {
    return;
  }
  if (endAngle < startAngle) {
    float tmp = startAngle;
    startAngle = endAngle;
    endAngle = tmp;
  }
  bool showCapLines = true;
  if (endAngle - startAngle >= 360.0f) {
    showCapLines = false;
    endAngle = startAngle + 360.0f;
  }
  int minSegments = (int)ceil((endAngle - startAngle) / 90);
  if (segments < minSegments) {
    float th = acos(2 * pow(1 - 0.5f / outerRadius, 2) - 1);
    segments = (int)ceil((endAngle - startAngle) * (2 * PI / th) / 360.0f);
    if (segments <= 0) {
      segments = minSegments;
    }
  }
  if (innerRadius <= 0.0f) {
    DrawCircleSectorLines(center, outerRadius, startAngle, endAngle, segments, color);
    return;
  }
  float stepLength = (endAngle - startAngle) / (float)segments;
  float angle = startAngle;
  rlBegin(RL_LINES);
  if (showCapLines) {
    rlColor4ub(color.r, color.g, color.b, color.a);
    rlVertex2f(center.x + cos(DEG2RAD * angle) * outerRadius,
               center.y + sin(DEG2RAD * angle) * outerRadius);
    rlVertex2f(center.x + cos(DEG2RAD * angle) * innerRadius,
               center.y + sin(DEG2RAD * angle) * innerRadius);
  }
  for (int i = 0; i < segments; i++) {
    rlColor4ub(color.r, color.g, color.b, color.a);
    rlVertex2f(center.x + cos(DEG2RAD * angle) * outerRadius,
               center.y + sin(DEG2RAD * angle) * outerRadius);
    rlVertex2f(center.x + cos(DEG2RAD * (angle + stepLength)) * outerRadius,
               center.y + sin(DEG2RAD * (angle + stepLength)) * outerRadius);
    rlVertex2f(center.x + cos(DEG2RAD * angle) * innerRadius,
               center.y + sin(DEG2RAD * angle) * innerRadius);
    rlVertex2f(center.x + cos(DEG2RAD * (angle + stepLength)) * innerRadius,
               center.y + sin(DEG2RAD * (angle + stepLength)) * innerRadius);
    angle += stepLength;
  }
  if (showCapLines) {
    rlColor4ub(color.r, color.g, color.b, color.a);
    rlVertex2f(center.x + cos(DEG2RAD * angle) * outerRadius,
               center.y + sin(DEG2RAD * angle) * outerRadius);
    rlVertex2f(center.x + cos(DEG2RAD * angle) * innerRadius,
               center.y + sin(DEG2RAD * angle) * innerRadius);
  }
  rlEnd();
}

static inline void DrawRingLinesEx(Vector2 center, float innerRadius, float outerRadius,
                                   float startAngle, float endAngle, int segments,
                                   float thick, Color color) {
  if (startAngle == endAngle) {
    return;
  }
  if (outerRadius < innerRadius) {
    float tmp = outerRadius;
    outerRadius = innerRadius;
    innerRadius = tmp;
  }
  if (outerRadius <= 0.0f) {
    return;
  }
  if (endAngle < startAngle) {
    float tmp = startAngle;
    startAngle = endAngle;
    endAngle = tmp;
  }
  bool showCapLines = true;
  if (endAngle - startAngle >= 360.0f) {
    showCapLines = thick >= 0.0f;
    endAngle = startAngle + 360.0f;
  }
  int minSegments = (int)ceil((endAngle - startAngle) / 90);
  if (segments < minSegments) {
    float th = acos(2 * pow(1 - 0.5f / outerRadius, 2) - 1);
    segments = (int)ceil((endAngle - startAngle) * (2 * PI / th) / 360.0f);
    if (segments <= 0) {
      segments = minSegments;
    }
  }
  float stepLength = (endAngle - startAngle) / (float)segments;
  float apothem =
      outerRadius * cos(DEG2RAD * ((endAngle - startAngle) / 2.0f) / (float)segments);
  float radiusThick = thick * (outerRadius / apothem);
  float innerOuterRadius = 0.0f;
  float outerOuterRadius = 0.0f;
  float innerInnerRadius = 0.0f;
  float outerInnerRadius = 0.0f;
  if (thick >= 0.0f) {
    innerRadius = fmax(0.0f, innerRadius);
    if (radiusThick > (outerRadius - innerRadius) / 2.0f) {
      DrawRing(center, innerRadius, outerRadius, startAngle, endAngle, segments, color);
      return;
    }
    innerInnerRadius = innerRadius;
    outerInnerRadius = innerInnerRadius + radiusThick;
    outerOuterRadius = outerRadius;
    innerOuterRadius = outerOuterRadius - radiusThick;
  } else {
    if (innerRadius <= 0.0f) {
      DrawCircleSectorLinesEx(center, outerRadius, startAngle, endAngle, segments,
                              thick, color);
      return;
    }
    outerInnerRadius = innerRadius;
    innerInnerRadius = fmax(0.0f, outerInnerRadius + radiusThick);
    innerOuterRadius = outerRadius;
    outerOuterRadius = innerOuterRadius - radiusThick;
  }
  int stepsBeforeInner = 0;
  int stepsBeforeOuter = 0;
  float tInner = 0.0f;
  float tOuter = 0.0f;
  bool innerAnglesCrossEachOther = false;
  Vector2 cap1SecondInnerVertex = {0};
  Vector2 cap1SecondOuterVertex = {0};
  Vector2 cap2SecondInnerVertex = {0};
  Vector2 cap2SecondOuterVertex = {0};
  bool capsIntersect = false;
  Vector2 capIntersectionVertex = {0};
  if (showCapLines) {
    if (thick >= 0.0f) {
      float cap1InnerAngleEnd = RAD2DEG * (thick / outerInnerRadius);
      float cap1OuterAngleEnd = RAD2DEG * (thick / innerOuterRadius);
      if (endAngle - startAngle < cap1OuterAngleEnd * 2.0f) {
        DrawRing(center, innerRadius, outerRadius, startAngle, endAngle, segments,
                 color);
        return;
      }
      if (endAngle - startAngle < cap1InnerAngleEnd * 2.0f) {
        innerAnglesCrossEachOther = true;
      }
      stepsBeforeInner = (int)(cap1InnerAngleEnd / stepLength);
      stepsBeforeOuter = (int)(cap1OuterAngleEnd / stepLength);
      Vector2 beforeInnerVertex = {
          cos(DEG2RAD * ((float)stepsBeforeInner * stepLength - cap1InnerAngleEnd)) *
              outerInnerRadius,
          sin(DEG2RAD * ((float)stepsBeforeInner * stepLength - cap1InnerAngleEnd)) *
              outerInnerRadius};
      Vector2 afterInnerVertex = {
          cos(DEG2RAD *
              ((float)(stepsBeforeInner + 1) * stepLength - cap1InnerAngleEnd)) *
              outerInnerRadius,
          sin(DEG2RAD *
              ((float)(stepsBeforeInner + 1) * stepLength - cap1InnerAngleEnd)) *
              outerInnerRadius};
      tInner = beforeInnerVertex.y / (beforeInnerVertex.y - afterInnerVertex.y);
      Vector2 beforeOuterVertex = {
          cos(DEG2RAD * ((float)stepsBeforeOuter * stepLength - cap1OuterAngleEnd)) *
              innerOuterRadius,
          sin(DEG2RAD * ((float)stepsBeforeOuter * stepLength - cap1OuterAngleEnd)) *
              innerOuterRadius};
      Vector2 afterOuterVertex = {
          cos(DEG2RAD *
              ((float)(stepsBeforeOuter + 1) * stepLength - cap1OuterAngleEnd)) *
              innerOuterRadius,
          sin(DEG2RAD *
              ((float)(stepsBeforeOuter + 1) * stepLength - cap1OuterAngleEnd)) *
              innerOuterRadius};
      tOuter = beforeOuterVertex.y / (beforeOuterVertex.y - afterOuterVertex.y);
    } else {
      Vector2 cap1O0 = {outerOuterRadius, 0.0f};
      Vector2 cap1O1 = {cos(DEG2RAD * stepLength) * outerOuterRadius,
                        sin(DEG2RAD * stepLength) * outerOuterRadius};
      float tOuter = (cap1O1.y - thick) / cap1O1.y;
      Vector2 cap1O2 = {cap1O1.x + (cap1O0.x - cap1O1.x) * tOuter, thick};
      float capLongEdgeLength = outerOuterRadius - innerInnerRadius;
      Vector2 cap1I2 = {cap1O2.x - capLongEdgeLength, thick};
      Vector2 cap2O0 = {cos(DEG2RAD * (endAngle - startAngle)) * outerOuterRadius,
                        sin(DEG2RAD * (endAngle - startAngle)) * outerOuterRadius};
      Vector2 cap2O1 = {
          cos(DEG2RAD * (endAngle - startAngle - stepLength)) * outerOuterRadius,
          sin(DEG2RAD * (endAngle - startAngle - stepLength)) * outerOuterRadius};
      Vector2 cap2O2 = {cap2O1.x + (cap2O0.x - cap2O1.x) * tOuter,
                        cap2O1.y + (cap2O0.y - cap2O1.y) * tOuter};
      Vector2 cap2I0 = {cos(DEG2RAD * (endAngle - startAngle)) * innerInnerRadius,
                        sin(DEG2RAD * (endAngle - startAngle)) * innerInnerRadius};
      Vector2 cap2I2 = {
          cap2O2.x - cos(DEG2RAD * (endAngle - startAngle)) * capLongEdgeLength,
          cap2O2.y - sin(DEG2RAD * (endAngle - startAngle)) * capLongEdgeLength};
      float tCapLongEdgeCross = -1.0f;
      if (cap2I2.y - cap2O2.y != 0.0f) {
        tCapLongEdgeCross = (cap2I2.y - thick) / (cap2I2.y - cap2O2.y);
        if ((tCapLongEdgeCross >= 0.0f) && (tCapLongEdgeCross <= 1.0f)) {
          capsIntersect = true;
        }
      }
      float rotateBy = -DEG2RAD * stepLength / 2.0f;
      float cosres = cos(rotateBy);
      float sinres = sin(rotateBy);
      cap1I2.x = cap1I2.x * cosres - cap1I2.y * sinres;
      cap1O2.x = cap1O2.x * cosres - cap1O2.y * sinres;
      cap2I0.x = cap2I0.x * cosres - cap2I0.y * sinres;
      cap2I2.x = cap2I2.x * cosres - cap2I2.y * sinres;
      cap2O0.x = cap2O0.x * cosres - cap2O0.y * sinres;
      cap2O2.x = cap2O2.x * cosres - cap2O2.y * sinres;
      float tCrossInner = -1.0f;
      if (cap2I0.x - cap2I2.x != 0.0f) {
        tCrossInner = (cap2I0.x - cap1I2.x) / (cap2I0.x - cap2I2.x);
      }
      if (innerInnerRadius <= 0.0f) {
        tCrossInner = 0.0f;
      }
      float tCrossOuter = -1.0f;
      if (cap2O0.x - cap2O2.x != 0.0f) {
        tCrossOuter = (cap2O0.x - cap1O2.x) / (cap2O0.x - cap2O2.x);
      }
      cap1O0 = (Vector2){center.x + cos(DEG2RAD * startAngle) * outerOuterRadius,
                         center.y + sin(DEG2RAD * startAngle) * outerOuterRadius};
      cap1O1 = (Vector2){
          center.x + cos(DEG2RAD * (startAngle + stepLength)) * outerOuterRadius,
          center.y + sin(DEG2RAD * (startAngle + stepLength)) * outerOuterRadius};
      cap1O2 = (Vector2){cap1O1.x + (cap1O0.x - cap1O1.x) * tOuter,
                         cap1O1.y + (cap1O0.y - cap1O1.y) * tOuter};
      cap2O0 = (Vector2){center.x + cos(DEG2RAD * endAngle) * outerOuterRadius,
                         center.y + sin(DEG2RAD * endAngle) * outerOuterRadius};
      cap2O1 = (Vector2){
          center.x + cos(DEG2RAD * (endAngle - stepLength)) * outerOuterRadius,
          center.y + sin(DEG2RAD * (endAngle - stepLength)) * outerOuterRadius};
      cap2O2 = (Vector2){cap2O1.x + (cap2O0.x - cap2O1.x) * tOuter,
                         cap2O1.y + (cap2O0.y - cap2O1.y) * tOuter};
      cap1I2 = (Vector2){cap1O2.x - cos(DEG2RAD * startAngle) * capLongEdgeLength,
                         cap1O2.y - sin(DEG2RAD * startAngle) * capLongEdgeLength};
      cap2I0 = (Vector2){center.x + cos(DEG2RAD * endAngle) * innerInnerRadius,
                         center.y + sin(DEG2RAD * endAngle) * innerInnerRadius};
      cap2I2 = (Vector2){cap2O2.x - cos(DEG2RAD * endAngle) * capLongEdgeLength,
                         cap2O2.y - sin(DEG2RAD * endAngle) * capLongEdgeLength};
      if (capsIntersect) {
        capIntersectionVertex =
            (Vector2){cap2I2.x + (cap2O2.x - cap2I2.x) * tCapLongEdgeCross,
                      cap2I2.y + (cap2O2.y - cap2I2.y) * tCapLongEdgeCross};
        cap2I2 = (Vector2){cap2I0.x + (cap2I2.x - cap2I0.x) * tCrossInner,
                           cap2I0.y + (cap2I2.y - cap2I0.y) * tCrossInner};
        cap1I2 = cap2I2;
      } else if ((tCrossOuter >= 0.0f) && (tCrossOuter <= 1.0f)) {
        cap2O2 = (Vector2){cap2O0.x + (cap2O2.x - cap2O0.x) * tCrossOuter,
                           cap2O0.y + (cap2O2.y - cap2O0.y) * tCrossOuter};
        cap1O2 = cap2O2;
        cap2I2 = (Vector2){cap2I0.x + (cap2I2.x - cap2I0.x) * tCrossInner,
                           cap2I0.y + (cap2I2.y - cap2I0.y) * tCrossInner};
        cap1I2 = cap2I2;
      }
      cap1SecondInnerVertex = cap1I2;
      cap1SecondOuterVertex = cap1O2;
      cap2SecondInnerVertex = cap2I2;
      cap2SecondOuterVertex = cap2O2;
    }
  }
  float angle = startAngle;
  rlSetTexture(GetShapesTexture().id);
  Rectangle shapeRect = GetShapesTextureRectangle();
  rlBegin(RL_QUADS);
  rlColor4ub(color.r, color.g, color.b, color.a);
  for (int i = 0; i < segments; i++) {
    rlTexCoord2f(shapeRect.x / texShapes.width,
                 (shapeRect.y + shapeRect.height) / texShapes.height);
    rlVertex2f(center.x + cos(DEG2RAD * angle) * outerInnerRadius,
               center.y + sin(DEG2RAD * angle) * outerInnerRadius);
    rlTexCoord2f(shapeRect.x / texShapes.width, shapeRect.y / texShapes.height);
    rlVertex2f(center.x + cos(DEG2RAD * angle) * innerInnerRadius,
               center.y + sin(DEG2RAD * angle) * innerInnerRadius);
    rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
                 shapeRect.y / texShapes.height);
    rlVertex2f(center.x + cos(DEG2RAD * (angle + stepLength)) * innerInnerRadius,
               center.y + sin(DEG2RAD * (angle + stepLength)) * innerInnerRadius);
    rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
                 (shapeRect.y + shapeRect.height) / texShapes.height);
    rlVertex2f(center.x + cos(DEG2RAD * (angle + stepLength)) * outerInnerRadius,
               center.y + sin(DEG2RAD * (angle + stepLength)) * outerInnerRadius);
    rlTexCoord2f(shapeRect.x / texShapes.width,
                 (shapeRect.y + shapeRect.height) / texShapes.height);
    rlVertex2f(center.x + cos(DEG2RAD * angle) * outerOuterRadius,
               center.y + sin(DEG2RAD * angle) * outerOuterRadius);
    rlTexCoord2f(shapeRect.x / texShapes.width, shapeRect.y / texShapes.height);
    rlVertex2f(center.x + cos(DEG2RAD * angle) * innerOuterRadius,
               center.y + sin(DEG2RAD * angle) * innerOuterRadius);
    rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
                 shapeRect.y / texShapes.height);
    rlVertex2f(center.x + cos(DEG2RAD * (angle + stepLength)) * innerOuterRadius,
               center.y + sin(DEG2RAD * (angle + stepLength)) * innerOuterRadius);
    rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
                 (shapeRect.y + shapeRect.height) / texShapes.height);
    rlVertex2f(center.x + cos(DEG2RAD * (angle + stepLength)) * outerOuterRadius,
               center.y + sin(DEG2RAD * (angle + stepLength)) * outerOuterRadius);
    angle += stepLength;
  }
  if (showCapLines) {
    if (thick >= 0.0f) {
      angle = 0.0f;
      for (int i = 0; i < stepsBeforeOuter; i++) {
        rlTexCoord2f(shapeRect.x / texShapes.width,
                     (shapeRect.y + shapeRect.height) / texShapes.height);
        rlVertex2f(center.x + cos(DEG2RAD * (startAngle + angle)) * outerInnerRadius,
                   center.y + sin(DEG2RAD * (startAngle + angle)) * outerInnerRadius);
        rlTexCoord2f(shapeRect.x / texShapes.width, shapeRect.y / texShapes.height);
        rlVertex2f(center.x + cos(DEG2RAD * (startAngle + angle + stepLength)) *
                                  outerInnerRadius,
                   center.y + sin(DEG2RAD * (startAngle + angle + stepLength)) *
                                  outerInnerRadius);
        rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
                     shapeRect.y / texShapes.height);
        rlVertex2f(center.x + cos(DEG2RAD * (startAngle + angle + stepLength)) *
                                  innerOuterRadius,
                   center.y + sin(DEG2RAD * (startAngle + angle + stepLength)) *
                                  innerOuterRadius);
        rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
                     (shapeRect.y + shapeRect.height) / texShapes.height);
        rlVertex2f(center.x + cos(DEG2RAD * (startAngle + angle)) * innerOuterRadius,
                   center.y + sin(DEG2RAD * (startAngle + angle)) * innerOuterRadius);
        rlTexCoord2f(shapeRect.x / texShapes.width,
                     (shapeRect.y + shapeRect.height) / texShapes.height);
        rlVertex2f(center.x + cos(DEG2RAD * (endAngle - angle)) * outerInnerRadius,
                   center.y + sin(DEG2RAD * (endAngle - angle)) * outerInnerRadius);
        rlTexCoord2f(shapeRect.x / texShapes.width, shapeRect.y / texShapes.height);
        rlVertex2f(center.x + cos(DEG2RAD * (endAngle - angle)) * innerOuterRadius,
                   center.y + sin(DEG2RAD * (endAngle - angle)) * innerOuterRadius);
        rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
                     shapeRect.y / texShapes.height);
        rlVertex2f(center.x + cos(DEG2RAD * (endAngle - angle - stepLength)) *
                                  innerOuterRadius,
                   center.y + sin(DEG2RAD * (endAngle - angle - stepLength)) *
                                  innerOuterRadius);
        rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
                     (shapeRect.y + shapeRect.height) / texShapes.height);
        rlVertex2f(center.x + cos(DEG2RAD * (endAngle - angle - stepLength)) *
                                  outerInnerRadius,
                   center.y + sin(DEG2RAD * (endAngle - angle - stepLength)) *
                                  outerInnerRadius);
        angle += stepLength;
      }
      int totalStepsLeft = segments - stepsBeforeOuter * 2;
      int innerStepsLeft = stepsBeforeInner - stepsBeforeOuter;
      Vector2 cap1OuterVertexBeforeEnd = {
          center.x + cos(DEG2RAD * (startAngle + angle)) * innerOuterRadius,
          center.y + sin(DEG2RAD * (startAngle + angle)) * innerOuterRadius};
      Vector2 cap1OuterVertexAfterEnd = {
          center.x +
              cos(DEG2RAD * (startAngle + angle + stepLength)) * innerOuterRadius,
          center.y +
              sin(DEG2RAD * (startAngle + angle + stepLength)) * innerOuterRadius};
      Vector2 cap1InnerVertexBeforeEnd = {
          center.x +
              cos(DEG2RAD * (startAngle + angle + (float)innerStepsLeft * stepLength)) *
                  outerInnerRadius,
          center.y +
              sin(DEG2RAD * (startAngle + angle + (float)innerStepsLeft * stepLength)) *
                  outerInnerRadius};
      Vector2 cap1InnerVertexAfterEnd = {
          center.x + cos(DEG2RAD * (startAngle + angle +
                                    (float)(innerStepsLeft + 1) * stepLength)) *
                         outerInnerRadius,
          center.y + sin(DEG2RAD * (startAngle + angle +
                                    (float)(innerStepsLeft + 1) * stepLength)) *
                         outerInnerRadius};
      Vector2 cap1InnerVertexEnd = {
          cap1InnerVertexBeforeEnd.x +
              (cap1InnerVertexAfterEnd.x - cap1InnerVertexBeforeEnd.x) * tInner,
          cap1InnerVertexBeforeEnd.y +
              (cap1InnerVertexAfterEnd.y - cap1InnerVertexBeforeEnd.y) * tInner};
      Vector2 cap1OuterVertexEnd = {
          cap1OuterVertexBeforeEnd.x +
              (cap1OuterVertexAfterEnd.x - cap1OuterVertexBeforeEnd.x) * tOuter,
          cap1OuterVertexBeforeEnd.y +
              (cap1OuterVertexAfterEnd.y - cap1OuterVertexBeforeEnd.y) * tOuter};
      Vector2 cap2OuterVertexBeforeEnd = {
          center.x + cos(DEG2RAD * (endAngle - angle)) * innerOuterRadius,
          center.y + sin(DEG2RAD * (endAngle - angle)) * innerOuterRadius};
      Vector2 cap2OuterVertexAfterEnd = {
          center.x + cos(DEG2RAD * (endAngle - angle - stepLength)) * innerOuterRadius,
          center.y + sin(DEG2RAD * (endAngle - angle - stepLength)) * innerOuterRadius};
      Vector2 cap2InnerVertexBeforeEnd = {
          center.x +
              cos(DEG2RAD * (endAngle - angle - (float)innerStepsLeft * stepLength)) *
                  outerInnerRadius,
          center.y +
              sin(DEG2RAD * (endAngle - angle - (float)innerStepsLeft * stepLength)) *
                  outerInnerRadius};
      Vector2 cap2InnerVertexAfterEnd = {
          center.x + cos(DEG2RAD * (endAngle - angle -
                                    (float)(innerStepsLeft + 1) * stepLength)) *
                         outerInnerRadius,
          center.y + sin(DEG2RAD * (endAngle - angle -
                                    (float)(innerStepsLeft + 1) * stepLength)) *
                         outerInnerRadius};
      Vector2 cap2InnerVertexEnd = {
          cap2InnerVertexBeforeEnd.x +
              (cap2InnerVertexAfterEnd.x - cap2InnerVertexBeforeEnd.x) * tInner,
          cap2InnerVertexBeforeEnd.y +
              (cap2InnerVertexAfterEnd.y - cap2InnerVertexBeforeEnd.y) * tInner};
      Vector2 cap2OuterVertexEnd = {
          cap2OuterVertexBeforeEnd.x +
              (cap2OuterVertexAfterEnd.x - cap2OuterVertexBeforeEnd.x) * tOuter,
          cap2OuterVertexBeforeEnd.y +
              (cap2OuterVertexAfterEnd.y - cap2OuterVertexBeforeEnd.y) * tOuter};
      int stepsCount =
          (innerAnglesCrossEachOther) ? totalStepsLeft / 2 : innerStepsLeft;
      for (int i = 0; i < stepsCount / 2; i++) {
        rlTexCoord2f(shapeRect.x / texShapes.width,
                     (shapeRect.y + shapeRect.height) / texShapes.height);
        rlVertex2f(cap1OuterVertexBeforeEnd.x, cap1OuterVertexBeforeEnd.y);
        rlTexCoord2f(shapeRect.x / texShapes.width, shapeRect.y / texShapes.height);
        rlVertex2f(center.x + cos(DEG2RAD * (startAngle + angle)) * outerInnerRadius,
                   center.y + sin(DEG2RAD * (startAngle + angle)) * outerInnerRadius);
        rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
                     shapeRect.y / texShapes.height);
        rlVertex2f(center.x + cos(DEG2RAD * (startAngle + angle + stepLength)) *
                                  outerInnerRadius,
                   center.y + sin(DEG2RAD * (startAngle + angle + stepLength)) *
                                  outerInnerRadius);
        rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
                     (shapeRect.y + shapeRect.height) / texShapes.height);
        rlVertex2f(center.x + cos(DEG2RAD * (startAngle + angle + stepLength * 2.0f)) *
                                  outerInnerRadius,
                   center.y + sin(DEG2RAD * (startAngle + angle + stepLength * 2.0f)) *
                                  outerInnerRadius);
        rlTexCoord2f(shapeRect.x / texShapes.width,
                     (shapeRect.y + shapeRect.height) / texShapes.height);
        rlVertex2f(cap2OuterVertexBeforeEnd.x, cap2OuterVertexBeforeEnd.y);
        rlTexCoord2f(shapeRect.x / texShapes.width, shapeRect.y / texShapes.height);
        rlVertex2f(center.x + cos(DEG2RAD * (endAngle - angle - stepLength * 2.0f)) *
                                  outerInnerRadius,
                   center.y + sin(DEG2RAD * (endAngle - angle - stepLength * 2.0f)) *
                                  outerInnerRadius);
        rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
                     shapeRect.y / texShapes.height);
        rlVertex2f(center.x + cos(DEG2RAD * (endAngle - angle - stepLength)) *
                                  outerInnerRadius,
                   center.y + sin(DEG2RAD * (endAngle - angle - stepLength)) *
                                  outerInnerRadius);
        rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
                     (shapeRect.y + shapeRect.height) / texShapes.height);
        rlVertex2f(center.x + cos(DEG2RAD * (endAngle - angle)) * outerInnerRadius,
                   center.y + sin(DEG2RAD * (endAngle - angle)) * outerInnerRadius);
        angle += stepLength * 2.0f;
      }
      if ((stepsCount % 2) == 1) {
        rlTexCoord2f(shapeRect.x / texShapes.width,
                     (shapeRect.y + shapeRect.height) / texShapes.height);
        rlVertex2f(cap1OuterVertexBeforeEnd.x, cap1OuterVertexBeforeEnd.y);
        rlTexCoord2f(shapeRect.x / texShapes.width, shapeRect.y / texShapes.height);
        rlVertex2f(cap1OuterVertexBeforeEnd.x, cap1OuterVertexBeforeEnd.y);
        rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
                     shapeRect.y / texShapes.height);
        rlVertex2f(center.x + cos(DEG2RAD * (startAngle + angle)) * outerInnerRadius,
                   center.y + sin(DEG2RAD * (startAngle + angle)) * outerInnerRadius);
        rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
                     (shapeRect.y + shapeRect.height) / texShapes.height);
        rlVertex2f(center.x + cos(DEG2RAD * (startAngle + angle + stepLength)) *
                                  outerInnerRadius,
                   center.y + sin(DEG2RAD * (startAngle + angle + stepLength)) *
                                  outerInnerRadius);
        rlTexCoord2f(shapeRect.x / texShapes.width,
                     (shapeRect.y + shapeRect.height) / texShapes.height);
        rlVertex2f(cap2OuterVertexBeforeEnd.x, cap2OuterVertexBeforeEnd.y);
        rlTexCoord2f(shapeRect.x / texShapes.width, shapeRect.y / texShapes.height);
        rlVertex2f(cap2OuterVertexBeforeEnd.x, cap2OuterVertexBeforeEnd.y);
        rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
                     shapeRect.y / texShapes.height);
        rlVertex2f(center.x + cos(DEG2RAD * (endAngle - angle - stepLength)) *
                                  outerInnerRadius,
                   center.y + sin(DEG2RAD * (endAngle - angle - stepLength)) *
                                  outerInnerRadius);
        rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
                     (shapeRect.y + shapeRect.height) / texShapes.height);
        rlVertex2f(center.x + cos(DEG2RAD * (endAngle - angle)) * outerInnerRadius,
                   center.y + sin(DEG2RAD * (endAngle - angle)) * outerInnerRadius);
        angle += stepLength;
      }
      if (innerAnglesCrossEachOther) {
        Vector2 tempCap1OuterVertexEnd = {cap1OuterVertexEnd.x - cap1InnerVertexEnd.x,
                                          cap1OuterVertexEnd.y - cap1InnerVertexEnd.y};
        Vector2 tempCap2InnerVertexEnd = {cap2InnerVertexEnd.x - cap1InnerVertexEnd.x,
                                          cap2InnerVertexEnd.y - cap1InnerVertexEnd.y};
        Vector2 tempCap2OuterVertexEnd = {cap2OuterVertexEnd.x - cap1InnerVertexEnd.x,
                                          cap2OuterVertexEnd.y - cap1InnerVertexEnd.y};
        float rotateBy = -atan2(tempCap1OuterVertexEnd.y, tempCap1OuterVertexEnd.x);
        float start = sin(rotateBy) * tempCap2InnerVertexEnd.x +
                      cos(rotateBy) * tempCap2InnerVertexEnd.y;
        float end = sin(rotateBy) * tempCap2OuterVertexEnd.x +
                    cos(rotateBy) * tempCap2OuterVertexEnd.y;
        float tCross = start / (start - end);
        Vector2 intersection = {
            cap2InnerVertexEnd.x +
                (cap2OuterVertexEnd.x - cap2InnerVertexEnd.x) * tCross,
            cap2InnerVertexEnd.y +
                (cap2OuterVertexEnd.y - cap2InnerVertexEnd.y) * tCross};
        if ((segments % 2) == 0) {
          Vector2 middleInnerVertex = {
              center.x + cos(DEG2RAD * (startAngle + angle)) * outerInnerRadius,
              center.y + sin(DEG2RAD * (startAngle + angle)) * outerInnerRadius};
          rlTexCoord2f(shapeRect.x / texShapes.width,
                       (shapeRect.y + shapeRect.height) / texShapes.height);
          rlVertex2f(intersection.x, intersection.y);
          rlTexCoord2f(shapeRect.x / texShapes.width, shapeRect.y / texShapes.height);
          rlVertex2f(cap1OuterVertexEnd.x, cap1OuterVertexEnd.y);
          rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
                       shapeRect.y / texShapes.height);
          rlVertex2f(cap1OuterVertexBeforeEnd.x, cap1OuterVertexBeforeEnd.y);
          rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
                       (shapeRect.y + shapeRect.height) / texShapes.height);
          rlVertex2f(middleInnerVertex.x, middleInnerVertex.y);
          rlTexCoord2f(shapeRect.x / texShapes.width,
                       (shapeRect.y + shapeRect.height) / texShapes.height);
          rlVertex2f(intersection.x, intersection.y);
          rlTexCoord2f(shapeRect.x / texShapes.width, shapeRect.y / texShapes.height);
          rlVertex2f(middleInnerVertex.x, middleInnerVertex.y);
          rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
                       shapeRect.y / texShapes.height);
          rlVertex2f(cap2OuterVertexBeforeEnd.x, cap2OuterVertexBeforeEnd.y);
          rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
                       (shapeRect.y + shapeRect.height) / texShapes.height);
          rlVertex2f(cap2OuterVertexEnd.x, cap2OuterVertexEnd.y);
        } else {
          Vector2 middleInnerVertex1 = {
              center.x + cos(DEG2RAD * (startAngle + angle)) * outerInnerRadius,
              center.y + sin(DEG2RAD * (startAngle + angle)) * outerInnerRadius};
          Vector2 middleInnerVertex2 = {
              center.x + cos(DEG2RAD * (endAngle - angle)) * outerInnerRadius,
              center.y + sin(DEG2RAD * (endAngle - angle)) * outerInnerRadius};
          rlTexCoord2f(shapeRect.x / texShapes.width,
                       (shapeRect.y + shapeRect.height) / texShapes.height);
          rlVertex2f(intersection.x, intersection.y);
          rlTexCoord2f(shapeRect.x / texShapes.width, shapeRect.y / texShapes.height);
          rlVertex2f(cap1OuterVertexEnd.x, cap1OuterVertexEnd.y);
          rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
                       shapeRect.y / texShapes.height);
          rlVertex2f(cap1OuterVertexBeforeEnd.x, cap1OuterVertexBeforeEnd.y);
          rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
                       (shapeRect.y + shapeRect.height) / texShapes.height);
          rlVertex2f(middleInnerVertex1.x, middleInnerVertex1.y);
          rlTexCoord2f(shapeRect.x / texShapes.width,
                       (shapeRect.y + shapeRect.height) / texShapes.height);
          rlVertex2f(intersection.x, intersection.y);
          rlTexCoord2f(shapeRect.x / texShapes.width, shapeRect.y / texShapes.height);
          rlVertex2f(middleInnerVertex2.x, middleInnerVertex2.y);
          rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
                       shapeRect.y / texShapes.height);
          rlVertex2f(cap2OuterVertexBeforeEnd.x, cap2OuterVertexBeforeEnd.y);
          rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
                       (shapeRect.y + shapeRect.height) / texShapes.height);
          rlVertex2f(cap2OuterVertexEnd.x, cap2OuterVertexEnd.y);
          rlTexCoord2f(shapeRect.x / texShapes.width,
                       (shapeRect.y + shapeRect.height) / texShapes.height);
          rlVertex2f(intersection.x, intersection.y);
          rlTexCoord2f(shapeRect.x / texShapes.width, shapeRect.y / texShapes.height);
          rlVertex2f(intersection.x, intersection.y);
          rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
                       shapeRect.y / texShapes.height);
          rlVertex2f(middleInnerVertex1.x, middleInnerVertex1.y);
          rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
                       (shapeRect.y + shapeRect.height) / texShapes.height);
          rlVertex2f(middleInnerVertex2.x, middleInnerVertex2.y);
        }
      } else {
        rlTexCoord2f(shapeRect.x / texShapes.width,
                     (shapeRect.y + shapeRect.height) / texShapes.height);
        rlVertex2f(cap1OuterVertexBeforeEnd.x, cap1OuterVertexBeforeEnd.y);
        rlTexCoord2f(shapeRect.x / texShapes.width, shapeRect.y / texShapes.height);
        rlVertex2f(cap1InnerVertexBeforeEnd.x, cap1InnerVertexBeforeEnd.y);
        rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
                     shapeRect.y / texShapes.height);
        rlVertex2f(cap1InnerVertexEnd.x, cap1InnerVertexEnd.y);
        rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
                     (shapeRect.y + shapeRect.height) / texShapes.height);
        rlVertex2f(cap1OuterVertexEnd.x, cap1OuterVertexEnd.y);
        rlTexCoord2f(shapeRect.x / texShapes.width,
                     (shapeRect.y + shapeRect.height) / texShapes.height);
        rlVertex2f(cap2OuterVertexBeforeEnd.x, cap2OuterVertexBeforeEnd.y);
        rlTexCoord2f(shapeRect.x / texShapes.width, shapeRect.y / texShapes.height);
        rlVertex2f(cap2OuterVertexEnd.x, cap2OuterVertexEnd.y);
        rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
                     shapeRect.y / texShapes.height);
        rlVertex2f(cap2InnerVertexEnd.x, cap2InnerVertexEnd.y);
        rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
                     (shapeRect.y + shapeRect.height) / texShapes.height);
        rlVertex2f(cap2InnerVertexBeforeEnd.x, cap2InnerVertexBeforeEnd.y);
      }
    } else {
      Vector2 cap1FirstInnerVertex = {
          center.x + cos(DEG2RAD * startAngle) * innerInnerRadius,
          center.y + sin(DEG2RAD * startAngle) * innerInnerRadius};
      Vector2 cap1FirstOuterVertex = {
          center.x + cos(DEG2RAD * startAngle) * outerOuterRadius,
          center.y + sin(DEG2RAD * startAngle) * outerOuterRadius};
      rlTexCoord2f(shapeRect.x / texShapes.width,
                   (shapeRect.y + shapeRect.height) / texShapes.height);
      rlVertex2f(cap1FirstInnerVertex.x, cap1FirstInnerVertex.y);
      rlTexCoord2f(shapeRect.x / texShapes.width, shapeRect.y / texShapes.height);
      rlVertex2f(cap1FirstOuterVertex.x, cap1FirstOuterVertex.y);
      rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
                   shapeRect.y / texShapes.height);
      rlVertex2f(cap1SecondOuterVertex.x, cap1SecondOuterVertex.y);
      rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
                   (shapeRect.y + shapeRect.height) / texShapes.height);
      rlVertex2f(cap1SecondInnerVertex.x, cap1SecondInnerVertex.y);
      Vector2 cap2FirstInnerVertex = {
          center.x + cos(DEG2RAD * endAngle) * innerInnerRadius,
          center.y + sin(DEG2RAD * endAngle) * innerInnerRadius};
      Vector2 cap2FirstOuterVertex = {
          center.x + cos(DEG2RAD * endAngle) * outerOuterRadius,
          center.y + sin(DEG2RAD * endAngle) * outerOuterRadius};
      rlTexCoord2f(shapeRect.x / texShapes.width,
                   (shapeRect.y + shapeRect.height) / texShapes.height);
      rlVertex2f(cap2FirstInnerVertex.x, cap2FirstInnerVertex.y);
      rlTexCoord2f(shapeRect.x / texShapes.width, shapeRect.y / texShapes.height);
      rlVertex2f(cap2SecondInnerVertex.x, cap2SecondInnerVertex.y);
      rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
                   shapeRect.y / texShapes.height);
      rlVertex2f(cap2SecondOuterVertex.x, cap2SecondOuterVertex.y);
      rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
                   (shapeRect.y + shapeRect.height) / texShapes.height);
      rlVertex2f(cap2FirstOuterVertex.x, cap2FirstOuterVertex.y);
      if (capsIntersect) {
        rlTexCoord2f(shapeRect.x / texShapes.width,
                     (shapeRect.y + shapeRect.height) / texShapes.height);
        rlVertex2f(cap1SecondInnerVertex.x, cap1SecondInnerVertex.y);
        rlTexCoord2f(shapeRect.x / texShapes.width, shapeRect.y / texShapes.height);
        rlVertex2f(cap1SecondInnerVertex.x, cap1SecondInnerVertex.y);
        rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
                     shapeRect.y / texShapes.height);
        rlVertex2f(cap1SecondOuterVertex.x, cap1SecondOuterVertex.y);
        rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
                     (shapeRect.y + shapeRect.height) / texShapes.height);
        rlVertex2f(capIntersectionVertex.x, capIntersectionVertex.y);
        rlTexCoord2f(shapeRect.x / texShapes.width,
                     (shapeRect.y + shapeRect.height) / texShapes.height);
        rlVertex2f(cap2SecondInnerVertex.x, cap2SecondInnerVertex.y);
        rlTexCoord2f(shapeRect.x / texShapes.width, shapeRect.y / texShapes.height);
        rlVertex2f(capIntersectionVertex.x, capIntersectionVertex.y);
        rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
                     shapeRect.y / texShapes.height);
        rlVertex2f(cap2SecondOuterVertex.x, cap2SecondOuterVertex.y);
        rlTexCoord2f((shapeRect.x + shapeRect.width) / texShapes.width,
                     (shapeRect.y + shapeRect.height) / texShapes.height);
        rlVertex2f(cap2SecondInnerVertex.x, cap2SecondInnerVertex.y);
      }
    }
  }
  rlEnd();
}

static inline void DrawSplineLinear(const Vector2 *points, int pointCount, float thick,
                                    Color color) {
  if (pointCount < 2) {
    return;
  }
  Vector2 delta = {0};
  float length = 0.0f;
  float scale = 0.0f;
  for (int i = 0; i < pointCount - 1; i++) {
    delta = (Vector2){points[i + 1].x - points[i].x, points[i + 1].y - points[i].y};
    length = sqrt(delta.x * delta.x + delta.y * delta.y);
    if (length > 0) {
      scale = thick / (2 * length);
    }
    Vector2 radius = {-scale * delta.y, scale * delta.x};
    Vector2 strip[4] = {{points[i].x - radius.x, points[i].y - radius.y},
                        {points[i].x + radius.x, points[i].y + radius.y},
                        {points[i + 1].x - radius.x, points[i + 1].y - radius.y},
                        {points[i + 1].x + radius.x, points[i + 1].y + radius.y}};
    DrawTriangleStrip(strip, 4, color);
  }
}

static inline void DrawSplineBasis(const Vector2 *points, int pointCount, float thick,
                                   Color color) {
  if (pointCount < 4) {
    return;
  }
  float a[4] = {0};
  float b[4] = {0};
  float dy = 0.0f;
  float dx = 0.0f;
  float size = 0.0f;
  Vector2 currentPoint = {0};
  Vector2 nextPoint = {0};
  Vector2 vertices[2 * 24 + 2] = {0};
  for (int i = 0; i < (pointCount - 3); i++) {
    float t = 0.0f;
    Vector2 p1 = points[i], p2 = points[i + 1], p3 = points[i + 2], p4 = points[i + 3];
    a[0] = (-p1.x + 3.0f * p2.x - 3.0f * p3.x + p4.x) / 6.0f;
    a[1] = (3.0f * p1.x - 6.0f * p2.x + 3.0f * p3.x) / 6.0f;
    a[2] = (-3.0f * p1.x + 3.0f * p3.x) / 6.0f;
    a[3] = (p1.x + 4.0f * p2.x + p3.x) / 6.0f;
    b[0] = (-p1.y + 3.0f * p2.y - 3.0f * p3.y + p4.y) / 6.0f;
    b[1] = (3.0f * p1.y - 6.0f * p2.y + 3.0f * p3.y) / 6.0f;
    b[2] = (-3.0f * p1.y + 3.0f * p3.y) / 6.0f;
    b[3] = (p1.y + 4.0f * p2.y + p3.y) / 6.0f;
    currentPoint.x = a[3];
    currentPoint.y = b[3];
    if (i == 0) {
      DrawCircleV(currentPoint, thick / 2.0f, color);
    }
    if (i > 0) {
      vertices[0].x = currentPoint.x + dy * size;
      vertices[0].y = currentPoint.y - dx * size;
      vertices[1].x = currentPoint.x - dy * size;
      vertices[1].y = currentPoint.y + dx * size;
    }
    for (int j = 1; j <= 24; j++) {
      t = ((float)j) / ((float)24);
      nextPoint.x = a[3] + t * (a[2] + t * (a[1] + t * a[0]));
      nextPoint.y = b[3] + t * (b[2] + t * (b[1] + t * b[0]));
      dy = nextPoint.y - currentPoint.y;
      dx = nextPoint.x - currentPoint.x;
      size = 0.5f * thick / sqrt(dx * dx + dy * dy);
      if ((i == 0) && (j == 1)) {
        vertices[0].x = currentPoint.x + dy * size;
        vertices[0].y = currentPoint.y - dx * size;
        vertices[1].x = currentPoint.x - dy * size;
        vertices[1].y = currentPoint.y + dx * size;
      }
      vertices[2 * j + 1].x = nextPoint.x - dy * size;
      vertices[2 * j + 1].y = nextPoint.y + dx * size;
      vertices[2 * j].x = nextPoint.x + dy * size;
      vertices[2 * j].y = nextPoint.y - dx * size;
      currentPoint = nextPoint;
    }
    DrawTriangleStrip(vertices, 2 * 24 + 2, color);
  }
  DrawCircleV(currentPoint, thick / 2.0f, color);
}

static inline void DrawSplineCatmullRom(const Vector2 *points, int pointCount,
                                        float thick, Color color) {
  if (pointCount < 4) {
    return;
  }
  float dy = 0.0f;
  float dx = 0.0f;
  float size = 0.0f;
  Vector2 currentPoint = points[1];
  Vector2 nextPoint = {0};
  Vector2 vertices[2 * 24 + 2] = {0};
  DrawCircleV(currentPoint, thick / 2.0f, color);
  for (int i = 0; i < (pointCount - 3); i++) {
    float t = 0.0f;
    Vector2 p1 = points[i], p2 = points[i + 1], p3 = points[i + 2], p4 = points[i + 3];
    if (i > 0) {
      vertices[0].x = currentPoint.x + dy * size;
      vertices[0].y = currentPoint.y - dx * size;
      vertices[1].x = currentPoint.x - dy * size;
      vertices[1].y = currentPoint.y + dx * size;
    }
    for (int j = 1; j <= 24; j++) {
      t = ((float)j) / ((float)24);
      float q0 = (-1.0f * t * t * t) + (2.0f * t * t) + (-1.0f * t);
      float q1 = (3.0f * t * t * t) + (-5.0f * t * t) + 2.0f;
      float q2 = (-3.0f * t * t * t) + (4.0f * t * t) + t;
      float q3 = t * t * t - t * t;
      nextPoint.x = 0.5f * ((p1.x * q0) + (p2.x * q1) + (p3.x * q2) + (p4.x * q3));
      nextPoint.y = 0.5f * ((p1.y * q0) + (p2.y * q1) + (p3.y * q2) + (p4.y * q3));
      dy = nextPoint.y - currentPoint.y;
      dx = nextPoint.x - currentPoint.x;
      size = (0.5f * thick) / sqrt(dx * dx + dy * dy);
      if ((i == 0) && (j == 1)) {
        vertices[0].x = currentPoint.x + dy * size;
        vertices[0].y = currentPoint.y - dx * size;
        vertices[1].x = currentPoint.x - dy * size;
        vertices[1].y = currentPoint.y + dx * size;
      }
      vertices[2 * j + 1].x = nextPoint.x - dy * size;
      vertices[2 * j + 1].y = nextPoint.y + dx * size;
      vertices[2 * j].x = nextPoint.x + dy * size;
      vertices[2 * j].y = nextPoint.y - dx * size;
      currentPoint = nextPoint;
    }
    DrawTriangleStrip(vertices, 2 * 24 + 2, color);
  }
  DrawCircleV(currentPoint, thick / 2.0f, color);
}

static inline void DrawSplineBezierQuadratic(const Vector2 *points, int pointCount,
                                             float thick, Color color) {
  if (pointCount >= 3) {
    for (int i = 0; i < pointCount - 2; i += 2) {
      DrawSplineSegmentBezierQuadratic(points[i], points[i + 1], points[i + 2], thick,
                                       color);
    }
  }
}

static inline void DrawSplineBezierCubic(const Vector2 *points, int pointCount,
                                         float thick, Color color) {
  if (pointCount >= 4) {
    for (int i = 0; i < pointCount - 3; i += 3) {
      DrawSplineSegmentBezierCubic(points[i], points[i + 1], points[i + 2],
                                   points[i + 3], thick, color);
    }
  }
}

static inline void DrawSplineSegmentLinear(Vector2 p1, Vector2 p2, float thick,
                                           Color color) {
  Vector2 delta = {p2.x - p1.x, p2.y - p1.y};
  float length = sqrt(delta.x * delta.x + delta.y * delta.y);
  if ((length > 0) && (thick > 0)) {
    float scale = thick / (2 * length);
    Vector2 radius = {-scale * delta.y, scale * delta.x};
    Vector2 strip[4] = {{p1.x - radius.x, p1.y - radius.y},
                        {p1.x + radius.x, p1.y + radius.y},
                        {p2.x - radius.x, p2.y - radius.y},
                        {p2.x + radius.x, p2.y + radius.y}};
    DrawTriangleStrip(strip, 4, color);
  }
}

static inline void DrawSplineSegmentBasis(Vector2 p1, Vector2 p2, Vector2 p3,
                                          Vector2 p4, float thick, Color color) {
  const float step = 1.0f / 24;
  Vector2 currentPoint = {0};
  Vector2 nextPoint = {0};
  float t = 0.0f;
  Vector2 points[2 * 24 + 2] = {0};
  float a[4] = {0};
  float b[4] = {0};
  a[0] = (-p1.x + 3 * p2.x - 3 * p3.x + p4.x) / 6.0f;
  a[1] = (3 * p1.x - 6 * p2.x + 3 * p3.x) / 6.0f;
  a[2] = (-3 * p1.x + 3 * p3.x) / 6.0f;
  a[3] = (p1.x + 4 * p2.x + p3.x) / 6.0f;
  b[0] = (-p1.y + 3 * p2.y - 3 * p3.y + p4.y) / 6.0f;
  b[1] = (3 * p1.y - 6 * p2.y + 3 * p3.y) / 6.0f;
  b[2] = (-3 * p1.y + 3 * p3.y) / 6.0f;
  b[3] = (p1.y + 4 * p2.y + p3.y) / 6.0f;
  currentPoint.x = a[3];
  currentPoint.y = b[3];
  for (int i = 0; i <= 24; i++) {
    t = step * (float)i;
    nextPoint.x = a[3] + t * (a[2] + t * (a[1] + t * a[0]));
    nextPoint.y = b[3] + t * (b[2] + t * (b[1] + t * b[0]));
    float dy = nextPoint.y - currentPoint.y;
    float dx = nextPoint.x - currentPoint.x;
    float size = (0.5f * thick) / sqrt(dx * dx + dy * dy);
    if (i == 1) {
      points[0].x = currentPoint.x + dy * size;
      points[0].y = currentPoint.y - dx * size;
      points[1].x = currentPoint.x - dy * size;
      points[1].y = currentPoint.y + dx * size;
    }
    points[2 * i + 1].x = nextPoint.x - dy * size;
    points[2 * i + 1].y = nextPoint.y + dx * size;
    points[2 * i].x = nextPoint.x + dy * size;
    points[2 * i].y = nextPoint.y - dx * size;
    currentPoint = nextPoint;
  }
  DrawTriangleStrip(points, 2 * 24 + 2, color);
}

static inline void DrawSplineSegmentCatmullRom(Vector2 p1, Vector2 p2, Vector2 p3,
                                               Vector2 p4, float thick, Color color) {
  const float step = 1.0f / 24;
  Vector2 currentPoint = p1;
  Vector2 nextPoint = {0};
  float t = 0.0f;
  Vector2 points[2 * 24 + 2] = {0};
  for (int i = 0; i <= 24; i++) {
    t = step * (float)i;
    float q0 = (-1 * t * t * t) + (2 * t * t) + (-1 * t);
    float q1 = (3 * t * t * t) + (-5 * t * t) + 2;
    float q2 = (-3 * t * t * t) + (4 * t * t) + t;
    float q3 = t * t * t - t * t;
    nextPoint.x = 0.5f * ((p1.x * q0) + (p2.x * q1) + (p3.x * q2) + (p4.x * q3));
    nextPoint.y = 0.5f * ((p1.y * q0) + (p2.y * q1) + (p3.y * q2) + (p4.y * q3));
    float dy = nextPoint.y - currentPoint.y;
    float dx = nextPoint.x - currentPoint.x;
    float size = (0.5f * thick) / sqrt(dx * dx + dy * dy);
    if (i == 1) {
      points[0].x = currentPoint.x + dy * size;
      points[0].y = currentPoint.y - dx * size;
      points[1].x = currentPoint.x - dy * size;
      points[1].y = currentPoint.y + dx * size;
    }
    points[2 * i + 1].x = nextPoint.x - dy * size;
    points[2 * i + 1].y = nextPoint.y + dx * size;
    points[2 * i].x = nextPoint.x + dy * size;
    points[2 * i].y = nextPoint.y - dx * size;
    currentPoint = nextPoint;
  }
  DrawTriangleStrip(points, 2 * 24 + 2, color);
}

static inline void DrawSplineSegmentBezierQuadratic(Vector2 p1, Vector2 c2, Vector2 p3,
                                                    float thick, Color color) {
  const float step = 1.0f / 24;
  Vector2 previous = p1;
  Vector2 current = {0};
  float t = 0.0f;
  Vector2 points[2 * 24 + 2] = {0};
  for (int i = 1; i <= 24; i++) {
    t = step * (float)i;
    float a = pow(1.0f - t, 2);
    float b = 2.0f * (1.0f - t) * t;
    float c = pow(t, 2);
    current.y = a * p1.y + b * c2.y + c * p3.y;
    current.x = a * p1.x + b * c2.x + c * p3.x;
    float dy = current.y - previous.y;
    float dx = current.x - previous.x;
    float size = 0.5f * thick / sqrt(dx * dx + dy * dy);
    if (i == 1) {
      points[0].x = previous.x + dy * size;
      points[0].y = previous.y - dx * size;
      points[1].x = previous.x - dy * size;
      points[1].y = previous.y + dx * size;
    }
    points[2 * i + 1].x = current.x - dy * size;
    points[2 * i + 1].y = current.y + dx * size;
    points[2 * i].x = current.x + dy * size;
    points[2 * i].y = current.y - dx * size;
    previous = current;
  }
  DrawTriangleStrip(points, 2 * 24 + 2, color);
}

static inline void DrawSplineSegmentBezierCubic(Vector2 p1, Vector2 c2, Vector2 c3,
                                                Vector2 p4, float thick, Color color) {
  const float step = 1.0f / 24;
  Vector2 previous = p1;
  Vector2 current = {0};
  float t = 0.0f;
  Vector2 points[2 * 24 + 2] = {0};
  for (int i = 1; i <= 24; i++) {
    t = step * (float)i;
    float a = pow(1.0f - t, 3);
    float b = 3.0f * pow(1.0f - t, 2) * t;
    float c = 3.0f * (1.0f - t) * pow(t, 2);
    float d = pow(t, 3);
    current.y = a * p1.y + b * c2.y + c * c3.y + d * p4.y;
    current.x = a * p1.x + b * c2.x + c * c3.x + d * p4.x;
    float dy = current.y - previous.y;
    float dx = current.x - previous.x;
    float size = 0.5f * thick / sqrt(dx * dx + dy * dy);
    if (i == 1) {
      points[0].x = previous.x + dy * size;
      points[0].y = previous.y - dx * size;
      points[1].x = previous.x - dy * size;
      points[1].y = previous.y + dx * size;
    }
    points[2 * i + 1].x = current.x - dy * size;
    points[2 * i + 1].y = current.y + dx * size;
    points[2 * i].x = current.x + dy * size;
    points[2 * i].y = current.y - dx * size;
    previous = current;
  }
  DrawTriangleStrip(points, 2 * 24 + 2, color);
}

static inline float EaseCubicInOut(float t, float b, float c, float d) {
  float result = 0.0f;
  t /= 0.5f * d;
  if (t < 1) {
    result = 0.5f * c * t * t * t + b;
  } else {
    t -= 2;
    result = 0.5f * c * (t * t * t + 2.0f) + b;
  }
  return result;
}

static inline void DrawTexture(Texture2D texture, int posX, int posY, Color tint);
static inline void DrawTextureV(Texture2D texture, Vector2 position, Color tint);
static inline void DrawTextureEx(Texture2D texture, Vector2 position, float rotation,
                                 float scale, Color tint);
static inline void DrawTextureRec(Texture2D texture, Rectangle rec, Vector2 position,
                                  Color tint);
static inline void DrawTexturePro(Texture2D texture, Rectangle srcrec, Rectangle dstrec,
                                  Vector2 origin, float rotation, Color tint);
static inline void DrawTextureNPatch(Texture2D texture, NPatchInfo nPatchInfo,
                                     Rectangle dstrec, Vector2 origin, float rotation,
                                     Color tint);

static inline void DrawTexture(Texture2D texture, int posX, int posY, Color tint) {
  DrawTextureEx(texture, (Vector2){(float)posX, (float)posY}, 0.0f, 1.0f, tint);
}

static inline void DrawTextureV(Texture2D texture, Vector2 position, Color tint) {
  DrawTextureEx(texture, position, 0.0f, 1.0f, tint);
}

static inline void DrawTextureEx(Texture2D texture, Vector2 position, float rotation,
                                 float scale, Color tint) {
  Rectangle srcrec = {0.0f, 0.0f, (float)texture.width, (float)texture.height};
  Rectangle dstrec = {position.x, position.y, (float)texture.width * scale,
                      (float)texture.height * scale};
  Vector2 origin = {0.0f, 0.0f};
  DrawTexturePro(texture, srcrec, dstrec, origin, rotation, tint);
}

static inline void DrawTextureRec(Texture2D texture, Rectangle rec, Vector2 position,
                                  Color tint) {
  Rectangle dstrec = {position.x, position.y, fabs(rec.width), fabs(rec.height)};
  Vector2 origin = {0.0f, 0.0f};
  DrawTexturePro(texture, rec, dstrec, origin, 0.0f, tint);
}

static inline void DrawTexturePro(Texture2D texture, Rectangle srcrec, Rectangle dstrec,
                                  Vector2 origin, float rotation, Color tint) {
  if (texture.id > 0) {
    float width = (float)texture.width;
    float height = (float)texture.height;
    bool flipX = false;
    if (srcrec.width < 0) {
      flipX = true;
      srcrec.width *= -1;
    }
    if (srcrec.height < 0) {
      srcrec.y -= srcrec.height;
    }
    if (dstrec.width < 0) {
      dstrec.width *= -1;
    }
    if (dstrec.height < 0) {
      dstrec.height *= -1;
    }
    Vector2 topLeft = {0};
    Vector2 topRight = {0};
    Vector2 bottomLeft = {0};
    Vector2 bottomRight = {0};
    if (rotation == 0.0f) {
      float x = dstrec.x - origin.x;
      float y = dstrec.y - origin.y;
      topLeft = (Vector2){x, y};
      topRight = (Vector2){x + dstrec.width, y};
      bottomLeft = (Vector2){x, y + dstrec.height};
      bottomRight = (Vector2){x + dstrec.width, y + dstrec.height};
    } else {
      float sinRotation = sin(rotation * DEG2RAD);
      float cosRotation = cos(rotation * DEG2RAD);
      float x = dstrec.x;
      float y = dstrec.y;
      float dx = -origin.x;
      float dy = -origin.y;
      topLeft.x = x + dx * cosRotation - dy * sinRotation;
      topLeft.y = y + dx * sinRotation + dy * cosRotation;
      topRight.x = x + (dx + dstrec.width) * cosRotation - dy * sinRotation;
      topRight.y = y + (dx + dstrec.width) * sinRotation + dy * cosRotation;
      bottomLeft.x = x + dx * cosRotation - (dy + dstrec.height) * sinRotation;
      bottomLeft.y = y + dx * sinRotation + (dy + dstrec.height) * cosRotation;
      bottomRight.x =
          x + (dx + dstrec.width) * cosRotation - (dy + dstrec.height) * sinRotation;
      bottomRight.y =
          y + (dx + dstrec.width) * sinRotation + (dy + dstrec.height) * cosRotation;
    }
    rlSetTexture(texture.id);
    rlBegin(RL_QUADS);
    rlColor4ub(tint.r, tint.g, tint.b, tint.a);
    if (flipX) {
      rlTexCoord2f((srcrec.x + srcrec.width) / width, srcrec.y / height);
    } else {
      rlTexCoord2f(srcrec.x / width, srcrec.y / height);
    }
    rlVertex2f(topLeft.x, topLeft.y);
    if (flipX) {
      rlTexCoord2f((srcrec.x + srcrec.width) / width,
                   (srcrec.y + srcrec.height) / height);
    } else {
      rlTexCoord2f(srcrec.x / width, (srcrec.y + srcrec.height) / height);
    }
    rlVertex2f(bottomLeft.x, bottomLeft.y);
    if (flipX) {
      rlTexCoord2f(srcrec.x / width, (srcrec.y + srcrec.height) / height);
    } else {
      rlTexCoord2f((srcrec.x + srcrec.width) / width,
                   (srcrec.y + srcrec.height) / height);
    }
    rlVertex2f(bottomRight.x, bottomRight.y);
    if (flipX) {
      rlTexCoord2f(srcrec.x / width, srcrec.y / height);
    } else {
      rlTexCoord2f((srcrec.x + srcrec.width) / width, srcrec.y / height);
    }
    rlVertex2f(topRight.x, topRight.y);
    rlEnd();
    rlSetTexture(0);
  }
}

static inline void DrawTextureNPatch(Texture2D texture, NPatchInfo nPatchInfo,
                                     Rectangle dstrec, Vector2 origin, float rotation,
                                     Color tint) {
  if (texture.id > 0) {
    float width = (float)texture.width;
    float height = (float)texture.height;
    float patchWidth = ((int)dstrec.width <= 0) ? 0.0f : dstrec.width;
    float patchHeight = ((int)dstrec.height <= 0) ? 0.0f : dstrec.height;
    if (nPatchInfo.source.width < 0) {
      nPatchInfo.source.x -= nPatchInfo.source.width;
    }
    if (nPatchInfo.source.height < 0) {
      nPatchInfo.source.y -= nPatchInfo.source.height;
    }
    if (nPatchInfo.layout == NPATCH_THREE_PATCH_HORIZONTAL) {
      patchHeight = nPatchInfo.source.height;
    }
    if (nPatchInfo.layout == NPATCH_THREE_PATCH_VERTICAL) {
      patchWidth = nPatchInfo.source.width;
    }
    bool drawCenter = true;
    bool drawMiddle = true;
    float leftBorder = (float)nPatchInfo.left;
    float topBorder = (float)nPatchInfo.top;
    float rightBorder = (float)nPatchInfo.right;
    float bottomBorder = (float)nPatchInfo.bottom;
    if (patchWidth <= (leftBorder + rightBorder) &&
        nPatchInfo.layout != NPATCH_THREE_PATCH_VERTICAL) {
      drawCenter = false;
      leftBorder = (leftBorder / (leftBorder + rightBorder)) * patchWidth;
      rightBorder = patchWidth - leftBorder;
    }
    if (patchHeight <= (topBorder + bottomBorder) &&
        nPatchInfo.layout != NPATCH_THREE_PATCH_HORIZONTAL) {
      drawMiddle = false;
      topBorder = (topBorder / (topBorder + bottomBorder)) * patchHeight;
      bottomBorder = patchHeight - topBorder;
    }
    Vector2 vertA = {0};
    Vector2 vertB = {0};
    Vector2 vertC = {0};
    Vector2 vertD = {0};
    vertA.x = 0.0f;
    vertA.y = 0.0f;
    vertB.x = leftBorder;
    vertB.y = topBorder;
    vertC.x = patchWidth - rightBorder;
    vertC.y = patchHeight - bottomBorder;
    vertD.x = patchWidth;
    vertD.y = patchHeight;
    Vector2 coordA = {0};
    Vector2 coordB = {0};
    Vector2 coordC = {0};
    Vector2 coordD = {0};
    coordA.x = nPatchInfo.source.x / width;
    coordA.y = nPatchInfo.source.y / height;
    coordB.x = (nPatchInfo.source.x + leftBorder) / width;
    coordB.y = (nPatchInfo.source.y + topBorder) / height;
    coordC.x = (nPatchInfo.source.x + nPatchInfo.source.width - rightBorder) / width;
    coordC.y = (nPatchInfo.source.y + nPatchInfo.source.height - bottomBorder) / height;
    coordD.x = (nPatchInfo.source.x + nPatchInfo.source.width) / width;
    coordD.y = (nPatchInfo.source.y + nPatchInfo.source.height) / height;
    rlSetTexture(texture.id);
    rlPushMatrix();
    rlTranslatef(dstrec.x, dstrec.y, 0.0f);
    rlRotatef(rotation, 0.0f, 0.0f, 1.0f);
    rlTranslatef(-origin.x, -origin.y, 0.0f);
    rlBegin(RL_QUADS);
    rlColor4ub(tint.r, tint.g, tint.b, tint.a);
    if (nPatchInfo.layout == NPATCH_NINE_PATCH) {
      rlTexCoord2f(coordA.x, coordB.y);
      rlVertex2f(vertA.x, vertB.y);
      rlTexCoord2f(coordB.x, coordB.y);
      rlVertex2f(vertB.x, vertB.y);
      rlTexCoord2f(coordB.x, coordA.y);
      rlVertex2f(vertB.x, vertA.y);
      rlTexCoord2f(coordA.x, coordA.y);
      rlVertex2f(vertA.x, vertA.y);
      if (drawCenter) {
        rlTexCoord2f(coordB.x, coordB.y);
        rlVertex2f(vertB.x, vertB.y);
        rlTexCoord2f(coordC.x, coordB.y);
        rlVertex2f(vertC.x, vertB.y);
        rlTexCoord2f(coordC.x, coordA.y);
        rlVertex2f(vertC.x, vertA.y);
        rlTexCoord2f(coordB.x, coordA.y);
        rlVertex2f(vertB.x, vertA.y);
      }
      rlTexCoord2f(coordC.x, coordB.y);
      rlVertex2f(vertC.x, vertB.y);
      rlTexCoord2f(coordD.x, coordB.y);
      rlVertex2f(vertD.x, vertB.y);
      rlTexCoord2f(coordD.x, coordA.y);
      rlVertex2f(vertD.x, vertA.y);
      rlTexCoord2f(coordC.x, coordA.y);
      rlVertex2f(vertC.x, vertA.y);
      if (drawMiddle) {
        rlTexCoord2f(coordA.x, coordC.y);
        rlVertex2f(vertA.x, vertC.y);
        rlTexCoord2f(coordB.x, coordC.y);
        rlVertex2f(vertB.x, vertC.y);
        rlTexCoord2f(coordB.x, coordB.y);
        rlVertex2f(vertB.x, vertB.y);
        rlTexCoord2f(coordA.x, coordB.y);
        rlVertex2f(vertA.x, vertB.y);
        if (drawCenter) {
          rlTexCoord2f(coordB.x, coordC.y);
          rlVertex2f(vertB.x, vertC.y);
          rlTexCoord2f(coordC.x, coordC.y);
          rlVertex2f(vertC.x, vertC.y);
          rlTexCoord2f(coordC.x, coordB.y);
          rlVertex2f(vertC.x, vertB.y);
          rlTexCoord2f(coordB.x, coordB.y);
          rlVertex2f(vertB.x, vertB.y);
        }
        rlTexCoord2f(coordC.x, coordC.y);
        rlVertex2f(vertC.x, vertC.y);
        rlTexCoord2f(coordD.x, coordC.y);
        rlVertex2f(vertD.x, vertC.y);
        rlTexCoord2f(coordD.x, coordB.y);
        rlVertex2f(vertD.x, vertB.y);
        rlTexCoord2f(coordC.x, coordB.y);
        rlVertex2f(vertC.x, vertB.y);
      }
      rlTexCoord2f(coordA.x, coordD.y);
      rlVertex2f(vertA.x, vertD.y);
      rlTexCoord2f(coordB.x, coordD.y);
      rlVertex2f(vertB.x, vertD.y);
      rlTexCoord2f(coordB.x, coordC.y);
      rlVertex2f(vertB.x, vertC.y);
      rlTexCoord2f(coordA.x, coordC.y);
      rlVertex2f(vertA.x, vertC.y);
      if (drawCenter) {
        rlTexCoord2f(coordB.x, coordD.y);
        rlVertex2f(vertB.x, vertD.y);
        rlTexCoord2f(coordC.x, coordD.y);
        rlVertex2f(vertC.x, vertD.y);
        rlTexCoord2f(coordC.x, coordC.y);
        rlVertex2f(vertC.x, vertC.y);
        rlTexCoord2f(coordB.x, coordC.y);
        rlVertex2f(vertB.x, vertC.y);
      }
      rlTexCoord2f(coordC.x, coordD.y);
      rlVertex2f(vertC.x, vertD.y);
      rlTexCoord2f(coordD.x, coordD.y);
      rlVertex2f(vertD.x, vertD.y);
      rlTexCoord2f(coordD.x, coordC.y);
      rlVertex2f(vertD.x, vertC.y);
      rlTexCoord2f(coordC.x, coordC.y);
      rlVertex2f(vertC.x, vertC.y);
    } else if (nPatchInfo.layout == NPATCH_THREE_PATCH_VERTICAL) {
      rlTexCoord2f(coordA.x, coordB.y);
      rlVertex2f(vertA.x, vertB.y);
      rlTexCoord2f(coordD.x, coordB.y);
      rlVertex2f(vertD.x, vertB.y);
      rlTexCoord2f(coordD.x, coordA.y);
      rlVertex2f(vertD.x, vertA.y);
      rlTexCoord2f(coordA.x, coordA.y);
      rlVertex2f(vertA.x, vertA.y);
      if (drawCenter) {
        rlTexCoord2f(coordA.x, coordC.y);
        rlVertex2f(vertA.x, vertC.y);
        rlTexCoord2f(coordD.x, coordC.y);
        rlVertex2f(vertD.x, vertC.y);
        rlTexCoord2f(coordD.x, coordB.y);
        rlVertex2f(vertD.x, vertB.y);
        rlTexCoord2f(coordA.x, coordB.y);
        rlVertex2f(vertA.x, vertB.y);
      }
      rlTexCoord2f(coordA.x, coordD.y);
      rlVertex2f(vertA.x, vertD.y);
      rlTexCoord2f(coordD.x, coordD.y);
      rlVertex2f(vertD.x, vertD.y);
      rlTexCoord2f(coordD.x, coordC.y);
      rlVertex2f(vertD.x, vertC.y);
      rlTexCoord2f(coordA.x, coordC.y);
      rlVertex2f(vertA.x, vertC.y);
    } else if (nPatchInfo.layout == NPATCH_THREE_PATCH_HORIZONTAL) {
      rlTexCoord2f(coordA.x, coordD.y);
      rlVertex2f(vertA.x, vertD.y);
      rlTexCoord2f(coordB.x, coordD.y);
      rlVertex2f(vertB.x, vertD.y);
      rlTexCoord2f(coordB.x, coordA.y);
      rlVertex2f(vertB.x, vertA.y);
      rlTexCoord2f(coordA.x, coordA.y);
      rlVertex2f(vertA.x, vertA.y);
      if (drawCenter) {
        rlTexCoord2f(coordB.x, coordD.y);
        rlVertex2f(vertB.x, vertD.y);
        rlTexCoord2f(coordC.x, coordD.y);
        rlVertex2f(vertC.x, vertD.y);
        rlTexCoord2f(coordC.x, coordA.y);
        rlVertex2f(vertC.x, vertA.y);
        rlTexCoord2f(coordB.x, coordA.y);
        rlVertex2f(vertB.x, vertA.y);
      }
      rlTexCoord2f(coordC.x, coordD.y);
      rlVertex2f(vertC.x, vertD.y);
      rlTexCoord2f(coordD.x, coordD.y);
      rlVertex2f(vertD.x, vertD.y);
      rlTexCoord2f(coordD.x, coordA.y);
      rlVertex2f(vertD.x, vertA.y);
      rlTexCoord2f(coordC.x, coordA.y);
      rlVertex2f(vertC.x, vertA.y);
    }
    rlEnd();
    rlPopMatrix();
    rlSetTexture(0);
  }
}

static inline void DrawLine3D(Vector3 startPos, Vector3 endPos, Color color);
static inline void DrawPoint3D(Vector3 position, Color color);
static inline void DrawCircle3D(Vector3 center, float radius, Vector3 rotationAxis,
                                float rotationAngle, Color color);
static inline void DrawTriangle3D(Vector3 v1, Vector3 v2, Vector3 v3, Color color);
static inline void DrawTriangleStrip3D(const Vector3 *points, int pointCount,
                                       Color color);
static inline void DrawCube(Vector3 position, float width, float height, float length,
                            Color color);
static inline void DrawCubeV(Vector3 position, Vector3 size, Color color);
static inline void DrawCubeWires(Vector3 position, float width, float height,
                                 float length, Color color);
static inline void DrawCubeWiresV(Vector3 position, Vector3 size, Color color);
static inline void DrawSphere(Vector3 centerPos, float radius, Color color);
static inline void DrawSphereEx(Vector3 centerPos, float radius, int rings, int slices,
                                Color color);
static inline void DrawSphereWires(Vector3 centerPos, float radius, int rings,
                                   int slices, Color color);
static inline void DrawCylinder(Vector3 position, float radiusTop, float radiusBottom,
                                float height, int sides, Color color);
static inline void DrawCylinderEx(Vector3 startPos, Vector3 endPos, float startRadius,
                                  float endRadius, int sides, Color color);
static inline void DrawCylinderWires(Vector3 position, float radiusTop,
                                     float radiusBottom, float height, int sides,
                                     Color color);
static inline void DrawCylinderWiresEx(Vector3 startPos, Vector3 endPos,
                                       float startRadius, float endRadius, int slices,
                                       Color color);
static inline void DrawCapsule(Vector3 startPos, Vector3 endPos, float radius,
                               int rings, int slices, Color color);
static inline void DrawCapsuleWires(Vector3 startPos, Vector3 endPos, float radius,
                                    int rings, int slices, Color color);
static inline void DrawPlane(Vector3 centerPos, Vector2 size, Color color);
static inline void DrawRay(Ray ray, Color color);
static inline void DrawGrid(int slices, float spacing);
static inline void DrawBoundingBox(BoundingBox box, Color color);

static inline void DrawLine3D(Vector3 startPos, Vector3 endPos, Color color) {
  rlBegin(RL_LINES);
  rlColor4ub(color.r, color.g, color.b, color.a);
  rlVertex3f(startPos.x, startPos.y, startPos.z);
  rlVertex3f(endPos.x, endPos.y, endPos.z);
  rlEnd();
}

static inline void DrawPoint3D(Vector3 position, Color color) {
  rlPushMatrix();
  rlTranslatef(position.x, position.y, position.z);
  rlBegin(RL_LINES);
  rlColor4ub(color.r, color.g, color.b, color.a);
  rlVertex3f(0.0f, 0.0f, 0.0f);
  rlVertex3f(0.0f, 0.0f, 0.1f);
  rlEnd();
  rlPopMatrix();
}

static inline void DrawCircle3D(Vector3 center, float radius, Vector3 rotationAxis,
                                float rotationAngle, Color color) {
  rlPushMatrix();
  rlTranslatef(center.x, center.y, center.z);
  rlRotatef(rotationAngle, rotationAxis.x, rotationAxis.y, rotationAxis.z);
  rlBegin(RL_LINES);
  for (int i = 0; i < 360; i += 10) {
    rlColor4ub(color.r, color.g, color.b, color.a);
    rlVertex3f(sin(DEG2RAD * i) * radius, cos(DEG2RAD * i) * radius, 0.0f);
    rlVertex3f(sin(DEG2RAD * (i + 10)) * radius, cos(DEG2RAD * (i + 10)) * radius,
               0.0f);
  }
  rlEnd();
  rlPopMatrix();
}

static inline void DrawTriangle3D(Vector3 v1, Vector3 v2, Vector3 v3, Color color) {
  rlBegin(RL_TRIANGLES);
  rlColor4ub(color.r, color.g, color.b, color.a);
  rlVertex3f(v1.x, v1.y, v1.z);
  rlVertex3f(v2.x, v2.y, v2.z);
  rlVertex3f(v3.x, v3.y, v3.z);
  rlEnd();
}

static inline void DrawTriangleStrip3D(const Vector3 *points, int pointCount,
                                       Color color) {
  if (pointCount < 3) {
    return;
  }
  rlBegin(RL_TRIANGLES);
  rlColor4ub(color.r, color.g, color.b, color.a);
  for (int i = 2; i < pointCount; i++) {
    if ((i % 2) == 0) {
      rlVertex3f(points[i].x, points[i].y, points[i].z);
      rlVertex3f(points[i - 2].x, points[i - 2].y, points[i - 2].z);
      rlVertex3f(points[i - 1].x, points[i - 1].y, points[i - 1].z);
    } else {
      rlVertex3f(points[i].x, points[i].y, points[i].z);
      rlVertex3f(points[i - 1].x, points[i - 1].y, points[i - 1].z);
      rlVertex3f(points[i - 2].x, points[i - 2].y, points[i - 2].z);
    }
  }
  rlEnd();
}

static inline void DrawCube(Vector3 position, float width, float height, float length,
                            Color color) {
  float x = 0.0f;
  float y = 0.0f;
  float z = 0.0f;
  rlPushMatrix();
  rlTranslatef(position.x, position.y, position.z);
  rlBegin(RL_TRIANGLES);
  rlColor4ub(color.r, color.g, color.b, color.a);
  rlVertex3f(x - width / 2, y - height / 2, z + length / 2);
  rlVertex3f(x + width / 2, y - height / 2, z + length / 2);
  rlVertex3f(x - width / 2, y + height / 2, z + length / 2);
  rlVertex3f(x + width / 2, y + height / 2, z + length / 2);
  rlVertex3f(x - width / 2, y + height / 2, z + length / 2);
  rlVertex3f(x + width / 2, y - height / 2, z + length / 2);
  rlVertex3f(x - width / 2, y - height / 2, z - length / 2);
  rlVertex3f(x - width / 2, y + height / 2, z - length / 2);
  rlVertex3f(x + width / 2, y - height / 2, z - length / 2);
  rlVertex3f(x + width / 2, y + height / 2, z - length / 2);
  rlVertex3f(x + width / 2, y - height / 2, z - length / 2);
  rlVertex3f(x - width / 2, y + height / 2, z - length / 2);
  rlVertex3f(x - width / 2, y + height / 2, z - length / 2);
  rlVertex3f(x - width / 2, y + height / 2, z + length / 2);
  rlVertex3f(x + width / 2, y + height / 2, z + length / 2);
  rlVertex3f(x + width / 2, y + height / 2, z - length / 2);
  rlVertex3f(x - width / 2, y + height / 2, z - length / 2);
  rlVertex3f(x + width / 2, y + height / 2, z + length / 2);
  rlVertex3f(x - width / 2, y - height / 2, z - length / 2);
  rlVertex3f(x + width / 2, y - height / 2, z + length / 2);
  rlVertex3f(x - width / 2, y - height / 2, z + length / 2);
  rlVertex3f(x + width / 2, y - height / 2, z - length / 2);
  rlVertex3f(x + width / 2, y - height / 2, z + length / 2);
  rlVertex3f(x - width / 2, y - height / 2, z - length / 2);
  rlVertex3f(x + width / 2, y - height / 2, z - length / 2);
  rlVertex3f(x + width / 2, y + height / 2, z - length / 2);
  rlVertex3f(x + width / 2, y + height / 2, z + length / 2);
  rlVertex3f(x + width / 2, y - height / 2, z + length / 2);
  rlVertex3f(x + width / 2, y - height / 2, z - length / 2);
  rlVertex3f(x + width / 2, y + height / 2, z + length / 2);
  rlVertex3f(x - width / 2, y - height / 2, z - length / 2);
  rlVertex3f(x - width / 2, y + height / 2, z + length / 2);
  rlVertex3f(x - width / 2, y + height / 2, z - length / 2);
  rlVertex3f(x - width / 2, y - height / 2, z + length / 2);
  rlVertex3f(x - width / 2, y + height / 2, z + length / 2);
  rlVertex3f(x - width / 2, y - height / 2, z - length / 2);
  rlEnd();
  rlPopMatrix();
}

static inline void DrawCubeV(Vector3 position, Vector3 size, Color color) {
  DrawCube(position, size.x, size.y, size.z, color);
}

static inline void DrawCubeWires(Vector3 position, float width, float height,
                                 float length, Color color) {
  float x = 0.0f;
  float y = 0.0f;
  float z = 0.0f;
  rlPushMatrix();
  rlTranslatef(position.x, position.y, position.z);
  rlBegin(RL_LINES);
  rlColor4ub(color.r, color.g, color.b, color.a);
  rlVertex3f(x - width / 2, y - height / 2, z + length / 2);
  rlVertex3f(x + width / 2, y - height / 2, z + length / 2);
  rlVertex3f(x + width / 2, y - height / 2, z + length / 2);
  rlVertex3f(x + width / 2, y + height / 2, z + length / 2);
  rlVertex3f(x + width / 2, y + height / 2, z + length / 2);
  rlVertex3f(x - width / 2, y + height / 2, z + length / 2);
  rlVertex3f(x - width / 2, y + height / 2, z + length / 2);
  rlVertex3f(x - width / 2, y - height / 2, z + length / 2);
  rlVertex3f(x - width / 2, y - height / 2, z - length / 2);
  rlVertex3f(x + width / 2, y - height / 2, z - length / 2);
  rlVertex3f(x + width / 2, y - height / 2, z - length / 2);
  rlVertex3f(x + width / 2, y + height / 2, z - length / 2);
  rlVertex3f(x + width / 2, y + height / 2, z - length / 2);
  rlVertex3f(x - width / 2, y + height / 2, z - length / 2);
  rlVertex3f(x - width / 2, y + height / 2, z - length / 2);
  rlVertex3f(x - width / 2, y - height / 2, z - length / 2);
  rlVertex3f(x - width / 2, y + height / 2, z + length / 2);
  rlVertex3f(x - width / 2, y + height / 2, z - length / 2);
  rlVertex3f(x + width / 2, y + height / 2, z + length / 2);
  rlVertex3f(x + width / 2, y + height / 2, z - length / 2);
  rlVertex3f(x - width / 2, y - height / 2, z + length / 2);
  rlVertex3f(x - width / 2, y - height / 2, z - length / 2);
  rlVertex3f(x + width / 2, y - height / 2, z + length / 2);
  rlVertex3f(x + width / 2, y - height / 2, z - length / 2);
  rlEnd();
  rlPopMatrix();
}

static inline void DrawCubeWiresV(Vector3 position, Vector3 size, Color color) {
  DrawCubeWires(position, size.x, size.y, size.z, color);
}

static inline void DrawSphere(Vector3 centerPos, float radius, Color color) {
  DrawSphereEx(centerPos, radius, 16, 16, color);
}

static inline void DrawSphereEx(Vector3 centerPos, float radius, int rings, int slices,
                                Color color) {
  rlPushMatrix();
  rlTranslatef(centerPos.x, centerPos.y, centerPos.z);
  rlScalef(radius, radius, radius);
  rlBegin(RL_TRIANGLES);
  rlColor4ub(color.r, color.g, color.b, color.a);
  float ringangle = DEG2RAD * (180.0f / rings);
  float sliceangle = DEG2RAD * (360.0f / slices);
  float cosring = cos(ringangle);
  float sinring = sin(ringangle);
  float cosslice = cos(sliceangle);
  float sinslice = sin(sliceangle);
  Vector3 vertices[4] = {0};
  vertices[2] = (Vector3){0, 1, 0};
  vertices[3] = (Vector3){sinring, cosring, 0};
  for (int i = 0; i < rings; i++) {
    for (int j = 0; j < slices; j++) {
      vertices[0] = vertices[2];
      vertices[1] = vertices[3];
      vertices[2] =
          (Vector3){cosslice * vertices[2].x - sinslice * vertices[2].z, vertices[2].y,
                    sinslice * vertices[2].x + cosslice * vertices[2].z};
      vertices[3] =
          (Vector3){cosslice * vertices[3].x - sinslice * vertices[3].z, vertices[3].y,
                    sinslice * vertices[3].x + cosslice * vertices[3].z};
      rlVertex3f(vertices[0].x, vertices[0].y, vertices[0].z);
      rlVertex3f(vertices[3].x, vertices[3].y, vertices[3].z);
      rlVertex3f(vertices[1].x, vertices[1].y, vertices[1].z);
      rlVertex3f(vertices[0].x, vertices[0].y, vertices[0].z);
      rlVertex3f(vertices[2].x, vertices[2].y, vertices[2].z);
      rlVertex3f(vertices[3].x, vertices[3].y, vertices[3].z);
    }
    vertices[2] = vertices[3];
    vertices[3] =
        (Vector3){cosring * vertices[3].x + sinring * vertices[3].y,
                  -sinring * vertices[3].x + cosring * vertices[3].y, vertices[3].z};
  }
  rlEnd();
  rlPopMatrix();
}

static inline void DrawSphereWires(Vector3 centerPos, float radius, int rings,
                                   int slices, Color color) {
  rlPushMatrix();
  rlTranslatef(centerPos.x, centerPos.y, centerPos.z);
  rlScalef(radius, radius, radius);
  rlBegin(RL_LINES);
  rlColor4ub(color.r, color.g, color.b, color.a);
  float ringangle = DEG2RAD * (180.0f / rings);
  float sliceangle = DEG2RAD * (360.0f / slices);
  float cosring = cos(ringangle);
  float sinring = sin(ringangle);
  float cosslice = cos(sliceangle);
  float sinslice = sin(sliceangle);
  Vector3 vertices[4] = {0};
  vertices[2] = (Vector3){0, 1, 0};
  vertices[3] = (Vector3){sinring, cosring, 0};
  for (int i = 0; i < rings; i++) {
    for (int j = 0; j < slices; j++) {
      vertices[0] = vertices[2];
      vertices[1] = vertices[3];
      vertices[2] =
          (Vector3){cosslice * vertices[2].x - sinslice * vertices[2].z, vertices[2].y,
                    sinslice * vertices[2].x + cosslice * vertices[2].z};
      vertices[3] =
          (Vector3){cosslice * vertices[3].x - sinslice * vertices[3].z, vertices[3].y,
                    sinslice * vertices[3].x + cosslice * vertices[3].z};
      rlVertex3f(vertices[0].x, vertices[0].y, vertices[0].z);
      rlVertex3f(vertices[1].x, vertices[1].y, vertices[1].z);
      rlVertex3f(vertices[0].x, vertices[0].y, vertices[0].z);
      rlVertex3f(vertices[2].x, vertices[2].y, vertices[2].z);
      rlVertex3f(vertices[0].x, vertices[0].y, vertices[0].z);
      rlVertex3f(vertices[3].x, vertices[3].y, vertices[3].z);
    }
    vertices[2] = vertices[3];
    vertices[3] =
        (Vector3){cosring * vertices[3].x + sinring * vertices[3].y,
                  -sinring * vertices[3].x + cosring * vertices[3].y, vertices[3].z};
  }
  rlEnd();
  rlPopMatrix();
}

static inline void DrawCylinder(Vector3 position, float radiusTop, float radiusBottom,
                                float height, int sides, Color color) {
  if (sides < 3) {
    sides = 3;
  }
  const float angleStep = 360.0f / sides;
  rlPushMatrix();
  rlTranslatef(position.x, position.y, position.z);
  rlBegin(RL_TRIANGLES);
  rlColor4ub(color.r, color.g, color.b, color.a);
  if (radiusTop > 0) {
    for (int i = 0; i < sides; i++) {
      rlVertex3f(sin(DEG2RAD * i * angleStep) * radiusBottom, 0,
                 cos(DEG2RAD * i * angleStep) * radiusBottom);
      rlVertex3f(sin(DEG2RAD * (i + 1) * angleStep) * radiusBottom, 0,
                 cos(DEG2RAD * (i + 1) * angleStep) * radiusBottom);
      rlVertex3f(sin(DEG2RAD * (i + 1) * angleStep) * radiusTop, height,
                 cos(DEG2RAD * (i + 1) * angleStep) * radiusTop);
      rlVertex3f(sin(DEG2RAD * i * angleStep) * radiusTop, height,
                 cos(DEG2RAD * i * angleStep) * radiusTop);
      rlVertex3f(sin(DEG2RAD * i * angleStep) * radiusBottom, 0,
                 cos(DEG2RAD * i * angleStep) * radiusBottom);
      rlVertex3f(sin(DEG2RAD * (i + 1) * angleStep) * radiusTop, height,
                 cos(DEG2RAD * (i + 1) * angleStep) * radiusTop);
    }
    for (int i = 0; i < sides; i++) {
      rlVertex3f(0, height, 0);
      rlVertex3f(sin(DEG2RAD * i * angleStep) * radiusTop, height,
                 cos(DEG2RAD * i * angleStep) * radiusTop);
      rlVertex3f(sin(DEG2RAD * (i + 1) * angleStep) * radiusTop, height,
                 cos(DEG2RAD * (i + 1) * angleStep) * radiusTop);
    }
  } else {
    for (int i = 0; i < sides; i++) {
      rlVertex3f(0, height, 0);
      rlVertex3f(sin(DEG2RAD * i * angleStep) * radiusBottom, 0,
                 cos(DEG2RAD * i * angleStep) * radiusBottom);
      rlVertex3f(sin(DEG2RAD * (i + 1) * angleStep) * radiusBottom, 0,
                 cos(DEG2RAD * (i + 1) * angleStep) * radiusBottom);
    }
  }
  for (int i = 0; i < sides; i++) {
    rlVertex3f(0, 0, 0);
    rlVertex3f(sin(DEG2RAD * (i + 1) * angleStep) * radiusBottom, 0,
               cos(DEG2RAD * (i + 1) * angleStep) * radiusBottom);
    rlVertex3f(sin(DEG2RAD * i * angleStep) * radiusBottom, 0,
               cos(DEG2RAD * i * angleStep) * radiusBottom);
  }
  rlEnd();
  rlPopMatrix();
}

static inline void DrawCylinderEx(Vector3 startPos, Vector3 endPos, float startRadius,
                                  float endRadius, int sides, Color color) {
  if (sides < 3) {
    sides = 3;
  }
  Vector3 direction = {endPos.x - startPos.x, endPos.y - startPos.y,
                       endPos.z - startPos.z};
  if ((direction.x == 0) && (direction.y == 0) && (direction.z == 0)) {
    return;
  }
  Vector3 b1 = zr_Vector3Normalize(zr_Vector3Perpendicular(direction));
  Vector3 b2 = zr_Vector3Normalize(zr_Vector3CrossProduct(b1, direction));
  float baseAngle = (2.0f * PI) / sides;
  rlBegin(RL_TRIANGLES);
  rlColor4ub(color.r, color.g, color.b, color.a);
  for (int i = 0; i < sides; i++) {
    float s1 = sin(baseAngle * (i + 0)) * startRadius;
    float c1 = cos(baseAngle * (i + 0)) * startRadius;
    Vector3 w1 = {startPos.x + s1 * b1.x + c1 * b2.x,
                  startPos.y + s1 * b1.y + c1 * b2.y,
                  startPos.z + s1 * b1.z + c1 * b2.z};
    float s2 = sin(baseAngle * (i + 1)) * startRadius;
    float c2 = cos(baseAngle * (i + 1)) * startRadius;
    Vector3 w2 = {startPos.x + s2 * b1.x + c2 * b2.x,
                  startPos.y + s2 * b1.y + c2 * b2.y,
                  startPos.z + s2 * b1.z + c2 * b2.z};
    float s3 = sin(baseAngle * (i + 0)) * endRadius;
    float c3 = cos(baseAngle * (i + 0)) * endRadius;
    Vector3 w3 = {endPos.x + s3 * b1.x + c3 * b2.x, endPos.y + s3 * b1.y + c3 * b2.y,
                  endPos.z + s3 * b1.z + c3 * b2.z};
    float s4 = sin(baseAngle * (i + 1)) * endRadius;
    float c4 = cos(baseAngle * (i + 1)) * endRadius;
    Vector3 w4 = {endPos.x + s4 * b1.x + c4 * b2.x, endPos.y + s4 * b1.y + c4 * b2.y,
                  endPos.z + s4 * b1.z + c4 * b2.z};
    if (startRadius > 0) {
      rlVertex3f(startPos.x, startPos.y, startPos.z);
      rlVertex3f(w2.x, w2.y, w2.z);
      rlVertex3f(w1.x, w1.y, w1.z);
    }
    rlVertex3f(w1.x, w1.y, w1.z);
    rlVertex3f(w2.x, w2.y, w2.z);
    rlVertex3f(w3.x, w3.y, w3.z);
    rlVertex3f(w2.x, w2.y, w2.z);
    rlVertex3f(w4.x, w4.y, w4.z);
    rlVertex3f(w3.x, w3.y, w3.z);
    if (endRadius > 0) {
      rlVertex3f(endPos.x, endPos.y, endPos.z);
      rlVertex3f(w3.x, w3.y, w3.z);
      rlVertex3f(w4.x, w4.y, w4.z);
    }
  }
  rlEnd();
}

static inline void DrawCylinderWires(Vector3 position, float radiusTop,
                                     float radiusBottom, float height, int sides,
                                     Color color) {
  if (sides < 3) {
    sides = 3;
  }
  const float angleStep = 360.0f / sides;
  rlPushMatrix();
  rlTranslatef(position.x, position.y, position.z);
  rlBegin(RL_LINES);
  rlColor4ub(color.r, color.g, color.b, color.a);
  for (int i = 0; i < sides; i++) {
    rlVertex3f(sin(DEG2RAD * i * angleStep) * radiusBottom, 0,
               cos(DEG2RAD * i * angleStep) * radiusBottom);
    rlVertex3f(sin(DEG2RAD * (i + 1) * angleStep) * radiusBottom, 0,
               cos(DEG2RAD * (i + 1) * angleStep) * radiusBottom);
    rlVertex3f(sin(DEG2RAD * (i + 1) * angleStep) * radiusBottom, 0,
               cos(DEG2RAD * (i + 1) * angleStep) * radiusBottom);
    rlVertex3f(sin(DEG2RAD * (i + 1) * angleStep) * radiusTop, height,
               cos(DEG2RAD * (i + 1) * angleStep) * radiusTop);
    rlVertex3f(sin(DEG2RAD * (i + 1) * angleStep) * radiusTop, height,
               cos(DEG2RAD * (i + 1) * angleStep) * radiusTop);
    rlVertex3f(sin(DEG2RAD * i * angleStep) * radiusTop, height,
               cos(DEG2RAD * i * angleStep) * radiusTop);
    rlVertex3f(sin(DEG2RAD * i * angleStep) * radiusTop, height,
               cos(DEG2RAD * i * angleStep) * radiusTop);
    rlVertex3f(sin(DEG2RAD * i * angleStep) * radiusBottom, 0,
               cos(DEG2RAD * i * angleStep) * radiusBottom);
  }
  rlEnd();
  rlPopMatrix();
}

static inline void DrawCylinderWiresEx(Vector3 startPos, Vector3 endPos,
                                       float startRadius, float endRadius, int slices,
                                       Color color) {
  if (slices < 3) {
    slices = 3;
  }
  Vector3 direction = {endPos.x - startPos.x, endPos.y - startPos.y,
                       endPos.z - startPos.z};
  if ((direction.x == 0) && (direction.y == 0) && (direction.z == 0)) {
    return;
  }
  Vector3 b1 = zr_Vector3Normalize(zr_Vector3Perpendicular(direction));
  Vector3 b2 = zr_Vector3Normalize(zr_Vector3CrossProduct(b1, direction));
  float baseAngle = (2.0f * PI) / slices;
  rlBegin(RL_LINES);
  rlColor4ub(color.r, color.g, color.b, color.a);
  for (int i = 0; i < slices; i++) {
    float s1 = sin(baseAngle * (i + 0)) * startRadius;
    float c1 = cos(baseAngle * (i + 0)) * startRadius;
    Vector3 w1 = {startPos.x + s1 * b1.x + c1 * b2.x,
                  startPos.y + s1 * b1.y + c1 * b2.y,
                  startPos.z + s1 * b1.z + c1 * b2.z};
    float s2 = sin(baseAngle * (i + 1)) * startRadius;
    float c2 = cos(baseAngle * (i + 1)) * startRadius;
    Vector3 w2 = {startPos.x + s2 * b1.x + c2 * b2.x,
                  startPos.y + s2 * b1.y + c2 * b2.y,
                  startPos.z + s2 * b1.z + c2 * b2.z};
    float s3 = sin(baseAngle * (i + 0)) * endRadius;
    float c3 = cos(baseAngle * (i + 0)) * endRadius;
    Vector3 w3 = {endPos.x + s3 * b1.x + c3 * b2.x, endPos.y + s3 * b1.y + c3 * b2.y,
                  endPos.z + s3 * b1.z + c3 * b2.z};
    float s4 = sin(baseAngle * (i + 1)) * endRadius;
    float c4 = cos(baseAngle * (i + 1)) * endRadius;
    Vector3 w4 = {endPos.x + s4 * b1.x + c4 * b2.x, endPos.y + s4 * b1.y + c4 * b2.y,
                  endPos.z + s4 * b1.z + c4 * b2.z};
    rlVertex3f(w1.x, w1.y, w1.z);
    rlVertex3f(w2.x, w2.y, w2.z);
    rlVertex3f(w1.x, w1.y, w1.z);
    rlVertex3f(w3.x, w3.y, w3.z);
    rlVertex3f(w3.x, w3.y, w3.z);
    rlVertex3f(w4.x, w4.y, w4.z);
  }
  rlEnd();
}

static inline void DrawCapsule(Vector3 startPos, Vector3 endPos, float radius,
                               int rings, int slices, Color color) {
  if (slices < 3) {
    slices = 3;
  }
  if (rings < 1) {
    rings = 1;
  }
  Vector3 direction = {endPos.x - startPos.x, endPos.y - startPos.y,
                       endPos.z - startPos.z};
  bool sphereCase = (direction.x == 0) && (direction.y == 0) && (direction.z == 0);
  if (sphereCase) {
    direction = (Vector3){0.0f, 1.0f, 0.0f};
  }
  Vector3 b0 = zr_Vector3Normalize(direction);
  Vector3 b1 = zr_Vector3Normalize(zr_Vector3Perpendicular(direction));
  Vector3 b2 = zr_Vector3Normalize(zr_Vector3CrossProduct(b1, direction));
  Vector3 capCenter = endPos;
  float baseSliceAngle = (2.0f * PI) / slices;
  float baseRingAngle = PI * 0.5f / rings;
  rlBegin(RL_TRIANGLES);
  rlColor4ub(color.r, color.g, color.b, color.a);
  for (int c = 0; c < 2; c++) {
    for (int i = 0; i < rings; i++) {
      for (int j = 0; j < slices; j++) {
        float ringSin1 = sin(baseSliceAngle * (j + 0)) * cos(baseRingAngle * (i + 0));
        float ringCos1 = cos(baseSliceAngle * (j + 0)) * cos(baseRingAngle * (i + 0));
        Vector3 w1 = (Vector3){capCenter.x + (sin(baseRingAngle * (i + 0)) * b0.x +
                                              ringSin1 * b1.x + ringCos1 * b2.x) *
                                                 radius,
                               capCenter.y + (sin(baseRingAngle * (i + 0)) * b0.y +
                                              ringSin1 * b1.y + ringCos1 * b2.y) *
                                                 radius,
                               capCenter.z + (sin(baseRingAngle * (i + 0)) * b0.z +
                                              ringSin1 * b1.z + ringCos1 * b2.z) *
                                                 radius};
        float ringSin2 = sin(baseSliceAngle * (j + 1)) * cos(baseRingAngle * (i + 0));
        float ringCos2 = cos(baseSliceAngle * (j + 1)) * cos(baseRingAngle * (i + 0));
        Vector3 w2 = (Vector3){capCenter.x + (sin(baseRingAngle * (i + 0)) * b0.x +
                                              ringSin2 * b1.x + ringCos2 * b2.x) *
                                                 radius,
                               capCenter.y + (sin(baseRingAngle * (i + 0)) * b0.y +
                                              ringSin2 * b1.y + ringCos2 * b2.y) *
                                                 radius,
                               capCenter.z + (sin(baseRingAngle * (i + 0)) * b0.z +
                                              ringSin2 * b1.z + ringCos2 * b2.z) *
                                                 radius};
        float ringSin3 = sin(baseSliceAngle * (j + 0)) * cos(baseRingAngle * (i + 1));
        float ringCos3 = cos(baseSliceAngle * (j + 0)) * cos(baseRingAngle * (i + 1));
        Vector3 w3 = (Vector3){capCenter.x + (sin(baseRingAngle * (i + 1)) * b0.x +
                                              ringSin3 * b1.x + ringCos3 * b2.x) *
                                                 radius,
                               capCenter.y + (sin(baseRingAngle * (i + 1)) * b0.y +
                                              ringSin3 * b1.y + ringCos3 * b2.y) *
                                                 radius,
                               capCenter.z + (sin(baseRingAngle * (i + 1)) * b0.z +
                                              ringSin3 * b1.z + ringCos3 * b2.z) *
                                                 radius};
        float ringSin4 = sin(baseSliceAngle * (j + 1)) * cos(baseRingAngle * (i + 1));
        float ringCos4 = cos(baseSliceAngle * (j + 1)) * cos(baseRingAngle * (i + 1));
        Vector3 w4 = (Vector3){capCenter.x + (sin(baseRingAngle * (i + 1)) * b0.x +
                                              ringSin4 * b1.x + ringCos4 * b2.x) *
                                                 radius,
                               capCenter.y + (sin(baseRingAngle * (i + 1)) * b0.y +
                                              ringSin4 * b1.y + ringCos4 * b2.y) *
                                                 radius,
                               capCenter.z + (sin(baseRingAngle * (i + 1)) * b0.z +
                                              ringSin4 * b1.z + ringCos4 * b2.z) *
                                                 radius};
        if (c == 0) {
          rlVertex3f(w1.x, w1.y, w1.z);
          rlVertex3f(w2.x, w2.y, w2.z);
          rlVertex3f(w3.x, w3.y, w3.z);
          rlVertex3f(w2.x, w2.y, w2.z);
          rlVertex3f(w4.x, w4.y, w4.z);
          rlVertex3f(w3.x, w3.y, w3.z);
        } else {
          rlVertex3f(w1.x, w1.y, w1.z);
          rlVertex3f(w3.x, w3.y, w3.z);
          rlVertex3f(w2.x, w2.y, w2.z);
          rlVertex3f(w2.x, w2.y, w2.z);
          rlVertex3f(w3.x, w3.y, w3.z);
          rlVertex3f(w4.x, w4.y, w4.z);
        }
      }
    }
    capCenter = startPos;
    b0 = zr_Vector3Scale(b0, -1.0f);
  }
  if (!sphereCase) {
    for (int j = 0; j < slices; j++) {
      float ringSin1 = sin(baseSliceAngle * (j + 0)) * radius;
      float ringCos1 = cos(baseSliceAngle * (j + 0)) * radius;
      Vector3 w1 = {startPos.x + ringSin1 * b1.x + ringCos1 * b2.x,
                    startPos.y + ringSin1 * b1.y + ringCos1 * b2.y,
                    startPos.z + ringSin1 * b1.z + ringCos1 * b2.z};
      float ringSin2 = sin(baseSliceAngle * (j + 1)) * radius;
      float ringCos2 = cos(baseSliceAngle * (j + 1)) * radius;
      Vector3 w2 = {startPos.x + ringSin2 * b1.x + ringCos2 * b2.x,
                    startPos.y + ringSin2 * b1.y + ringCos2 * b2.y,
                    startPos.z + ringSin2 * b1.z + ringCos2 * b2.z};
      float ringSin3 = sin(baseSliceAngle * (j + 0)) * radius;
      float ringCos3 = cos(baseSliceAngle * (j + 0)) * radius;
      Vector3 w3 = {endPos.x + ringSin3 * b1.x + ringCos3 * b2.x,
                    endPos.y + ringSin3 * b1.y + ringCos3 * b2.y,
                    endPos.z + ringSin3 * b1.z + ringCos3 * b2.z};
      float ringSin4 = sin(baseSliceAngle * (j + 1)) * radius;
      float ringCos4 = cos(baseSliceAngle * (j + 1)) * radius;
      Vector3 w4 = {endPos.x + ringSin4 * b1.x + ringCos4 * b2.x,
                    endPos.y + ringSin4 * b1.y + ringCos4 * b2.y,
                    endPos.z + ringSin4 * b1.z + ringCos4 * b2.z};
      rlVertex3f(w1.x, w1.y, w1.z);
      rlVertex3f(w2.x, w2.y, w2.z);
      rlVertex3f(w3.x, w3.y, w3.z);
      rlVertex3f(w2.x, w2.y, w2.z);
      rlVertex3f(w4.x, w4.y, w4.z);
      rlVertex3f(w3.x, w3.y, w3.z);
    }
  }
  rlEnd();
}

static inline void DrawCapsuleWires(Vector3 startPos, Vector3 endPos, float radius,
                                    int rings, int slices, Color color) {
  if (slices < 3) {
    slices = 3;
  }
  if (rings < 1) {
    rings = 1;
  }
  Vector3 direction = {endPos.x - startPos.x, endPos.y - startPos.y,
                       endPos.z - startPos.z};
  bool sphereCase = (direction.x == 0) && (direction.y == 0) && (direction.z == 0);
  if (sphereCase) {
    direction = (Vector3){0.0f, 1.0f, 0.0f};
  }
  Vector3 b0 = zr_Vector3Normalize(direction);
  Vector3 b1 = zr_Vector3Normalize(zr_Vector3Perpendicular(direction));
  Vector3 b2 = zr_Vector3Normalize(zr_Vector3CrossProduct(b1, direction));
  Vector3 capCenter = endPos;
  float baseSliceAngle = (2.0f * PI) / slices;
  float baseRingAngle = PI * 0.5f / rings;
  rlBegin(RL_LINES);
  rlColor4ub(color.r, color.g, color.b, color.a);
  for (int c = 0; c < 2; c++) {
    for (int i = 0; i < rings; i++) {
      for (int j = 0; j < slices; j++) {
        float ringSin1 = sin(baseSliceAngle * (j + 0)) * cos(baseRingAngle * (i + 0));
        float ringCos1 = cos(baseSliceAngle * (j + 0)) * cos(baseRingAngle * (i + 0));
        Vector3 w1 = (Vector3){capCenter.x + (sin(baseRingAngle * (i + 0)) * b0.x +
                                              ringSin1 * b1.x + ringCos1 * b2.x) *
                                                 radius,
                               capCenter.y + (sin(baseRingAngle * (i + 0)) * b0.y +
                                              ringSin1 * b1.y + ringCos1 * b2.y) *
                                                 radius,
                               capCenter.z + (sin(baseRingAngle * (i + 0)) * b0.z +
                                              ringSin1 * b1.z + ringCos1 * b2.z) *
                                                 radius};
        float ringSin2 = sin(baseSliceAngle * (j + 1)) * cos(baseRingAngle * (i + 0));
        float ringCos2 = cos(baseSliceAngle * (j + 1)) * cos(baseRingAngle * (i + 0));
        Vector3 w2 = (Vector3){capCenter.x + (sin(baseRingAngle * (i + 0)) * b0.x +
                                              ringSin2 * b1.x + ringCos2 * b2.x) *
                                                 radius,
                               capCenter.y + (sin(baseRingAngle * (i + 0)) * b0.y +
                                              ringSin2 * b1.y + ringCos2 * b2.y) *
                                                 radius,
                               capCenter.z + (sin(baseRingAngle * (i + 0)) * b0.z +
                                              ringSin2 * b1.z + ringCos2 * b2.z) *
                                                 radius};
        float ringSin3 = sin(baseSliceAngle * (j + 0)) * cos(baseRingAngle * (i + 1));
        float ringCos3 = cos(baseSliceAngle * (j + 0)) * cos(baseRingAngle * (i + 1));
        Vector3 w3 = (Vector3){capCenter.x + (sin(baseRingAngle * (i + 1)) * b0.x +
                                              ringSin3 * b1.x + ringCos3 * b2.x) *
                                                 radius,
                               capCenter.y + (sin(baseRingAngle * (i + 1)) * b0.y +
                                              ringSin3 * b1.y + ringCos3 * b2.y) *
                                                 radius,
                               capCenter.z + (sin(baseRingAngle * (i + 1)) * b0.z +
                                              ringSin3 * b1.z + ringCos3 * b2.z) *
                                                 radius};
        float ringSin4 = sin(baseSliceAngle * (j + 1)) * cos(baseRingAngle * (i + 1));
        float ringCos4 = cos(baseSliceAngle * (j + 1)) * cos(baseRingAngle * (i + 1));
        Vector3 w4 = (Vector3){capCenter.x + (sin(baseRingAngle * (i + 1)) * b0.x +
                                              ringSin4 * b1.x + ringCos4 * b2.x) *
                                                 radius,
                               capCenter.y + (sin(baseRingAngle * (i + 1)) * b0.y +
                                              ringSin4 * b1.y + ringCos4 * b2.y) *
                                                 radius,
                               capCenter.z + (sin(baseRingAngle * (i + 1)) * b0.z +
                                              ringSin4 * b1.z + ringCos4 * b2.z) *
                                                 radius};
        rlVertex3f(w1.x, w1.y, w1.z);
        rlVertex3f(w2.x, w2.y, w2.z);
        rlVertex3f(w2.x, w2.y, w2.z);
        rlVertex3f(w3.x, w3.y, w3.z);
        rlVertex3f(w1.x, w1.y, w1.z);
        rlVertex3f(w3.x, w3.y, w3.z);
        rlVertex3f(w2.x, w2.y, w2.z);
        rlVertex3f(w4.x, w4.y, w4.z);
        rlVertex3f(w3.x, w3.y, w3.z);
        rlVertex3f(w4.x, w4.y, w4.z);
      }
    }
    capCenter = startPos;
    b0 = zr_Vector3Scale(b0, -1.0f);
  }
  if (!sphereCase) {
    for (int j = 0; j < slices; j++) {
      float ringSin1 = sin(baseSliceAngle * (j + 0)) * radius;
      float ringCos1 = cos(baseSliceAngle * (j + 0)) * radius;
      Vector3 w1 = {startPos.x + ringSin1 * b1.x + ringCos1 * b2.x,
                    startPos.y + ringSin1 * b1.y + ringCos1 * b2.y,
                    startPos.z + ringSin1 * b1.z + ringCos1 * b2.z};
      float ringSin2 = sin(baseSliceAngle * (j + 1)) * radius;
      float ringCos2 = cos(baseSliceAngle * (j + 1)) * radius;
      Vector3 w2 = {startPos.x + ringSin2 * b1.x + ringCos2 * b2.x,
                    startPos.y + ringSin2 * b1.y + ringCos2 * b2.y,
                    startPos.z + ringSin2 * b1.z + ringCos2 * b2.z};
      float ringSin3 = sin(baseSliceAngle * (j + 0)) * radius;
      float ringCos3 = cos(baseSliceAngle * (j + 0)) * radius;
      Vector3 w3 = {endPos.x + ringSin3 * b1.x + ringCos3 * b2.x,
                    endPos.y + ringSin3 * b1.y + ringCos3 * b2.y,
                    endPos.z + ringSin3 * b1.z + ringCos3 * b2.z};
      float ringSin4 = sin(baseSliceAngle * (j + 1)) * radius;
      float ringCos4 = cos(baseSliceAngle * (j + 1)) * radius;
      Vector3 w4 = {endPos.x + ringSin4 * b1.x + ringCos4 * b2.x,
                    endPos.y + ringSin4 * b1.y + ringCos4 * b2.y,
                    endPos.z + ringSin4 * b1.z + ringCos4 * b2.z};
      rlVertex3f(w1.x, w1.y, w1.z);
      rlVertex3f(w3.x, w3.y, w3.z);
      rlVertex3f(w2.x, w2.y, w2.z);
      rlVertex3f(w4.x, w4.y, w4.z);
      rlVertex3f(w2.x, w2.y, w2.z);
      rlVertex3f(w3.x, w3.y, w3.z);
    }
  }
  rlEnd();
}

static inline void DrawPlane(Vector3 centerPos, Vector2 size, Color color) {
  rlPushMatrix();
  rlTranslatef(centerPos.x, centerPos.y, centerPos.z);
  rlScalef(size.x, 1.0f, size.y);
  rlBegin(RL_QUADS);
  rlColor4ub(color.r, color.g, color.b, color.a);
  rlVertex3f(-0.5f, 0.0f, -0.5f);
  rlVertex3f(-0.5f, 0.0f, 0.5f);
  rlVertex3f(0.5f, 0.0f, 0.5f);
  rlVertex3f(0.5f, 0.0f, -0.5f);
  rlEnd();
  rlPopMatrix();
}

static inline void DrawRay(Ray ray, Color color) {
  float scale = 10000;
  rlBegin(RL_LINES);
  rlColor4ub(color.r, color.g, color.b, color.a);
  rlColor4ub(color.r, color.g, color.b, color.a);
  rlVertex3f(ray.position.x, ray.position.y, ray.position.z);
  rlVertex3f(ray.position.x + ray.direction.x * scale,
             ray.position.y + ray.direction.y * scale,
             ray.position.z + ray.direction.z * scale);
  rlEnd();
}

static inline void DrawGrid(int slices, float spacing) {
  int halfSlices = slices / 2;
  rlBegin(RL_LINES);
  for (int i = -halfSlices; i <= halfSlices; i++) {
    if (i == 0) {
      rlColor3f(0.5f, 0.5f, 0.5f);
    } else {
      rlColor3f(0.75f, 0.75f, 0.75f);
    }
    rlVertex3f((float)i * spacing, 0.0f, (float)-halfSlices * spacing);
    rlVertex3f((float)i * spacing, 0.0f, (float)halfSlices * spacing);
    rlVertex3f((float)-halfSlices * spacing, 0.0f, (float)i * spacing);
    rlVertex3f((float)halfSlices * spacing, 0.0f, (float)i * spacing);
  }
  rlEnd();
}

static inline void DrawBoundingBox(BoundingBox box, Color color) {
  Vector3 size = {0};
  size.x = fabs(box.max.x - box.min.x);
  size.y = fabs(box.max.y - box.min.y);
  size.z = fabs(box.max.z - box.min.z);
  Vector3 center = {box.min.x + size.x / 2.0f, box.min.y + size.y / 2.0f,
                    box.min.z + size.z / 2.0f};
  DrawCubeWires(center, size.x, size.y, size.z, color);
}

static inline void DrawTextEx(Font font, const char *text, Vector2 position,
                              float fontSize, float spacing, Color tint);
static inline void DrawTextPro(Font font, const char *text, Vector2 position,
                               Vector2 origin, float rotation, float fontSize,
                               float spacing, Color tint);
static inline void DrawTextCodepoint(Font font, int codepoint, Vector2 position,
                                     float fontSize, Color tint);
static inline void DrawTextCodepoints(Font font, const int *codepoints,
                                      int codepointCount, Vector2 position,
                                      float fontSize, float spacing, Color tint);

static inline void DrawTextEx(Font font, const char *text, Vector2 position,
                              float fontSize, float spacing, Color tint) {
  if (font.texture.id == 0) {
    return;
  }
  int size = TextLength(text);
  float textOffsetY = 0;
  float textOffsetX = 0.0f;
  float scaleFactor = fontSize / font.baseSize;
  for (int i = 0; i < size;) {
    int codepointByteCount = 0;
    int codepoint = GetCodepointNext(&text[i], &codepointByteCount);
    int index = GetGlyphIndex(font, codepoint);
    if (codepoint == '\n') {
      textOffsetY += (fontSize + textLineSpacing);
      textOffsetX = 0.0f;
    } else {
      if ((codepoint != ' ') && (codepoint != '\t')) {
        DrawTextCodepoint(font, codepoint,
                          (Vector2){position.x + textOffsetX, position.y + textOffsetY},
                          fontSize, tint);
      }
      if (font.glyphs[index].advanceX == 0) {
        textOffsetX += (font.recs[index].width * scaleFactor + spacing);
      } else {
        textOffsetX += ((float)font.glyphs[index].advanceX * scaleFactor + spacing);
      }
    }
    i += codepointByteCount;
  }
}

static inline void DrawTextPro(Font font, const char *text, Vector2 position,
                               Vector2 origin, float rotation, float fontSize,
                               float spacing, Color tint) {
  rlPushMatrix();
  rlTranslatef(position.x, position.y, 0.0f);
  rlRotatef(rotation, 0.0f, 0.0f, 1.0f);
  rlTranslatef(-origin.x, -origin.y, 0.0f);
  DrawTextEx(font, text, (Vector2){0.0f, 0.0f}, fontSize, spacing, tint);
  rlPopMatrix();
}

static inline void DrawTextCodepoint(Font font, int codepoint, Vector2 position,
                                     float fontSize, Color tint) {
  int index = GetGlyphIndex(font, codepoint);
  float scaleFactor = fontSize / font.baseSize;
  Rectangle dstRec = {position.x + font.glyphs[index].offsetX * scaleFactor -
                          (float)font.glyphPadding * scaleFactor,
                      position.y + font.glyphs[index].offsetY * scaleFactor -
                          (float)font.glyphPadding * scaleFactor,
                      (font.recs[index].width + 2.0f * font.glyphPadding) * scaleFactor,
                      (font.recs[index].height + 2.0f * font.glyphPadding) *
                          scaleFactor};
  Rectangle srcRec = {font.recs[index].x - (float)font.glyphPadding,
                      font.recs[index].y - (float)font.glyphPadding,
                      font.recs[index].width + 2.0f * font.glyphPadding,
                      font.recs[index].height + 2.0f * font.glyphPadding};
  DrawTexturePro(font.texture, srcRec, dstRec, (Vector2){0, 0}, 0.0f, tint);
}

static inline void DrawTextCodepoints(Font font, const int *codepoints,
                                      int codepointCount, Vector2 position,
                                      float fontSize, float spacing, Color tint) {
  float textOffsetY = 0;
  float textOffsetX = 0.0f;
  float scaleFactor = fontSize / font.baseSize;
  for (int i = 0; i < codepointCount; i++) {
    int index = GetGlyphIndex(font, codepoints[i]);
    if (codepoints[i] == '\n') {
      textOffsetY += (fontSize + textLineSpacing);
      textOffsetX = 0.0f;
    } else {
      if ((codepoints[i] != ' ') && (codepoints[i] != '\t')) {
        DrawTextCodepoint(font, codepoints[i],
                          (Vector2){position.x + textOffsetX, position.y + textOffsetY},
                          fontSize, tint);
      }
      if (font.glyphs[index].advanceX == 0) {
        textOffsetX += (font.recs[index].width * scaleFactor + spacing);
      } else {
        textOffsetX += ((float)font.glyphs[index].advanceX * scaleFactor + spacing);
      }
    }
  }
}

static inline void DrawBillboardPro(Camera camera, Texture2D texture, Rectangle rec,
                                    Vector3 position, Vector3 up, Vector2 size,
                                    Vector2 origin, float rotation, Color tint) {

  if (!IsTextureValid(texture)) {
    return;
  }
  Matrix matView = zr_MatrixLookAt(camera.position, camera.target, camera.up);
  Vector3 right = {matView.m0, matView.m4, matView.m8};
  right = zr_Vector3Scale(right, size.x);
  up = zr_Vector3Scale(up, size.y);

  if (size.x < 0.0f) {
    rec.x -= size.x;
    rec.width *= -1.0;
    right = zr_Vector3Negate(right);
    origin.x *= -1.0f;
  }
  if (size.y < 0.0f) {
    rec.y -= size.y;
    rec.height *= -1.0;
    up = zr_Vector3Negate(up);
    origin.y *= -1.0f;
  }

  Vector3 forward;
  if (rotation != 0.0) {
    forward = zr_Vector3CrossProduct(right, up);
  }

  Vector3 origin3D =
      zr_Vector3Add(zr_Vector3Scale(zr_Vector3Normalize(right), origin.x),
                    zr_Vector3Scale(zr_Vector3Normalize(up), origin.y));

  Vector3 points[4];
  points[0] = (Vector3){0};
  points[1] = right;
  points[2] = zr_Vector3Add(up, right);
  points[3] = up;

  for (int i = 0; i < 4; i++) {
    points[i] = zr_Vector3Subtract(points[i], origin3D);
    if (rotation != 0.0) {
      points[i] = zr_Vector3RotateByAxisAngle(points[i], forward, rotation * DEG2RAD);
    }
    points[i] = zr_Vector3Add(points[i], position);
  }

  Vector2 texcoords[4];
  texcoords[0] =
      (Vector2){rec.x / texture.width, (rec.y + rec.height) / texture.height};
  texcoords[1] = (Vector2){(rec.x + rec.width) / texture.width,
                           (rec.y + rec.height) / texture.height};
  texcoords[2] = (Vector2){(rec.x + rec.width) / texture.width, rec.y / texture.height};
  texcoords[3] = (Vector2){rec.x / texture.width, rec.y / texture.height};

  rlSetTexture(texture.id);
  rlBegin(RL_QUADS);

  rlColor4ub(tint.r, tint.g, tint.b, tint.a);
  for (int i = 0; i < 4; i++) {
    rlTexCoord2f(texcoords[i].x, texcoords[i].y);
    rlVertex3f(points[i].x, points[i].y, points[i].z);
  }

  rlEnd();
  rlSetTexture(0);
}

static inline void DrawBillboardRec(Camera camera, Texture2D texture, Rectangle rec,
                                    Vector3 position, Vector2 size, Color tint) {

  Vector3 up = {0.0f, 1.0f, 0.0f};

  DrawBillboardPro(camera, texture, rec, position, up, size,
                   (Vector2){size.x * 0.5f, size.y * 0.5f}, 0.0f, tint);
}

static inline void DrawBillboard(Camera camera, Texture2D texture, Vector3 position,
                                 float scale, Color tint) {
  if (!IsTextureValid(texture)) {
    return;
  }
  Rectangle rec = {0.0f, 0.0f, (float)texture.width, (float)texture.height};

  DrawBillboardRec(camera, texture, rec, position,
                   (Vector2){scale * fabs(rec.width / rec.height), scale}, tint);
}
