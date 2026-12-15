/* Adapted from raylib 6.2 by Ramon Santamaria. Altered for header-only C99 and portable
 * ZX storage. See RAYLIB-LICENSE. */
static inline void SetWindowSize(int width, int height);

typedef struct {
  int x;
  int y;
} Point;

typedef struct {
  unsigned int width;
  unsigned int height;
} Size;

typedef struct CoreData {
  struct {
    const char *title;
    unsigned int flags;
    bool ready;
    bool shouldClose;
    bool resizedLastFrame;
    bool eventWaiting;
    bool usingFbo;
    Size display;
    Size screen;
    Point position;
    Size previousScreen;
    Point previousPosition;
    Size render;
    Point renderOffset;
    Size currentFbo;
    Size screenMin;
    Size screenMax;
    Matrix screenScale;
    char **dropFilepaths;
    unsigned int dropFileCount;
  } Window;

  struct {
    const char *basePath;
  } Storage;

  struct {
    struct {
      int exitKey;
      char currentKeyState[512];
      char previousKeyState[512];
      char keyRepeatInFrame[512];
      int keyPressedQueue[16];
      int keyPressedQueueCount;
      int charPressedQueue[16];
      int charPressedQueueCount;
    } Keyboard;

    struct {
      Vector2 offset;
      Vector2 scale;
      Vector2 currentPosition;
      Vector2 previousPosition;
      Vector2 lockedPosition;
      int cursor;
      bool cursorHidden;
      bool cursorLocked;
      bool cursorOnScreen;
      char currentButtonState[8];
      char previousButtonState[8];
      Vector2 currentWheelMove;
      Vector2 previousWheelMove;
    } Mouse;

    struct {
      int pointCount;
      int pointId[10];
      Vector2 position[10];
      Vector2 previousPosition[10];
      char currentTouchState[10];
      char previousTouchState[10];
    } Touch;

    struct {
      int lastButtonPressed;
      int axisCount[4];
      bool ready[4];
      char name[4][64];
      char currentButtonState[4][32];
      char previousButtonState[4][32];
      float axisState[4][8];
    } Gamepad;
  } Input;

  struct {
    double current;
    double previous;
    double update;
    double draw;
    double frame;
    double target;
    double base, total, lastSample, samples[30];
    int count, nextSample;
    unsigned int frameCounter;
  } Time;
} CoreData;

static CoreData CORE;

static struct {
  int current;
  unsigned int enabledFlags;
} GESTURES;

typedef enum AutomationEventType {
  EVENT_NONE = 0,
  INPUT_KEY_UP,
  INPUT_KEY_DOWN,
  INPUT_KEY_PRESSED,
  INPUT_KEY_RELEASED,
  INPUT_MOUSE_BUTTON_UP,
  INPUT_MOUSE_BUTTON_DOWN,
  INPUT_MOUSE_POSITION,
  INPUT_MOUSE_WHEEL_MOTION,
  INPUT_GAMEPAD_CONNECT,
  INPUT_GAMEPAD_DISCONNECT,
  INPUT_GAMEPAD_BUTTON_UP,
  INPUT_GAMEPAD_BUTTON_DOWN,
  INPUT_GAMEPAD_AXIS_MOTION,
  INPUT_TOUCH_UP,
  INPUT_TOUCH_DOWN,
  INPUT_TOUCH_POSITION,
  INPUT_GESTURE,
  WINDOW_CLOSE,
  WINDOW_MAXIMIZE,
  WINDOW_MINIMIZE,
  WINDOW_RESIZE,
  ACTION_TAKE_SCREENSHOT,
  ACTION_SETTARGETFPS
} AutomationEventType;

static inline bool IsKeyPressed(int key);
static inline bool IsKeyPressedRepeat(int key);
static inline bool IsKeyDown(int key);
static inline bool IsKeyReleased(int key);
static inline bool IsKeyUp(int key);
static inline int GetKeyPressed(void);
static inline int GetCharPressed(void);
static inline void SetExitKey(int key);
static inline bool IsGamepadAvailable(int gamepad);
static inline const char *GetGamepadName(int gamepad);
static inline bool IsGamepadButtonPressed(int gamepad, int button);
static inline bool IsGamepadButtonDown(int gamepad, int button);
static inline bool IsGamepadButtonReleased(int gamepad, int button);
static inline bool IsGamepadButtonUp(int gamepad, int button);
static inline int GetGamepadButtonPressed(void);
static inline int GetGamepadAxisCount(int gamepad);
static inline float GetGamepadAxisMovement(int gamepad, int axis);
static inline bool IsMouseButtonPressed(int button);
static inline bool IsMouseButtonDown(int button);
static inline bool IsMouseButtonReleased(int button);
static inline bool IsMouseButtonUp(int button);
static inline int GetMouseX(void);
static inline int GetMouseY(void);
static inline Vector2 GetMousePosition(void);
static inline Vector2 GetMouseDelta(void);
static inline void SetMouseOffset(int offsetX, int offsetY);
static inline void SetMouseScale(float scaleX, float scaleY);
static inline float GetMouseWheelMove(void);
static inline Vector2 GetMouseWheelMoveV(void);
static inline int GetTouchX(void);
static inline int GetTouchY(void);
static inline Vector2 GetTouchPosition(int index);
static inline int GetTouchPointId(int index);
static inline int GetTouchPointCount(void);
static inline void PlayAutomationEvent(AutomationEvent event);

static inline bool IsKeyPressed(int key) {
  bool pressed = false;
  if ((key > 0) && (key < 512)) {
    if ((CORE.Input.Keyboard.previousKeyState[key] == 0) &&
        (CORE.Input.Keyboard.currentKeyState[key] == 1)) {
      pressed = true;
    }
  }
  return pressed;
}

static inline bool IsKeyPressedRepeat(int key) {
  bool repeat = false;
  if ((key > 0) && (key < 512)) {
    if (CORE.Input.Keyboard.keyRepeatInFrame[key] == 1) {
      repeat = true;
    }
  }
  return repeat;
}

static inline bool IsKeyDown(int key) {
  bool down = false;
  if ((key > 0) && (key < 512)) {
    if (CORE.Input.Keyboard.currentKeyState[key] == 1) {
      down = true;
    }
  }
  return down;
}

static inline bool IsKeyReleased(int key) {
  bool released = false;
  if ((key > 0) && (key < 512)) {
    if ((CORE.Input.Keyboard.previousKeyState[key] == 1) &&
        (CORE.Input.Keyboard.currentKeyState[key] == 0)) {
      released = true;
    }
  }
  return released;
}

static inline bool IsKeyUp(int key) {
  bool up = false;
  if ((key > 0) && (key < 512)) {
    if (CORE.Input.Keyboard.currentKeyState[key] == 0) {
      up = true;
    }
  }
  return up;
}

static inline int GetKeyPressed(void) {
  int value = 0;
  if (CORE.Input.Keyboard.keyPressedQueueCount > 0) {
    value = CORE.Input.Keyboard.keyPressedQueue[0];
    for (int i = 0; i < (CORE.Input.Keyboard.keyPressedQueueCount - 1); i++) {
      CORE.Input.Keyboard.keyPressedQueue[i] =
          CORE.Input.Keyboard.keyPressedQueue[i + 1];
    }
    CORE.Input.Keyboard.keyPressedQueue[CORE.Input.Keyboard.keyPressedQueueCount - 1] =
        0;
    CORE.Input.Keyboard.keyPressedQueueCount--;
  }
  return value;
}

static inline int GetCharPressed(void) {
  int value = 0;
  if (CORE.Input.Keyboard.charPressedQueueCount > 0) {
    value = CORE.Input.Keyboard.charPressedQueue[0];
    for (int i = 0; i < (CORE.Input.Keyboard.charPressedQueueCount - 1); i++) {
      CORE.Input.Keyboard.charPressedQueue[i] =
          CORE.Input.Keyboard.charPressedQueue[i + 1];
    }
    CORE.Input.Keyboard
        .charPressedQueue[CORE.Input.Keyboard.charPressedQueueCount - 1] = 0;
    CORE.Input.Keyboard.charPressedQueueCount--;
  }
  return value;
}

static inline void SetExitKey(int key) {
  CORE.Input.Keyboard.exitKey = key;
}

static inline bool IsGamepadAvailable(int gamepad) {
  bool result = false;
  if ((gamepad >= 0) && (gamepad < 4) && CORE.Input.Gamepad.ready[gamepad]) {
    result = true;
  }
  return result;
}

static inline const char *GetGamepadName(int gamepad) {
  const char *name = NULL;
  if ((gamepad >= 0) && (gamepad < 4)) {
    name = CORE.Input.Gamepad.name[gamepad];
  }
  return name;
}

static inline bool IsGamepadButtonPressed(int gamepad, int button) {
  bool pressed = false;
  if ((gamepad >= 0) && (gamepad < 4) && CORE.Input.Gamepad.ready[gamepad] &&
      (button >= 0) && (button < 32)) {
    if ((CORE.Input.Gamepad.previousButtonState[gamepad][button] == 0) &&
        (CORE.Input.Gamepad.currentButtonState[gamepad][button] == 1)) {
      pressed = true;
    }
  }
  return pressed;
}

static inline bool IsGamepadButtonDown(int gamepad, int button) {
  bool down = false;
  if ((gamepad >= 0) && (gamepad < 4) && CORE.Input.Gamepad.ready[gamepad] &&
      (button >= 0) && (button < 32)) {
    if (CORE.Input.Gamepad.currentButtonState[gamepad][button] == 1) {
      down = true;
    }
  }
  return down;
}

static inline bool IsGamepadButtonReleased(int gamepad, int button) {
  bool released = false;
  if ((gamepad >= 0) && (gamepad < 4) && CORE.Input.Gamepad.ready[gamepad] &&
      (button >= 0) && (button < 32)) {
    if ((CORE.Input.Gamepad.previousButtonState[gamepad][button] == 1) &&
        (CORE.Input.Gamepad.currentButtonState[gamepad][button] == 0)) {
      released = true;
    }
  }
  return released;
}

static inline bool IsGamepadButtonUp(int gamepad, int button) {
  bool up = false;
  if ((gamepad >= 0) && (gamepad < 4) && CORE.Input.Gamepad.ready[gamepad] &&
      (button >= 0) && (button < 32)) {
    if (CORE.Input.Gamepad.currentButtonState[gamepad][button] == 0) {
      up = true;
    }
  }
  return up;
}

static inline int GetGamepadButtonPressed(void) {
  return CORE.Input.Gamepad.lastButtonPressed;
}

static inline int GetGamepadAxisCount(int gamepad) {
  int result = 0;
  if ((gamepad >= 0) && (gamepad < 4)) {
    result = CORE.Input.Gamepad.axisCount[gamepad];
  }
  return result;
}

static inline float GetGamepadAxisMovement(int gamepad, int axis) {
  float value =
      ((axis == GAMEPAD_AXIS_LEFT_TRIGGER) || (axis == GAMEPAD_AXIS_RIGHT_TRIGGER))
          ? -1.0f
          : 0.0f;
  if ((gamepad >= 0) && (gamepad < 4) && CORE.Input.Gamepad.ready[gamepad] &&
      (axis >= 0) && (axis < 8)) {
    float movement = (value < 0.0f) ? CORE.Input.Gamepad.axisState[gamepad][axis]
                                    : fabs(CORE.Input.Gamepad.axisState[gamepad][axis]);
    if (movement > value) {
      value = CORE.Input.Gamepad.axisState[gamepad][axis];
    }
  }
  return value;
}

static inline bool IsMouseButtonPressed(int button) {
  bool pressed = false;
  if ((button >= 0) && (button <= MOUSE_BUTTON_BACK)) {
    if ((CORE.Input.Mouse.currentButtonState[button] == 1) &&
        (CORE.Input.Mouse.previousButtonState[button] == 0)) {
      pressed = true;
    }
    if ((CORE.Input.Touch.currentTouchState[button] == 1) &&
        (CORE.Input.Touch.previousTouchState[button] == 0)) {
      pressed = true;
    }
  }
  return pressed;
}

static inline bool IsMouseButtonDown(int button) {
  bool down = false;
  if ((button >= 0) && (button <= MOUSE_BUTTON_BACK)) {
    if (CORE.Input.Mouse.currentButtonState[button] == 1) {
      down = true;
    }
    if (CORE.Input.Touch.currentTouchState[button] == 1) {
      down = true;
    }
  }
  return down;
}

static inline bool IsMouseButtonReleased(int button) {
  bool released = false;
  if ((button >= 0) && (button <= MOUSE_BUTTON_BACK)) {
    if ((CORE.Input.Mouse.currentButtonState[button] == 0) &&
        (CORE.Input.Mouse.previousButtonState[button] == 1)) {
      released = true;
    }
    if ((CORE.Input.Touch.currentTouchState[button] == 0) &&
        (CORE.Input.Touch.previousTouchState[button] == 1)) {
      released = true;
    }
  }
  return released;
}

static inline bool IsMouseButtonUp(int button) {
  bool up = false;
  if ((button >= 0) && (button <= MOUSE_BUTTON_BACK)) {
    if (CORE.Input.Mouse.currentButtonState[button] == 0) {
      up = true;
    }
    if (CORE.Input.Touch.currentTouchState[button] == 0) {
      up = true;
    }
  }
  return up;
}

static inline int GetMouseX(void) {
  int mouseX = (int)((CORE.Input.Mouse.currentPosition.x + CORE.Input.Mouse.offset.x) *
                     CORE.Input.Mouse.scale.x);
  return mouseX;
}

static inline int GetMouseY(void) {
  int mouseY = (int)((CORE.Input.Mouse.currentPosition.y + CORE.Input.Mouse.offset.y) *
                     CORE.Input.Mouse.scale.y);
  return mouseY;
}

static inline Vector2 GetMousePosition(void) {
  Vector2 position = {0};
  position.x = (CORE.Input.Mouse.currentPosition.x + CORE.Input.Mouse.offset.x) *
               CORE.Input.Mouse.scale.x;
  position.y = (CORE.Input.Mouse.currentPosition.y + CORE.Input.Mouse.offset.y) *
               CORE.Input.Mouse.scale.y;
  return position;
}

static inline Vector2 GetMouseDelta(void) {
  Vector2 delta = {0};
  delta.x = (CORE.Input.Mouse.currentPosition.x - CORE.Input.Mouse.previousPosition.x) *
            CORE.Input.Mouse.scale.x;
  delta.y = (CORE.Input.Mouse.currentPosition.y - CORE.Input.Mouse.previousPosition.y) *
            CORE.Input.Mouse.scale.y;
  return delta;
}

static inline void SetMouseOffset(int offsetX, int offsetY) {
  CORE.Input.Mouse.offset = (Vector2){(float)offsetX, (float)offsetY};
}

static inline void SetMouseScale(float scaleX, float scaleY) {
  CORE.Input.Mouse.scale = (Vector2){scaleX, scaleY};
}

static inline float GetMouseWheelMove(void) {
  float result = 0.0f;
  if (fabs(CORE.Input.Mouse.currentWheelMove.x) >
      fabs(CORE.Input.Mouse.currentWheelMove.y)) {
    result = CORE.Input.Mouse.currentWheelMove.x;
  } else {
    result = CORE.Input.Mouse.currentWheelMove.y;
  }
  return result;
}

static inline Vector2 GetMouseWheelMoveV(void) {
  Vector2 result = {0};
  result = CORE.Input.Mouse.currentWheelMove;
  return result;
}

static inline int GetTouchX(void) {
  int touchX = (int)CORE.Input.Touch.position[0].x;
  return touchX;
}

static inline int GetTouchY(void) {
  int touchY = (int)CORE.Input.Touch.position[0].y;
  return touchY;
}

static inline Vector2 GetTouchPosition(int index) {
  Vector2 position = {-1.0f, -1.0f};
  if (index >= 0 && index < 10) {
    position = CORE.Input.Touch.position[index];
  }
  return position;
}

static inline int GetTouchPointId(int index) {
  int id = -1;
  if (index >= 0 && index < 10) {
    id = CORE.Input.Touch.pointId[index];
  }
  return id;
}

static inline int GetTouchPointCount(void) {
  return CORE.Input.Touch.pointCount;
}

#include "automation.h"

static inline void PlayAutomationEvent(AutomationEvent event) {
  if (zr_recording) {
    return;
  }
  int index = event.params[0], button = event.params[1];
  if (event.type <= INPUT_KEY_RELEASED && (index < 0 || index >= 512)) {
    return;
  }
  if (event.type >= INPUT_MOUSE_BUTTON_UP && event.type <= INPUT_MOUSE_BUTTON_DOWN &&
      (index < 0 || index >= 8)) {
    return;
  }
  if (event.type >= INPUT_GAMEPAD_CONNECT && event.type <= INPUT_GAMEPAD_AXIS_MOTION &&
      (index < 0 || index >= 4 || button < 0 ||
       button >= (event.type == INPUT_GAMEPAD_AXIS_MOTION ? 8 : 32))) {
    return;
  }
  if (event.type >= INPUT_TOUCH_UP && event.type <= INPUT_TOUCH_POSITION &&
      (index < 0 || index >= 10)) {
    return;
  }
  {
    switch (event.type) {
    case INPUT_KEY_UP:
      CORE.Input.Keyboard.currentKeyState[event.params[0]] = false;
      break;
    case INPUT_KEY_DOWN: {
      CORE.Input.Keyboard.currentKeyState[event.params[0]] = true;
      if (CORE.Input.Keyboard.previousKeyState[event.params[0]] == false) {
        if (CORE.Input.Keyboard.keyPressedQueueCount < 16) {
          CORE.Input.Keyboard
              .keyPressedQueue[CORE.Input.Keyboard.keyPressedQueueCount] =
              event.params[0];
          CORE.Input.Keyboard.keyPressedQueueCount++;
        }
      }
    } break;
    case INPUT_MOUSE_BUTTON_UP:
      CORE.Input.Mouse.currentButtonState[event.params[0]] = false;
      break;
    case INPUT_MOUSE_BUTTON_DOWN:
      CORE.Input.Mouse.currentButtonState[event.params[0]] = true;
      break;
    case INPUT_MOUSE_POSITION: {
      CORE.Input.Mouse.currentPosition.x = (float)event.params[0];
      CORE.Input.Mouse.currentPosition.y = (float)event.params[1];
    } break;
    case INPUT_MOUSE_WHEEL_MOTION: {
      CORE.Input.Mouse.currentWheelMove.x = (float)event.params[0];
      CORE.Input.Mouse.currentWheelMove.y = (float)event.params[1];
    } break;
    case INPUT_TOUCH_UP:
      CORE.Input.Touch.currentTouchState[event.params[0]] = false;
      break;
    case INPUT_TOUCH_DOWN:
      CORE.Input.Touch.currentTouchState[event.params[0]] = true;
      break;
    case INPUT_TOUCH_POSITION: {
      CORE.Input.Touch.position[event.params[0]].x = (float)event.params[1];
      CORE.Input.Touch.position[event.params[0]].y = (float)event.params[2];
    } break;
    case INPUT_GAMEPAD_CONNECT:
      CORE.Input.Gamepad.ready[event.params[0]] = true;
      break;
    case INPUT_GAMEPAD_DISCONNECT:
      CORE.Input.Gamepad.ready[event.params[0]] = false;
      break;
    case INPUT_GAMEPAD_BUTTON_UP:
      CORE.Input.Gamepad.currentButtonState[event.params[0]][event.params[1]] = false;
      break;
    case INPUT_GAMEPAD_BUTTON_DOWN:
      CORE.Input.Gamepad.currentButtonState[event.params[0]][event.params[1]] = true;
      break;
    case INPUT_GAMEPAD_AXIS_MOTION: {
      CORE.Input.Gamepad.axisState[event.params[0]][event.params[1]] =
          ((float)event.params[2] / 32768.0f);
    } break;
    case INPUT_GESTURE:
      GESTURES.current = event.params[0];
      break;
    case WINDOW_CLOSE:
      CORE.Window.shouldClose = true;
      break;
    case WINDOW_RESIZE:
      SetWindowSize(event.params[0], event.params[1]);
      break;
    default:
      break;
    }
  }
}
