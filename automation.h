/* Text automation lists and per-frame input recording, adapted from raylib
 * 6.2 rcore.c for the ZX input state. See RAYLIB-LICENSE. */
static AutomationEventList *zr_event_list;
static bool zr_recording;

static inline AutomationEventList LoadAutomationEventList(const char *path) {
  AutomationEventList list = {16384, 0, calloc(16384, sizeof(AutomationEvent))};
  if (!list.events) {
    return (AutomationEventList){0};
  }
  if (!path) {
    return list;
  }
  char *text = LoadFileText(path);
  char *line = text;
  while (line && *line && list.count < list.capacity) {
    char *next = strchr(line, '\n');
    if (next) {
      *next++ = 0;
    }
    if (*line == 'e' && (line[1] == ' ' || line[1] == '\t')) {
      char *p = line + 1;
      int fields[6];
      int i = 0;
      for (; i < 6; i++) {
        char *end;
        long value = strtol(p, &end, 10);
        if (end == p || value < -2147483647L - 1 || value > 2147483647L) {
          break;
        }
        fields[i] = value;
        p = end;
      }
      if (i == 6 && fields[0] >= 0 && fields[1] >= 0) {
        list.events[list.count++] = (AutomationEvent){
            fields[0], fields[1], {fields[2], fields[3], fields[4], fields[5]}};
      }
    }
    line = next;
  }
  UnloadFileText(text);
  return list;
}

static inline void UnloadAutomationEventList(AutomationEventList list) {
  if (zr_event_list && zr_event_list->events == list.events) {
    zr_recording = false;
    zr_event_list = NULL;
  }
  free(list.events);
}

static inline bool ExportAutomationEventList(AutomationEventList list,
                                             const char *path) {
  if (!path || list.count > list.capacity || list.count > 16777215 ||
      (list.count && !list.events)) {
    return false;
  }
  int size = 32 + list.count * 96;
  char *text = malloc(size);
  if (!text) {
    return false;
  }
  int used = snprintf(text, size, "c %u\n", list.count);
  for (unsigned int i = 0; i < list.count; i++) {
    AutomationEvent e = list.events[i];
    used += snprintf(text + used, size - used, "e %u %u %d %d %d %d\n", e.frame, e.type,
                     e.params[0], e.params[1], e.params[2], e.params[3]);
  }
  bool saved = SaveFileText(path, text);
  free(text);
  return saved;
}

static inline void SetAutomationEventList(AutomationEventList *list) {
  zr_event_list = list;
}

static inline void SetAutomationEventBaseFrame(int frame) {
  CORE.Time.frameCounter = frame;
}

static inline void StartAutomationEventRecording(void) {
  zr_recording = true;
}

static inline void StopAutomationEventRecording(void) {
  zr_recording = false;
}

static inline void zr_record(unsigned int type, int a, int b, int c) {
  AutomationEventList *list = zr_event_list;
  if (list && list->events && list->count < list->capacity) {
    list->events[list->count++] =
        (AutomationEvent){CORE.Time.frameCounter, type, {a, b, c, 0}};
  }
}

static inline bool zr_moved(Vector2 a, Vector2 b) {
  return (int)a.x != (int)b.x || (int)a.y != (int)b.y;
}

static inline void zr_record_input(void) {
  if (!zr_recording || !zr_event_list) {
    return;
  }
  for (int i = 0; i < 512; i++) {
    if (CORE.Input.Keyboard.currentKeyState[i]) {
      zr_record(INPUT_KEY_DOWN, i, 0, 0);
    } else if (CORE.Input.Keyboard.previousKeyState[i]) {
      zr_record(INPUT_KEY_UP, i, 0, 0);
    }
  }
  for (int i = 0; i < 8; i++) {
    if (CORE.Input.Mouse.currentButtonState[i]) {
      zr_record(INPUT_MOUSE_BUTTON_DOWN, i, 0, 0);
    } else if (CORE.Input.Mouse.previousButtonState[i]) {
      zr_record(INPUT_MOUSE_BUTTON_UP, i, 0, 0);
    }
  }
  Vector2 pos = CORE.Input.Mouse.currentPosition,
          wheel = CORE.Input.Mouse.currentWheelMove;
  if (zr_moved(pos, CORE.Input.Mouse.previousPosition)) {
    zr_record(INPUT_MOUSE_POSITION, pos.x, pos.y, 0);
  }
  if (zr_moved(wheel, CORE.Input.Mouse.previousWheelMove)) {
    zr_record(INPUT_MOUSE_WHEEL_MOTION, wheel.x, wheel.y, 0);
  }
  for (int i = 0; i < 10; i++) {
    if (CORE.Input.Touch.currentTouchState[i]) {
      zr_record(INPUT_TOUCH_DOWN, i, 0, 0);
    } else if (CORE.Input.Touch.previousTouchState[i]) {
      zr_record(INPUT_TOUCH_UP, i, 0, 0);
    }
    Vector2 point = CORE.Input.Touch.position[i];
    if (zr_moved(point, CORE.Input.Touch.previousPosition[i])) {
      zr_record(INPUT_TOUCH_POSITION, i, point.x, point.y);
    }
  }
  for (int i = 0; i < 4; i++) {
    for (int j = 0; j < 32; j++) {
      if (CORE.Input.Gamepad.currentButtonState[i][j]) {
        zr_record(INPUT_GAMEPAD_BUTTON_DOWN, i, j, 0);
      } else if (CORE.Input.Gamepad.previousButtonState[i][j]) {
        zr_record(INPUT_GAMEPAD_BUTTON_UP, i, j, 0);
      }
    }
    for (int j = 0; j < 8; j++) {
      float rest =
          (j == GAMEPAD_AXIS_LEFT_TRIGGER || j == GAMEPAD_AXIS_RIGHT_TRIGGER) ? -1 : 0;
      if (GetGamepadAxisMovement(i, j) != rest) {
        zr_record(INPUT_GAMEPAD_AXIS_MOTION, i, j,
                  CORE.Input.Gamepad.axisState[i][j] * 32768);
      }
    }
  }
  if (GESTURES.current) {
    zr_record(INPUT_GESTURE, GESTURES.current, 0, 0);
  }
}
