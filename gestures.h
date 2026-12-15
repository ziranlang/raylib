/* Adapted from raylib 6.2 rgestures.h by Ramon Santamaria. Altered for
 * portable C99 event input and the ZX clock. See RAYLIB-LICENSE. */
typedef enum {
  TOUCH_ACTION_UP,
  TOUCH_ACTION_DOWN,
  TOUCH_ACTION_MOVE,
  TOUCH_ACTION_CANCEL
} TouchAction;

typedef struct GestureEvent {
  int touchAction, pointCount;
  int pointId[8];
  Vector2 position[8];
} GestureEvent;

typedef struct zr_gesture_state {
  int count, taps;
  double downTime, holdTime;
  Vector2 start, second, drag, pinch;
  float dragAngle, pinchAngle;
} zr_gesture_state;

static zr_gesture_state zr_touch;

static inline float zr_touch_distance(Vector2 a, Vector2 b) {
  float dx = b.x - a.x, dy = b.y - a.y;
  return sqrt(dx * dx + dy * dy);
}

static inline float zr_touch_angle(Vector2 a, Vector2 b) {
  float angle = atan2(b.y - a.y, b.x - a.x) * RAD2DEG;
  return angle < 0 ? -angle : 360 - angle;
}

/* Positions are normalized to the input surface. The event contains the
 * released point on touch-up. A recorded gesture ID alone has no positions. */
static inline void ProcessGestureEvent(GestureEvent event) {
  if (event.pointCount < 0 || event.pointCount > 8) {
    return;
  }
  if (event.touchAction == TOUCH_ACTION_CANCEL) {
    zr_touch = (zr_gesture_state){0};
    GESTURES.current = GESTURE_NONE;
    return;
  }
  zr_touch.count = event.pointCount;
  double now = GetTime();
  Vector2 a = event.position[0];
  if (event.pointCount == 1) {
    if (event.touchAction == TOUCH_ACTION_DOWN) {
      bool twice = GESTURES.current == GESTURE_NONE && zr_touch.taps &&
                   now - zr_touch.downTime < 0.3 &&
                   zr_touch_distance(a, zr_touch.start) < 0.03f;
      GESTURES.current = twice ? GESTURE_DOUBLETAP : GESTURE_TAP;
      zr_touch.taps = twice ? 0 : 1;
      zr_touch.downTime = now;
      zr_touch.start = a;
      zr_touch.drag = (Vector2){0};
    } else if (event.touchAction == TOUCH_ACTION_MOVE) {
      zr_touch.drag = (Vector2){a.x - zr_touch.start.x, a.y - zr_touch.start.y};
      if (GESTURES.current == GESTURE_HOLD && now - zr_touch.downTime > 0.3) {
        GESTURES.current = GESTURE_DRAG;
      }
    } else if (event.touchAction == TOUCH_ACTION_UP) {
      if (GESTURES.current == GESTURE_HOLD &&
          zr_touch_distance(zr_touch.start, a) > 0.2 * (now - zr_touch.downTime)) {
        float angle = zr_touch_angle(zr_touch.start, a);
        zr_touch.dragAngle = angle;
        GESTURES.current = angle < 30 || angle > 330 ? GESTURE_SWIPE_RIGHT
                           : angle <= 150            ? GESTURE_SWIPE_UP
                           : angle < 210             ? GESTURE_SWIPE_LEFT
                                                     : GESTURE_SWIPE_DOWN;
      } else {
        zr_touch.dragAngle = 0;
        GESTURES.current = GESTURE_NONE;
      }
      zr_touch.count = 0;
    }
  } else if (event.pointCount == 2) {
    Vector2 b = event.position[1];
    if (event.touchAction == TOUCH_ACTION_UP) {
      zr_touch.pinch = (Vector2){0};
      zr_touch.pinchAngle = 0;
      zr_touch.count = 0;
      GESTURES.current = GESTURE_NONE;
      return;
    }
    if (event.touchAction != TOUCH_ACTION_MOVE &&
        event.touchAction != TOUCH_ACTION_DOWN) {
      return;
    }
    zr_touch.pinch = (Vector2){b.x - a.x, b.y - a.y};
    if (event.touchAction == TOUCH_ACTION_DOWN) {
      zr_touch.start = a;
      zr_touch.second = b;
    } else {
      zr_touch.pinchAngle = zr_touch_angle(a, b);
    }
    if (zr_touch_distance(a, zr_touch.start) >= 0.005f ||
        zr_touch_distance(b, zr_touch.second) >= 0.005f) {
      GESTURES.current =
          zr_touch_distance(zr_touch.start, zr_touch.second) > zr_touch_distance(a, b)
              ? GESTURE_PINCH_IN
              : GESTURE_PINCH_OUT;
    } else {
      GESTURES.current = GESTURE_HOLD;
      zr_touch.holdTime = now;
    }
  }
}

static inline void UpdateGestures(void) {
  if ((GESTURES.current == GESTURE_TAP || GESTURES.current == GESTURE_DOUBLETAP) &&
      zr_touch.count < 2) {
    GESTURES.current = GESTURE_HOLD;
    zr_touch.holdTime = GetTime();
  } else if (GESTURES.current & (GESTURE_SWIPE_RIGHT | GESTURE_SWIPE_LEFT |
                                 GESTURE_SWIPE_UP | GESTURE_SWIPE_DOWN)) {
    GESTURES.current = GESTURE_NONE;
  }
}

static inline float GetGestureHoldDuration(void) {
  return GESTURES.current == GESTURE_HOLD ? (float)(GetTime() - zr_touch.holdTime) : 0;
}

static inline Vector2 GetGestureDragVector(void) {
  return zr_touch.drag;
}

static inline float GetGestureDragAngle(void) {
  return zr_touch.dragAngle;
}

static inline Vector2 GetGesturePinchVector(void) {
  return zr_touch.pinch;
}

static inline float GetGesturePinchAngle(void) {
  return zr_touch.pinchAngle;
}
