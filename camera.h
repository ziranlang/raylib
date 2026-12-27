/* Adapted from raylib 6.2 by Ramon Santamaria. Altered for header-only C99 and portable
 * ZX storage. See RAYLIB-LICENSE. */
// Default rlgl clipping distances used by raylib 6.2 for picking and stereo.
#define ZR_CULL_NEAR 0.05
#define ZR_CULL_FAR 4000.0

static inline Matrix zr_MatrixIdentity(void);
static inline Matrix zr_MatrixLookAt(Vector3 eye, Vector3 target, Vector3 up);
static inline Matrix zr_MatrixMultiply(Matrix left, Matrix right);
static inline Matrix zr_MatrixOrtho(double left, double right, double bottom,
                                    double top, double nearPlane, double farPlane);
static inline Matrix zr_MatrixPerspective(double fovY, double aspect, double nearPlane,
                                          double farPlane);
static inline Matrix zr_MatrixRotate(Vector3 axis, float angle);
static inline Matrix zr_MatrixScale(float x, float y, float z);
static inline Matrix zr_MatrixTranslate(float x, float y, float z);
static inline Quaternion zr_QuaternionTransform(Quaternion q, Matrix mat);
static inline Vector3 zr_Vector3Add(Vector3 v1, Vector3 v2);
static inline Vector3 zr_Vector3CrossProduct(Vector3 v1, Vector3 v2);
static inline Vector3 zr_Vector3Divide(Vector3 v1, Vector3 v2);
static inline float zr_Vector3DotProduct(Vector3 v1, Vector3 v2);
static inline float zr_Vector3Length(const Vector3 v);
static inline Vector3 zr_Vector3Lerp(Vector3 v1, Vector3 v2, float amount);
static inline Vector3 zr_Vector3Negate(Vector3 v);
static inline Vector3 zr_Vector3Normalize(Vector3 v);
static inline Vector3 zr_Vector3Perpendicular(Vector3 v);
static inline Vector3 zr_Vector3Scale(Vector3 v, float scalar);
static inline Vector3 zr_Vector3Subtract(Vector3 v1, Vector3 v2);
static inline Vector3 zr_Vector3Transform(Vector3 v, Matrix mat);
static inline Vector3 zr_Vector3Unproject(Vector3 source, Matrix projection,
                                          Matrix view);

static inline Matrix zr_MatrixIdentity(void) {
  Matrix result = {1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f,
                   0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f};
  return result;
}

static inline Matrix zr_MatrixLookAt(Vector3 eye, Vector3 target, Vector3 up) {
  Matrix result = {0};
  float length = 0.0f;
  float ilength = 0.0f;
  Vector3 vz = {eye.x - target.x, eye.y - target.y, eye.z - target.z};
  Vector3 v = vz;
  length = sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
  if (length == 0.0f) {
    length = 1.0f;
  }
  ilength = 1.0f / length;
  vz.x *= ilength;
  vz.y *= ilength;
  vz.z *= ilength;
  Vector3 vx = {up.y * vz.z - up.z * vz.y, up.z * vz.x - up.x * vz.z,
                up.x * vz.y - up.y * vz.x};
  v = vx;
  length = sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
  if (length == 0.0f) {
    length = 1.0f;
  }
  ilength = 1.0f / length;
  vx.x *= ilength;
  vx.y *= ilength;
  vx.z *= ilength;
  Vector3 vy = {vz.y * vx.z - vz.z * vx.y, vz.z * vx.x - vz.x * vx.z,
                vz.x * vx.y - vz.y * vx.x};
  result.m0 = vx.x;
  result.m1 = vy.x;
  result.m2 = vz.x;
  result.m3 = 0.0f;
  result.m4 = vx.y;
  result.m5 = vy.y;
  result.m6 = vz.y;
  result.m7 = 0.0f;
  result.m8 = vx.z;
  result.m9 = vy.z;
  result.m10 = vz.z;
  result.m11 = 0.0f;
  result.m12 = -(vx.x * eye.x + vx.y * eye.y + vx.z * eye.z);
  result.m13 = -(vy.x * eye.x + vy.y * eye.y + vy.z * eye.z);
  result.m14 = -(vz.x * eye.x + vz.y * eye.y + vz.z * eye.z);
  result.m15 = 1.0f;
  return result;
}

static inline Matrix zr_MatrixMultiply(Matrix left, Matrix right) {
  Matrix result = {0};
  result.m0 = left.m0 * right.m0 + left.m1 * right.m4 + left.m2 * right.m8 +
              left.m3 * right.m12;
  result.m1 = left.m0 * right.m1 + left.m1 * right.m5 + left.m2 * right.m9 +
              left.m3 * right.m13;
  result.m2 = left.m0 * right.m2 + left.m1 * right.m6 + left.m2 * right.m10 +
              left.m3 * right.m14;
  result.m3 = left.m0 * right.m3 + left.m1 * right.m7 + left.m2 * right.m11 +
              left.m3 * right.m15;
  result.m4 = left.m4 * right.m0 + left.m5 * right.m4 + left.m6 * right.m8 +
              left.m7 * right.m12;
  result.m5 = left.m4 * right.m1 + left.m5 * right.m5 + left.m6 * right.m9 +
              left.m7 * right.m13;
  result.m6 = left.m4 * right.m2 + left.m5 * right.m6 + left.m6 * right.m10 +
              left.m7 * right.m14;
  result.m7 = left.m4 * right.m3 + left.m5 * right.m7 + left.m6 * right.m11 +
              left.m7 * right.m15;
  result.m8 = left.m8 * right.m0 + left.m9 * right.m4 + left.m10 * right.m8 +
              left.m11 * right.m12;
  result.m9 = left.m8 * right.m1 + left.m9 * right.m5 + left.m10 * right.m9 +
              left.m11 * right.m13;
  result.m10 = left.m8 * right.m2 + left.m9 * right.m6 + left.m10 * right.m10 +
               left.m11 * right.m14;
  result.m11 = left.m8 * right.m3 + left.m9 * right.m7 + left.m10 * right.m11 +
               left.m11 * right.m15;
  result.m12 = left.m12 * right.m0 + left.m13 * right.m4 + left.m14 * right.m8 +
               left.m15 * right.m12;
  result.m13 = left.m12 * right.m1 + left.m13 * right.m5 + left.m14 * right.m9 +
               left.m15 * right.m13;
  result.m14 = left.m12 * right.m2 + left.m13 * right.m6 + left.m14 * right.m10 +
               left.m15 * right.m14;
  result.m15 = left.m12 * right.m3 + left.m13 * right.m7 + left.m14 * right.m11 +
               left.m15 * right.m15;
  return result;
}

static inline Matrix zr_MatrixOrtho(double left, double right, double bottom,
                                    double top, double nearPlane, double farPlane) {
  Matrix result = {0};
  float rl = (float)(right - left);
  float tb = (float)(top - bottom);
  float fn = (float)(farPlane - nearPlane);
  result.m0 = 2.0f / rl;
  result.m1 = 0.0f;
  result.m2 = 0.0f;
  result.m3 = 0.0f;
  result.m4 = 0.0f;
  result.m5 = 2.0f / tb;
  result.m6 = 0.0f;
  result.m7 = 0.0f;
  result.m8 = 0.0f;
  result.m9 = 0.0f;
  result.m10 = -2.0f / fn;
  result.m11 = 0.0f;
  result.m12 = -((float)left + (float)right) / rl;
  result.m13 = -((float)top + (float)bottom) / tb;
  result.m14 = -((float)farPlane + (float)nearPlane) / fn;
  result.m15 = 1.0f;
  return result;
}

static inline Matrix zr_MatrixPerspective(double fovY, double aspect, double nearPlane,
                                          double farPlane) {
  Matrix result = {0};
  double top = nearPlane * tan(fovY * 0.5);
  double bottom = -top;
  double right = top * aspect;
  double left = -right;
  float rl = (float)(right - left);
  float tb = (float)(top - bottom);
  float fn = (float)(farPlane - nearPlane);
  result.m0 = ((float)nearPlane * 2.0f) / rl;
  result.m5 = ((float)nearPlane * 2.0f) / tb;
  result.m8 = ((float)right + (float)left) / rl;
  result.m9 = ((float)top + (float)bottom) / tb;
  result.m10 = -((float)farPlane + (float)nearPlane) / fn;
  result.m11 = -1.0f;
  result.m14 = -((float)farPlane * (float)nearPlane * 2.0f) / fn;
  return result;
}

static inline Matrix zr_MatrixRotate(Vector3 axis, float angle) {
  Matrix result = {0};
  float x = axis.x, y = axis.y, z = axis.z;
  float lengthSquared = x * x + y * y + z * z;
  if ((lengthSquared != 1.0f) && (lengthSquared != 0.0f)) {
    float ilength = 1.0f / sqrt(lengthSquared);
    x *= ilength;
    y *= ilength;
    z *= ilength;
  }
  float sinres = sin(angle);
  float cosres = cos(angle);
  float t = 1.0f - cosres;
  result.m0 = x * x * t + cosres;
  result.m1 = y * x * t + z * sinres;
  result.m2 = z * x * t - y * sinres;
  result.m3 = 0.0f;
  result.m4 = x * y * t - z * sinres;
  result.m5 = y * y * t + cosres;
  result.m6 = z * y * t + x * sinres;
  result.m7 = 0.0f;
  result.m8 = x * z * t + y * sinres;
  result.m9 = y * z * t - x * sinres;
  result.m10 = z * z * t + cosres;
  result.m11 = 0.0f;
  result.m12 = 0.0f;
  result.m13 = 0.0f;
  result.m14 = 0.0f;
  result.m15 = 1.0f;
  return result;
}

static inline Matrix zr_MatrixScale(float x, float y, float z) {
  Matrix result = {x,    0.0f, 0.0f, 0.0f, 0.0f, y,    0.0f, 0.0f,
                   0.0f, 0.0f, z,    0.0f, 0.0f, 0.0f, 0.0f, 1.0f};
  return result;
}

static inline Matrix zr_MatrixTranslate(float x, float y, float z) {
  Matrix result = {1.0f, 0.0f, 0.0f, x, 0.0f, 1.0f, 0.0f, y,
                   0.0f, 0.0f, 1.0f, z, 0.0f, 0.0f, 0.0f, 1.0f};
  return result;
}

static inline Quaternion zr_QuaternionTransform(Quaternion q, Matrix mat) {
  Quaternion result = {0};
  result.x = mat.m0 * q.x + mat.m4 * q.y + mat.m8 * q.z + mat.m12 * q.w;
  result.y = mat.m1 * q.x + mat.m5 * q.y + mat.m9 * q.z + mat.m13 * q.w;
  result.z = mat.m2 * q.x + mat.m6 * q.y + mat.m10 * q.z + mat.m14 * q.w;
  result.w = mat.m3 * q.x + mat.m7 * q.y + mat.m11 * q.z + mat.m15 * q.w;
  return result;
}

static inline Vector3 zr_Vector3Add(Vector3 v1, Vector3 v2) {
  Vector3 result = {v1.x + v2.x, v1.y + v2.y, v1.z + v2.z};
  return result;
}

static inline Vector3 zr_Vector3CrossProduct(Vector3 v1, Vector3 v2) {
  Vector3 result = {v1.y * v2.z - v1.z * v2.y, v1.z * v2.x - v1.x * v2.z,
                    v1.x * v2.y - v1.y * v2.x};
  return result;
}

static inline Vector3 zr_Vector3Divide(Vector3 v1, Vector3 v2) {
  Vector3 result = {v1.x / v2.x, v1.y / v2.y, v1.z / v2.z};
  return result;
}

static inline float zr_Vector3DotProduct(Vector3 v1, Vector3 v2) {
  float result = (v1.x * v2.x + v1.y * v2.y + v1.z * v2.z);
  return result;
}

static inline float zr_Vector3Length(const Vector3 v) {
  float result = sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
  return result;
}

static inline Vector3 zr_Vector3Lerp(Vector3 v1, Vector3 v2, float amount) {
  Vector3 result = {0};
  result.x = v1.x + amount * (v2.x - v1.x);
  result.y = v1.y + amount * (v2.y - v1.y);
  result.z = v1.z + amount * (v2.z - v1.z);
  return result;
}

static inline Vector3 zr_Vector3Negate(Vector3 v) {
  Vector3 result = {-v.x, -v.y, -v.z};
  return result;
}

static inline Vector3 zr_Vector3Normalize(Vector3 v) {
  Vector3 result = v;
  float length = sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
  if (length != 0.0f) {
    float ilength = 1.0f / length;
    result.x *= ilength;
    result.y *= ilength;
    result.z *= ilength;
  }
  return result;
}

static inline Vector3 zr_Vector3Perpendicular(Vector3 v) {
  Vector3 result = {0};
  float min = fabs(v.x);
  Vector3 cardinalAxis = {1.0f, 0.0f, 0.0f};
  if (fabs(v.y) < min) {
    min = fabs(v.y);
    Vector3 tmp = {0.0f, 1.0f, 0.0f};
    cardinalAxis = tmp;
  }
  if (fabs(v.z) < min) {
    Vector3 tmp = {0.0f, 0.0f, 1.0f};
    cardinalAxis = tmp;
  }
  result.x = v.y * cardinalAxis.z - v.z * cardinalAxis.y;
  result.y = v.z * cardinalAxis.x - v.x * cardinalAxis.z;
  result.z = v.x * cardinalAxis.y - v.y * cardinalAxis.x;
  return result;
}

static inline Vector3 zr_Vector3Scale(Vector3 v, float scalar) {
  Vector3 result = {v.x * scalar, v.y * scalar, v.z * scalar};
  return result;
}

static inline Vector3 zr_Vector3Subtract(Vector3 v1, Vector3 v2) {
  Vector3 result = {v1.x - v2.x, v1.y - v2.y, v1.z - v2.z};
  return result;
}

static inline Vector3 zr_Vector3Transform(Vector3 v, Matrix mat) {
  Vector3 result = {0};
  float x = v.x;
  float y = v.y;
  float z = v.z;
  result.x = mat.m0 * x + mat.m4 * y + mat.m8 * z + mat.m12;
  result.y = mat.m1 * x + mat.m5 * y + mat.m9 * z + mat.m13;
  result.z = mat.m2 * x + mat.m6 * y + mat.m10 * z + mat.m14;
  return result;
}

static inline Vector3 zr_Vector3Unproject(Vector3 source, Matrix projection,
                                          Matrix view) {
  Vector3 result = {0};
  Matrix matViewProj = {view.m0 * projection.m0 + view.m1 * projection.m4 +
                            view.m2 * projection.m8 + view.m3 * projection.m12,
                        view.m0 * projection.m1 + view.m1 * projection.m5 +
                            view.m2 * projection.m9 + view.m3 * projection.m13,
                        view.m0 * projection.m2 + view.m1 * projection.m6 +
                            view.m2 * projection.m10 + view.m3 * projection.m14,
                        view.m0 * projection.m3 + view.m1 * projection.m7 +
                            view.m2 * projection.m11 + view.m3 * projection.m15,
                        view.m4 * projection.m0 + view.m5 * projection.m4 +
                            view.m6 * projection.m8 + view.m7 * projection.m12,
                        view.m4 * projection.m1 + view.m5 * projection.m5 +
                            view.m6 * projection.m9 + view.m7 * projection.m13,
                        view.m4 * projection.m2 + view.m5 * projection.m6 +
                            view.m6 * projection.m10 + view.m7 * projection.m14,
                        view.m4 * projection.m3 + view.m5 * projection.m7 +
                            view.m6 * projection.m11 + view.m7 * projection.m15,
                        view.m8 * projection.m0 + view.m9 * projection.m4 +
                            view.m10 * projection.m8 + view.m11 * projection.m12,
                        view.m8 * projection.m1 + view.m9 * projection.m5 +
                            view.m10 * projection.m9 + view.m11 * projection.m13,
                        view.m8 * projection.m2 + view.m9 * projection.m6 +
                            view.m10 * projection.m10 + view.m11 * projection.m14,
                        view.m8 * projection.m3 + view.m9 * projection.m7 +
                            view.m10 * projection.m11 + view.m11 * projection.m15,
                        view.m12 * projection.m0 + view.m13 * projection.m4 +
                            view.m14 * projection.m8 + view.m15 * projection.m12,
                        view.m12 * projection.m1 + view.m13 * projection.m5 +
                            view.m14 * projection.m9 + view.m15 * projection.m13,
                        view.m12 * projection.m2 + view.m13 * projection.m6 +
                            view.m14 * projection.m10 + view.m15 * projection.m14,
                        view.m12 * projection.m3 + view.m13 * projection.m7 +
                            view.m14 * projection.m11 + view.m15 * projection.m15};
  float a00 = matViewProj.m0, a01 = matViewProj.m1, a02 = matViewProj.m2,
        a03 = matViewProj.m3;
  float a10 = matViewProj.m4, a11 = matViewProj.m5, a12 = matViewProj.m6,
        a13 = matViewProj.m7;
  float a20 = matViewProj.m8, a21 = matViewProj.m9, a22 = matViewProj.m10,
        a23 = matViewProj.m11;
  float a30 = matViewProj.m12, a31 = matViewProj.m13, a32 = matViewProj.m14,
        a33 = matViewProj.m15;
  float b00 = a00 * a11 - a01 * a10;
  float b01 = a00 * a12 - a02 * a10;
  float b02 = a00 * a13 - a03 * a10;
  float b03 = a01 * a12 - a02 * a11;
  float b04 = a01 * a13 - a03 * a11;
  float b05 = a02 * a13 - a03 * a12;
  float b06 = a20 * a31 - a21 * a30;
  float b07 = a20 * a32 - a22 * a30;
  float b08 = a20 * a33 - a23 * a30;
  float b09 = a21 * a32 - a22 * a31;
  float b10 = a21 * a33 - a23 * a31;
  float b11 = a22 * a33 - a23 * a32;
  float invDet =
      1.0f / (b00 * b11 - b01 * b10 + b02 * b09 + b03 * b08 - b04 * b07 + b05 * b06);
  Matrix matViewProjInv = {(a11 * b11 - a12 * b10 + a13 * b09) * invDet,
                           (-a01 * b11 + a02 * b10 - a03 * b09) * invDet,
                           (a31 * b05 - a32 * b04 + a33 * b03) * invDet,
                           (-a21 * b05 + a22 * b04 - a23 * b03) * invDet,
                           (-a10 * b11 + a12 * b08 - a13 * b07) * invDet,
                           (a00 * b11 - a02 * b08 + a03 * b07) * invDet,
                           (-a30 * b05 + a32 * b02 - a33 * b01) * invDet,
                           (a20 * b05 - a22 * b02 + a23 * b01) * invDet,
                           (a10 * b10 - a11 * b08 + a13 * b06) * invDet,
                           (-a00 * b10 + a01 * b08 - a03 * b06) * invDet,
                           (a30 * b04 - a31 * b02 + a33 * b00) * invDet,
                           (-a20 * b04 + a21 * b02 - a23 * b00) * invDet,
                           (-a10 * b09 + a11 * b07 - a12 * b06) * invDet,
                           (a00 * b09 - a01 * b07 + a02 * b06) * invDet,
                           (-a30 * b03 + a31 * b01 - a32 * b00) * invDet,
                           (a20 * b03 - a21 * b01 + a22 * b00) * invDet};
  Quaternion quat = {source.x, source.y, source.z, 1.0f};
  Quaternion qtransformed = {
      matViewProjInv.m0 * quat.x + matViewProjInv.m4 * quat.y +
          matViewProjInv.m8 * quat.z + matViewProjInv.m12 * quat.w,
      matViewProjInv.m1 * quat.x + matViewProjInv.m5 * quat.y +
          matViewProjInv.m9 * quat.z + matViewProjInv.m13 * quat.w,
      matViewProjInv.m2 * quat.x + matViewProjInv.m6 * quat.y +
          matViewProjInv.m10 * quat.z + matViewProjInv.m14 * quat.w,
      matViewProjInv.m3 * quat.x + matViewProjInv.m7 * quat.y +
          matViewProjInv.m11 * quat.z + matViewProjInv.m15 * quat.w};
  result.x = qtransformed.x / qtransformed.w;
  result.y = qtransformed.y / qtransformed.w;
  result.z = qtransformed.z / qtransformed.w;
  return result;
}

static inline Ray GetScreenToWorldRayEx(Vector2 position, Camera camera, int width,
                                        int height);
static inline Matrix GetCameraMatrix(Camera camera);
static inline Matrix GetCameraMatrix2D(Camera2D camera);
static inline Vector2 GetWorldToScreenEx(Vector3 position, Camera camera, int width,
                                         int height);

static inline Ray GetScreenToWorldRayEx(Vector2 position, Camera camera, int width,
                                        int height) {
  Ray ray = {0};
  float x = (2.0f * position.x) / (float)width - 1.0f;
  float y = 1.0f - (2.0f * position.y) / (float)height;
  float z = 1.0f;
  Vector3 deviceCoords = {x, y, z};
  Matrix matView = zr_MatrixLookAt(camera.position, camera.target, camera.up);
  Matrix matProj = zr_MatrixIdentity();
  if (camera.projection == CAMERA_PERSPECTIVE) {
    matProj =
        zr_MatrixPerspective(camera.fovy * DEG2RAD, ((double)width / (double)height),
                             ZR_CULL_NEAR, ZR_CULL_FAR);
  } else if (camera.projection == CAMERA_ORTHOGRAPHIC) {
    double aspect = (double)width / (double)height;
    double top = camera.fovy / 2.0;
    double right = top * aspect;
    matProj = zr_MatrixOrtho(-right, right, -top, top, ZR_CULL_NEAR, ZR_CULL_FAR);
  }
  Vector3 nearPoint = zr_Vector3Unproject(
      (Vector3){deviceCoords.x, deviceCoords.y, 0.0f}, matProj, matView);
  Vector3 farPoint = zr_Vector3Unproject(
      (Vector3){deviceCoords.x, deviceCoords.y, 1.0f}, matProj, matView);
  Vector3 cameraPlanePointerPos = zr_Vector3Unproject(
      (Vector3){deviceCoords.x, deviceCoords.y, -1.0f}, matProj, matView);
  Vector3 direction = zr_Vector3Normalize(zr_Vector3Subtract(farPoint, nearPoint));
  if (camera.projection == CAMERA_PERSPECTIVE) {
    ray.position = camera.position;
  } else if (camera.projection == CAMERA_ORTHOGRAPHIC) {
    ray.position = cameraPlanePointerPos;
  }
  ray.direction = direction;
  return ray;
}

static inline Matrix GetCameraMatrix(Camera camera) {
  Matrix mat = zr_MatrixLookAt(camera.position, camera.target, camera.up);
  return mat;
}

static inline Matrix GetCameraMatrix2D(Camera2D camera) {
  Matrix matTransform = {0};
  Matrix matOrigin = zr_MatrixTranslate(-camera.target.x, -camera.target.y, 0.0f);
  Matrix matRotation =
      zr_MatrixRotate((Vector3){0.0f, 0.0f, 1.0f}, camera.rotation * DEG2RAD);
  Matrix matScale = zr_MatrixScale(camera.zoom, camera.zoom, 1.0f);
  Matrix matTranslation = zr_MatrixTranslate(camera.offset.x, camera.offset.y, 0.0f);
  matTransform = zr_MatrixMultiply(
      zr_MatrixMultiply(matOrigin, zr_MatrixMultiply(matScale, matRotation)),
      matTranslation);
  return matTransform;
}

static inline Vector2 GetWorldToScreenEx(Vector3 position, Camera camera, int width,
                                         int height) {
  Matrix matProj = zr_MatrixIdentity();
  if (camera.projection == CAMERA_PERSPECTIVE) {
    matProj =
        zr_MatrixPerspective(camera.fovy * DEG2RAD, ((double)width / (double)height),
                             ZR_CULL_NEAR, ZR_CULL_FAR);
  } else if (camera.projection == CAMERA_ORTHOGRAPHIC) {
    double aspect = (double)width / (double)height;
    double top = camera.fovy / 2.0;
    double right = top * aspect;
    matProj = zr_MatrixOrtho(-right, right, -top, top, ZR_CULL_NEAR, ZR_CULL_FAR);
  }
  Matrix matView = zr_MatrixLookAt(camera.position, camera.target, camera.up);
  Quaternion worldPos = {position.x, position.y, position.z, 1.0f};
  worldPos = zr_QuaternionTransform(worldPos, matView);
  worldPos = zr_QuaternionTransform(worldPos, matProj);
  Vector3 ndcPos = {worldPos.x / worldPos.w, -worldPos.y / worldPos.w,
                    worldPos.z / worldPos.w};
  Vector2 screenPosition = {(ndcPos.x + 1.0f) / 2.0f * (float)width,
                            (ndcPos.y + 1.0f) / 2.0f * (float)height};
  return screenPosition;
}

static inline RayCollision GetRayCollisionSphere(Ray ray, Vector3 center, float radius);
static inline RayCollision GetRayCollisionBox(Ray ray, BoundingBox box);
static inline RayCollision GetRayCollisionTriangle(Ray ray, Vector3 p1, Vector3 p2,
                                                   Vector3 p3);
static inline RayCollision GetRayCollisionQuad(Ray ray, Vector3 p1, Vector3 p2,
                                               Vector3 p3, Vector3 p4);

static inline RayCollision GetRayCollisionSphere(Ray ray, Vector3 center,
                                                 float radius) {
  RayCollision collision = {0};
  Vector3 raySpherePos = zr_Vector3Subtract(center, ray.position);
  float vector = zr_Vector3DotProduct(raySpherePos, ray.direction);
  float distanceToCenter = zr_Vector3Length(raySpherePos);
  float d = radius * radius - (distanceToCenter * distanceToCenter - vector * vector);
  if (d >= 0.0f) {
    Vector3 point = {0};
    Vector3 normal = {0};
    float hitDistance = 0.0f;
    if (distanceToCenter < radius) {
      hitDistance = vector + sqrt(d);
      point = zr_Vector3Add(ray.position, zr_Vector3Scale(ray.direction, hitDistance));
      normal = zr_Vector3Negate(zr_Vector3Normalize(zr_Vector3Subtract(point, center)));
    } else {
      hitDistance = vector - sqrt(d);
      point = zr_Vector3Add(ray.position, zr_Vector3Scale(ray.direction, hitDistance));
      normal = zr_Vector3Normalize(zr_Vector3Subtract(point, center));
    }
    if (hitDistance >= 0.0f) {
      collision.hit = true;
      collision.point = point;
      collision.normal = normal;
      collision.distance = hitDistance;
    }
  }
  return collision;
}

static inline RayCollision GetRayCollisionBox(Ray ray, BoundingBox box) {
  RayCollision collision = {0};
  bool insideBox = (ray.position.x > box.min.x) && (ray.position.x < box.max.x) &&
                   (ray.position.y > box.min.y) && (ray.position.y < box.max.y) &&
                   (ray.position.z > box.min.z) && (ray.position.z < box.max.z);
  if (insideBox) {
    ray.direction = zr_Vector3Negate(ray.direction);
  }
  float t[11] = {0};
  t[8] = 1.0f / ray.direction.x;
  t[9] = 1.0f / ray.direction.y;
  t[10] = 1.0f / ray.direction.z;
  t[0] = (box.min.x - ray.position.x) * t[8];
  t[1] = (box.max.x - ray.position.x) * t[8];
  t[2] = (box.min.y - ray.position.y) * t[9];
  t[3] = (box.max.y - ray.position.y) * t[9];
  t[4] = (box.min.z - ray.position.z) * t[10];
  t[5] = (box.max.z - ray.position.z) * t[10];
  t[6] = (float)fmax(fmax(fmin(t[0], t[1]), fmin(t[2], t[3])), fmin(t[4], t[5]));
  t[7] = (float)fmin(fmin(fmax(t[0], t[1]), fmax(t[2], t[3])), fmax(t[4], t[5]));
  collision.hit = !((t[7] < 0) || (t[6] > t[7]));
  collision.distance = t[6];
  collision.point =
      zr_Vector3Add(ray.position, zr_Vector3Scale(ray.direction, collision.distance));
  collision.normal = zr_Vector3Lerp(box.min, box.max, 0.5f);
  collision.normal = zr_Vector3Subtract(collision.point, collision.normal);
  collision.normal = zr_Vector3Scale(collision.normal, 2.01f);
  collision.normal =
      zr_Vector3Divide(collision.normal, zr_Vector3Subtract(box.max, box.min));
  collision.normal.x = (float)((int)collision.normal.x);
  collision.normal.y = (float)((int)collision.normal.y);
  collision.normal.z = (float)((int)collision.normal.z);
  collision.normal = zr_Vector3Normalize(collision.normal);
  if (insideBox) {
    ray.direction = zr_Vector3Negate(ray.direction);
    collision.distance *= -1.0f;
    collision.normal = zr_Vector3Negate(collision.normal);
  }
  return collision;
}

static inline RayCollision GetRayCollisionTriangle(Ray ray, Vector3 p1, Vector3 p2,
                                                   Vector3 p3) {
  RayCollision collision = {0};
  Vector3 edge1 = {0};
  Vector3 edge2 = {0};
  Vector3 p = {0};
  Vector3 q = {0};
  Vector3 tv = {0};
  float det = 0.0f, invDet = 0.0f, u = 0.0f, v = 0.0f, t = 0.0f;
  edge1 = zr_Vector3Subtract(p2, p1);
  edge2 = zr_Vector3Subtract(p3, p1);
  p = zr_Vector3CrossProduct(ray.direction, edge2);
  det = zr_Vector3DotProduct(edge1, p);
  if ((det > -0.000001f) && (det < 0.000001f)) {
    return collision;
  }
  invDet = 1.0f / det;
  tv = zr_Vector3Subtract(ray.position, p1);
  u = zr_Vector3DotProduct(tv, p) * invDet;
  if ((u < 0.0f) || (u > 1.0f)) {
    return collision;
  }
  q = zr_Vector3CrossProduct(tv, edge1);
  v = zr_Vector3DotProduct(ray.direction, q) * invDet;
  if ((v < 0.0f) || ((u + v) > 1.0f)) {
    return collision;
  }
  t = zr_Vector3DotProduct(edge2, q) * invDet;
  if (t > 0.000001f) {
    collision.hit = true;
    collision.distance = t;
    collision.normal = zr_Vector3Normalize(zr_Vector3CrossProduct(edge1, edge2));
    collision.point = zr_Vector3Add(ray.position, zr_Vector3Scale(ray.direction, t));
  }
  return collision;
}

static inline RayCollision GetRayCollisionQuad(Ray ray, Vector3 p1, Vector3 p2,
                                               Vector3 p3, Vector3 p4) {
  RayCollision collision = {0};
  collision = GetRayCollisionTriangle(ray, p1, p2, p4);
  if (!collision.hit) {
    collision = GetRayCollisionTriangle(ray, p2, p3, p4);
  }
  return collision;
}
