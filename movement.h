/* Adapted from raylib 6.2 rcamera.h and rcore.c. Altered for the C99
 * software renderer and ZX math types. See RAYLIB-LICENSE. */
static inline Vector3 zr_Vector3RotateByAxisAngle(Vector3 v, Vector3 axis,
                                                  float angle) {
  return zr_Vector3Transform(v, zr_MatrixRotate(axis, angle));
}

static inline float zr_Vector3Angle(Vector3 a, Vector3 b) {
  return atan2(zr_Vector3Length(zr_Vector3CrossProduct(a, b)),
               zr_Vector3DotProduct(a, b));
}

static inline float zr_Vector3Distance(Vector3 a, Vector3 b) {
  return zr_Vector3Length(zr_Vector3Subtract(a, b));
}

static inline Vector3 zr_GetCameraForward(Camera *camera) {
  return zr_Vector3Normalize(zr_Vector3Subtract(camera->target, camera->position));
}

static inline Vector3 zr_GetCameraUp(Camera *camera) {
  return zr_Vector3Normalize(camera->up);
}

static inline Vector3 zr_GetCameraRight(Camera *camera) {
  Vector3 forward = zr_GetCameraForward(camera);
  Vector3 up = zr_GetCameraUp(camera);
  return zr_Vector3Normalize(zr_Vector3CrossProduct(forward, up));
}

static inline void zr_CameraMoveForward(Camera *camera, float distance,
                                        bool moveInWorldPlane) {
  Vector3 forward = zr_GetCameraForward(camera);
  if (moveInWorldPlane) {
    if (fabs(camera->up.z) > 0.7071f) {
      forward.z = 0;
    } else if (fabs(camera->up.x) > 0.7071f) {
      forward.x = 0;
    } else {
      forward.y = 0;
    }
    forward = zr_Vector3Normalize(forward);
  }
  forward = zr_Vector3Scale(forward, distance);
  camera->position = zr_Vector3Add(camera->position, forward);
  camera->target = zr_Vector3Add(camera->target, forward);
}

static inline void zr_CameraMoveUp(Camera *camera, float distance) {
  Vector3 up = zr_GetCameraUp(camera);
  up = zr_Vector3Scale(up, distance);
  camera->position = zr_Vector3Add(camera->position, up);
  camera->target = zr_Vector3Add(camera->target, up);
}

static inline void zr_CameraMoveRight(Camera *camera, float distance,
                                      bool moveInWorldPlane) {
  Vector3 right = zr_GetCameraRight(camera);
  if (moveInWorldPlane) {
    if (fabs(camera->up.z) > 0.7071f) {
      right.z = 0;
    } else if (fabs(camera->up.x) > 0.7071f) {
      right.x = 0;
    } else {
      right.y = 0;
    }
    right = zr_Vector3Normalize(right);
  }
  right = zr_Vector3Scale(right, distance);
  camera->position = zr_Vector3Add(camera->position, right);
  camera->target = zr_Vector3Add(camera->target, right);
}

static inline void zr_CameraMoveToTarget(Camera *camera, float delta) {
  float distance = zr_Vector3Distance(camera->position, camera->target);
  distance += delta;
  if (distance <= 0) {
    distance = 0.001f;
  }
  Vector3 forward = zr_GetCameraForward(camera);
  camera->position = zr_Vector3Add(camera->target, zr_Vector3Scale(forward, -distance));
}

static inline void zr_CameraYaw(Camera *camera, float angle, bool rotateAroundTarget) {
  Vector3 up = zr_GetCameraUp(camera);
  Vector3 targetPosition = zr_Vector3Subtract(camera->target, camera->position);
  targetPosition = zr_Vector3RotateByAxisAngle(targetPosition, up, angle);
  if (rotateAroundTarget) {
    camera->position = zr_Vector3Subtract(camera->target, targetPosition);
  } else {
    camera->target = zr_Vector3Add(camera->position, targetPosition);
  }
}

static inline void zr_CameraPitch(Camera *camera, float angle, bool lockView,
                                  bool rotateAroundTarget, bool rotateUp) {
  Vector3 up = zr_GetCameraUp(camera);
  Vector3 targetPosition = zr_Vector3Subtract(camera->target, camera->position);
  if (lockView) {
    float maxAngleUp = zr_Vector3Angle(up, targetPosition);
    maxAngleUp -= 0.001f;
    if (angle > maxAngleUp) {
      angle = maxAngleUp;
    }
    float maxAngleDown = zr_Vector3Angle(zr_Vector3Negate(up), targetPosition);
    maxAngleDown *= -1.0f;
    maxAngleDown += 0.001f;
    if (angle < maxAngleDown) {
      angle = maxAngleDown;
    }
  }
  Vector3 right = zr_GetCameraRight(camera);
  targetPosition = zr_Vector3RotateByAxisAngle(targetPosition, right, angle);
  if (rotateAroundTarget) {
    camera->position = zr_Vector3Subtract(camera->target, targetPosition);
  } else {
    camera->target = zr_Vector3Add(camera->position, targetPosition);
  }
  if (rotateUp) {
    camera->up = zr_Vector3RotateByAxisAngle(camera->up, right, angle);
  }
}

static inline void zr_CameraRoll(Camera *camera, float angle) {
  Vector3 forward = zr_GetCameraForward(camera);
  camera->up = zr_Vector3RotateByAxisAngle(camera->up, forward, angle);
}

static inline void UpdateCamera(Camera *camera, int mode) {
  Vector2 mousePositionDelta = GetMouseDelta();
  bool moveInWorldPlane =
      ((mode == CAMERA_FIRST_PERSON) || (mode == CAMERA_THIRD_PERSON));
  bool rotateAroundTarget = ((mode == CAMERA_THIRD_PERSON) || (mode == CAMERA_ORBITAL));
  bool lockView = ((mode == CAMERA_FREE) || (mode == CAMERA_FIRST_PERSON) ||
                   (mode == CAMERA_THIRD_PERSON) || (mode == CAMERA_ORBITAL));
  bool rotateUp = false;
  float cameraMoveSpeed = 5.4f * GetFrameTime();
  float cameraRotationSpeed = 0.03f * GetFrameTime();
  float cameraPanSpeed = 2.0f * GetFrameTime();
  float cameraOrbitalSpeed = 0.5f * GetFrameTime();
  if (mode == CAMERA_CUSTOM) {
  } else if (mode == CAMERA_ORBITAL) {
    Matrix rotation = zr_MatrixRotate(zr_GetCameraUp(camera), cameraOrbitalSpeed);
    Vector3 view = zr_Vector3Subtract(camera->position, camera->target);
    view = zr_Vector3Transform(view, rotation);
    camera->position = zr_Vector3Add(camera->target, view);
  } else {
    if (IsKeyDown(KEY_DOWN)) {
      zr_CameraPitch(camera, -cameraRotationSpeed, lockView, rotateAroundTarget,
                     rotateUp);
    }
    if (IsKeyDown(KEY_UP)) {
      zr_CameraPitch(camera, cameraRotationSpeed, lockView, rotateAroundTarget,
                     rotateUp);
    }
    if (IsKeyDown(KEY_RIGHT)) {
      zr_CameraYaw(camera, -cameraRotationSpeed, rotateAroundTarget);
    }
    if (IsKeyDown(KEY_LEFT)) {
      zr_CameraYaw(camera, cameraRotationSpeed, rotateAroundTarget);
    }
    if (IsKeyDown(KEY_Q)) {
      zr_CameraRoll(camera, -cameraRotationSpeed);
    }
    if (IsKeyDown(KEY_E)) {
      zr_CameraRoll(camera, cameraRotationSpeed);
    }
    if ((mode == CAMERA_FREE) && (IsMouseButtonDown(MOUSE_BUTTON_MIDDLE))) {
      const Vector2 mouseDelta = GetMouseDelta();
      if (mouseDelta.x > 0.0f) {
        zr_CameraMoveRight(camera, cameraPanSpeed, moveInWorldPlane);
      }
      if (mouseDelta.x < 0.0f) {
        zr_CameraMoveRight(camera, -cameraPanSpeed, moveInWorldPlane);
      }
      if (mouseDelta.y > 0.0f) {
        zr_CameraMoveUp(camera, -cameraPanSpeed);
      }
      if (mouseDelta.y < 0.0f) {
        zr_CameraMoveUp(camera, cameraPanSpeed);
      }
    } else {
      zr_CameraYaw(camera, -mousePositionDelta.x * 0.003f, rotateAroundTarget);
      zr_CameraPitch(camera, -mousePositionDelta.y * 0.003f, lockView,
                     rotateAroundTarget, rotateUp);
    }
    if (IsKeyDown(KEY_W)) {
      zr_CameraMoveForward(camera, cameraMoveSpeed, moveInWorldPlane);
    }
    if (IsKeyDown(KEY_A)) {
      zr_CameraMoveRight(camera, -cameraMoveSpeed, moveInWorldPlane);
    }
    if (IsKeyDown(KEY_S)) {
      zr_CameraMoveForward(camera, -cameraMoveSpeed, moveInWorldPlane);
    }
    if (IsKeyDown(KEY_D)) {
      zr_CameraMoveRight(camera, cameraMoveSpeed, moveInWorldPlane);
    }
    if (IsGamepadAvailable(0)) {
      zr_CameraYaw(camera,
                   -(GetGamepadAxisMovement(0, GAMEPAD_AXIS_RIGHT_X) * 2) * 0.003f,
                   rotateAroundTarget);
      zr_CameraPitch(camera,
                     -(GetGamepadAxisMovement(0, GAMEPAD_AXIS_RIGHT_Y) * 2) * 0.003f,
                     lockView, rotateAroundTarget, rotateUp);
      if (GetGamepadAxisMovement(0, GAMEPAD_AXIS_LEFT_Y) <= -0.25f) {
        zr_CameraMoveForward(camera, cameraMoveSpeed, moveInWorldPlane);
      }
      if (GetGamepadAxisMovement(0, GAMEPAD_AXIS_LEFT_X) <= -0.25f) {
        zr_CameraMoveRight(camera, -cameraMoveSpeed, moveInWorldPlane);
      }
      if (GetGamepadAxisMovement(0, GAMEPAD_AXIS_LEFT_Y) >= 0.25f) {
        zr_CameraMoveForward(camera, -cameraMoveSpeed, moveInWorldPlane);
      }
      if (GetGamepadAxisMovement(0, GAMEPAD_AXIS_LEFT_X) >= 0.25f) {
        zr_CameraMoveRight(camera, cameraMoveSpeed, moveInWorldPlane);
      }
    }
    if (mode == CAMERA_FREE) {
      if (IsKeyDown(KEY_SPACE)) {
        zr_CameraMoveUp(camera, cameraMoveSpeed);
      }
      if (IsKeyDown(KEY_LEFT_CONTROL)) {
        zr_CameraMoveUp(camera, -cameraMoveSpeed);
      }
    }
  }
  if ((mode == CAMERA_THIRD_PERSON) || (mode == CAMERA_ORBITAL) ||
      (mode == CAMERA_FREE)) {
    zr_CameraMoveToTarget(camera, -GetMouseWheelMove());
    if (IsKeyPressed(KEY_KP_SUBTRACT)) {
      zr_CameraMoveToTarget(camera, 2.0f);
    }
    if (IsKeyPressed(KEY_KP_ADD)) {
      zr_CameraMoveToTarget(camera, -2.0f);
    }
  }
}

static inline void UpdateCameraPro(Camera *camera, Vector3 movement, Vector3 rotation,
                                   float zoom) {
  bool lockView = true;
  bool rotateAroundTarget = false;
  bool rotateUp = false;
  bool moveInWorldPlane = true;
  zr_CameraPitch(camera, -rotation.y * DEG2RAD, lockView, rotateAroundTarget, rotateUp);
  zr_CameraYaw(camera, -rotation.x * DEG2RAD, rotateAroundTarget);
  zr_CameraRoll(camera, rotation.z * DEG2RAD);
  zr_CameraMoveForward(camera, movement.x, moveInWorldPlane);
  zr_CameraMoveRight(camera, movement.y, moveInWorldPlane);
  zr_CameraMoveUp(camera, movement.z);
  zr_CameraMoveToTarget(camera, zoom);
}

typedef struct VrDeviceInfo {
  int hResolution;               // Horizontal resolution in pixels
  int vResolution;               // Vertical resolution in pixels
  float hScreenSize;             // Horizontal size in meters
  float vScreenSize;             // Vertical size in meters
  float eyeToScreenDistance;     // Distance between eye and display in meters
  float lensSeparationDistance;  // Lens separation distance in meters
  float interpupillaryDistance;  // IPD (distance between pupils) in meters
  float lensDistortionValues[4]; // Lens distortion constant parameters
  float chromaAbCorrection[4];   // Chromatic aberration correction parameters
} VrDeviceInfo;

// VrStereoConfig, VR stereo rendering configuration for simulator
typedef struct VrStereoConfig {
  Matrix projection[2];       // VR projection matrices (per eye)
  Matrix viewOffset[2];       // VR view offset matrices (per eye)
  float leftLensCenter[2];    // VR left lens center
  float rightLensCenter[2];   // VR right lens center
  float leftScreenCenter[2];  // VR left screen center
  float rightScreenCenter[2]; // VR right screen center
  float scale[2];             // VR distortion scale
  float scaleIn[2];           // VR distortion scale in
} VrStereoConfig;

static inline VrStereoConfig LoadVrStereoConfig(VrDeviceInfo device) {
  VrStereoConfig config = {0};
  float aspect = ((float)device.hResolution * 0.5f) / (float)device.vResolution;
  float lensShift =
      (device.hScreenSize * 0.25f - device.lensSeparationDistance * 0.5f) /
      device.hScreenSize;
  config.leftLensCenter[0] = 0.25f + lensShift;
  config.leftLensCenter[1] = 0.5f;
  config.rightLensCenter[0] = 0.75f - lensShift;
  config.rightLensCenter[1] = 0.5f;
  config.leftScreenCenter[0] = 0.25f;
  config.leftScreenCenter[1] = 0.5f;
  config.rightScreenCenter[0] = 0.75f;
  config.rightScreenCenter[1] = 0.5f;
  float lensRadius = fabs(-1.0f - 4.0f * lensShift);
  float lensRadiusSq = lensRadius * lensRadius;
  float distortionScale =
      device.lensDistortionValues[0] + device.lensDistortionValues[1] * lensRadiusSq +
      device.lensDistortionValues[2] * lensRadiusSq * lensRadiusSq +
      device.lensDistortionValues[3] * lensRadiusSq * lensRadiusSq * lensRadiusSq;
  float normScreenWidth = 0.5f;
  float normScreenHeight = 1.0f;
  config.scaleIn[0] = 2.0f / normScreenWidth;
  config.scaleIn[1] = 2.0f / normScreenHeight / aspect;
  config.scale[0] = normScreenWidth * 0.5f / distortionScale;
  config.scale[1] = normScreenHeight * 0.5f * aspect / distortionScale;
  float fovy = 2.0f * atan2(device.vScreenSize * 0.5f * distortionScale,
                            device.eyeToScreenDistance);
  float projOffset = 4.0f * lensShift;
  Matrix proj = zr_MatrixPerspective(fovy, aspect, ZR_CULL_NEAR, ZR_CULL_FAR);
  config.projection[0] =
      zr_MatrixMultiply(proj, zr_MatrixTranslate(projOffset, 0.0f, 0.0f));
  config.projection[1] =
      zr_MatrixMultiply(proj, zr_MatrixTranslate(-projOffset, 0.0f, 0.0f));
  config.viewOffset[0] =
      zr_MatrixTranslate(device.interpupillaryDistance * 0.5f, 0.075f, 0.045f);
  config.viewOffset[1] =
      zr_MatrixTranslate(-device.interpupillaryDistance * 0.5f, 0.075f, 0.045f);
  return config;
}
