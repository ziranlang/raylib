/* SDL database syntax is shared with other consumers. The raylib adapter
 * owns mapping lifetime, platform selection and GLFW's axis transforms. */
#define ZX_PAD_HEADER_ONLY
#include "../host/gamepad.h"
#undef ZX_PAD_HEADER_ONLY

typedef struct zr_mapping {
  ZxPadMapping bindings;
  int scale[ZX_PAD_CONTROLS], offset[ZX_PAD_CONTROLS];
  struct zr_mapping *next;
} zr_mapping;

static zr_mapping *zr_mappings;

static inline void zr_clear_mappings(void) {
  while (zr_mappings) {
    zr_mapping *next = zr_mappings->next;
    free(zr_mappings);
    zr_mappings = next;
  }
}

static inline zr_mapping *zr_mapping_for(const char *guid) {
  for (zr_mapping *p = zr_mappings; p; p = p->next) {
    if (!strcmp(guid, p->bindings.guid)) {
      return p;
    }
  }
  return NULL;
}

static inline bool zr_parse_mapping(zr_mapping *out, char *line, const char *platform) {
  const char *field = zx_pad_identity(&out->bindings, line);
  if (!field) {
    return false;
  }
  while (*field) {
    if (*field == '+' || *field == '-') {
      return false;
    }
    const char *end = strchr(field, ',');
    if (!end) {
      end = field + strlen(field);
    }
    const char *colon = memchr(field, ':', end - field);
    if (colon && colon - field < 32) {
      char name[32] = {0};
      memcpy(name, field, colon - field);
      const char *value = colon + 1;
      int id = zx_pad_control(name);
      if (!strcmp(name, "platform")) {
        if (!platform[0] || strncmp(value, platform, strlen(platform))) {
          return false;
        }
      } else if (id >= 0 && value < end) {
        int half = *value == '+' ? 1 : *value == '-' ? -1 : 0;
        value += half != 0;
        int invert = end[-1] == '~';
        ZxPadInput input;
        if (zx_pad_binding(&input, value, end - invert)) {
          out->bindings.inputs[id] = input;
          out->scale[id] = (half ? 2 : 1) * (invert ? -1 : 1);
          out->offset[id] = invert ? half : -half;
        }
      }
    }
    field = *end ? end + 1 : end;
  }
  return true;
}

static inline int SetGamepadMappings(const char *text) {
  if (!text || !IsWindowReady()) {
    return 0;
  }
  char platform[32] = {0};
  zr_window_string(zr_window_request("gamepadPlatform", 0, 0, zx_null()), platform,
                   sizeof platform);
  while (*text) {
    const char *end = text;
    while (*end && *end != '\n' && *end != '\r') {
      end++;
    }
    char line[1024];
    if (isxdigit((unsigned char)*text) && (size_t)(end - text) < sizeof line) {
      memcpy(line, text, end - text);
      line[end - text] = 0;
      zr_mapping parsed = {0};
      if (zr_parse_mapping(&parsed, line, platform)) {
        zr_mapping *slot = zr_mapping_for(parsed.bindings.guid);
        if (!slot) {
          slot = calloc(1, sizeof(*slot));
          if (!slot) {
            return 0;
          }
          slot->next = zr_mappings;
          zr_mappings = slot;
        }
        parsed.next = slot->next;
        *slot = parsed;
      }
    }
    text = *end ? end + 1 : end;
  }
  return 1;
}

static inline zx_value zr_gamepad_effect(float leftMotor, float rightMotor,
                                         float duration) {
  leftMotor = zr_clamp(leftMotor, 0, 1);
  rightMotor = zr_clamp(rightMotor, 0, 1);
  duration = zr_clamp(duration, 0, 2);
  zx_value motors = zx_array();
  zx_value platform = zr_window_query("gamepadPlatform", 0, 0);
  // raylib's Web backend assigns the left motor to the weak actuator.
  if (zxv_equal(platform, zxv_string("Web"))) {
    zx_set(motors, 0, rightMotor);
    zx_set(motors, 1, leftMotor);
  } else {
    // raylib truncates the two SDL amplitudes to unsigned 16-bit values.
    zx_set(motors, 0, (int)(leftMotor * 65535.0f) / 65535.0);
    zx_set(motors, 1, (int)(rightMotor * 65535.0f) / 65535.0);
  }
  zx_set(motors, 2, duration * 1000.0f);
  return motors;
}

static inline void SetGamepadVibration(int gamepad, float leftMotor, float rightMotor,
                                       float duration) {
  if (!zr_host_window || !IsGamepadAvailable(gamepad) || !(duration > 0) ||
      !isfinite(leftMotor) || !isfinite(rightMotor)) {
    return;
  }
  zx_value motors = zr_gamepad_effect(leftMotor, rightMotor, duration);
  if (zxv_equal(zr_window_request("gamepadVibrate", gamepad, 0, motors),
                zxv_boolean(0))) {
    TraceLog(LOG_WARNING, "Could not start gamepad vibration");
  }
}

typedef struct {
  char guid[33], name[64];
  float axes[64];
  unsigned char buttons[256], hats[16];
  int na, nb, nh;
  bool hasStandard;
  ZxPadMapping standard;
} zr_pad_sample;

static inline void zr_gamepad_sample(int pad, const zr_pad_sample *s) {
  zr_mapping *custom = zr_mapping_for(s->guid);
  const ZxPadMapping *map = custom ? &custom->bindings : &s->standard;
  bool valid = custom != NULL || s->hasStandard;
  for (int i = 0; i < ZX_PAD_CONTROLS; i++) {
    ZxPadInput v = map->inputs[i];
    if ((v.type == ZX_PAD_AXIS && v.index >= s->na) ||
        (v.type == ZX_PAD_BUTTON && v.index >= s->nb) ||
        (v.type == ZX_PAD_HAT && v.index >= s->nh)) {
      valid = false;
    }
  }
  CORE.Input.Gamepad.ready[pad] = true;
  CORE.Input.Gamepad.axisCount[pad] = 6;
  memcpy(CORE.Input.Gamepad.name[pad], s->name, sizeof s->name);
  char *buttons = CORE.Input.Gamepad.currentButtonState[pad];
  memcpy(CORE.Input.Gamepad.previousButtonState[pad], buttons, 32);
  float *axes = CORE.Input.Gamepad.axisState[pad];
  /* GLFW button iteration order determines which simultaneous press wins. */
  static const int controls[] = {6,  7,  8,  9,  15, 16, 10, 12,
                                 11, 13, 14, 17, 20, 18, 19};
  static const int codes[] = {
      GAMEPAD_BUTTON_RIGHT_FACE_DOWN, GAMEPAD_BUTTON_RIGHT_FACE_RIGHT,
      GAMEPAD_BUTTON_RIGHT_FACE_LEFT, GAMEPAD_BUTTON_RIGHT_FACE_UP,
      GAMEPAD_BUTTON_LEFT_TRIGGER_1,  GAMEPAD_BUTTON_RIGHT_TRIGGER_1,
      GAMEPAD_BUTTON_MIDDLE_LEFT,     GAMEPAD_BUTTON_MIDDLE_RIGHT,
      GAMEPAD_BUTTON_MIDDLE,          GAMEPAD_BUTTON_LEFT_THUMB,
      GAMEPAD_BUTTON_RIGHT_THUMB,     GAMEPAD_BUTTON_LEFT_FACE_UP,
      GAMEPAD_BUTTON_LEFT_FACE_RIGHT, GAMEPAD_BUTTON_LEFT_FACE_DOWN,
      GAMEPAD_BUTTON_LEFT_FACE_LEFT};
  for (int i = 0; i < ZX_PAD_CONTROLS; i++) {
    int id = i < 6 ? i : controls[i - 6];
    ZxPadInput v = map->inputs[id];
    float value = 0;
    if (valid && v.type) {
      value = zx_pad_read(map, id, s->axes, s->na, s->buttons, s->nb, s->hats, s->nh);
      if (v.type == ZX_PAD_AXIS) {
        int scale = custom ? custom->scale[id] : 1;
        int offset = custom ? custom->offset[id] : 0;
        value = value * scale + offset;
        if (i >= 6) {
          value = offset < 0 || (!offset && scale > 0) ? value >= 0 : value <= 0;
        }
      } else if (i < 6) {
        value = value * 2 - 1;
      }
    }
    if (i < 6) {
      axes[i] = !valid && i >= 4 ? -1 : zr_clamp(value, -1, 1);
    } else {
      int button = codes[i - 6];
      buttons[button] = value != 0;
      if (buttons[button]) {
        CORE.Input.Gamepad.lastButtonPressed = button;
      }
    }
  }
  for (int i = 0; i < 2; i++) {
    int button = i ? GAMEPAD_BUTTON_RIGHT_TRIGGER_2 : GAMEPAD_BUTTON_LEFT_TRIGGER_2;
    buttons[button] = axes[i + 4] > 0.1f;
    if (buttons[button]) {
      CORE.Input.Gamepad.lastButtonPressed = button;
    }
  }
}

static inline void zr_poll_gamepads(void) {
  CORE.Input.Gamepad.lastButtonPressed = GAMEPAD_BUTTON_UNKNOWN;
  zx_value records = zr_window_query("gamepads", 0, 0);
  for (int i = 0; i < 4; i++) {
    CORE.Input.Gamepad.name[i][0] = 0;
    if (!zxv_is_array(records) || i >= zx_length(records)) {
      continue;
    }
    zx_value record = zx_get(records, i);
    if (!zxv_is_array(record) || zx_length(record) != 6) {
      continue;
    }
    zx_value axes = zx_get(record, 2), buttons = zx_get(record, 3);
    zx_value hats = zx_get(record, 4), bindings = zx_get(record, 5);
    if (!zxv_is_array(axes) || !zxv_is_array(buttons) || !zxv_is_array(hats) ||
        !zxv_is_array(bindings)) {
      continue;
    }
    zr_pad_sample s = {0};
    zr_window_string(zx_get(record, 0), s.name, sizeof s.name);
    zr_window_string(zx_get(record, 1), s.guid, sizeof s.guid);
    s.na = zx_length(axes);
    s.nb = zx_length(buttons);
    s.nh = zx_length(hats);
    if (s.na > 64 || s.nb > 256 || s.nh > 16) {
      continue;
    }
    for (int j = 0; j < s.na; j++) {
      s.axes[j] = zx_number(zx_get(axes, j));
    }
    for (int j = 0; j < s.nb; j++) {
      s.buttons[j] = zr_window_number(zx_get(buttons, j));
    }
    for (int j = 0; j < s.nh; j++) {
      s.hats[j] = zr_window_number(zx_get(hats, j));
    }
    s.hasStandard = zx_length(bindings) == 3 * ZX_PAD_CONTROLS;
    if (s.hasStandard) {
      for (int j = 0; j < ZX_PAD_CONTROLS; j++) {
        s.standard.inputs[j] =
            (ZxPadInput){zr_window_number(zx_get(bindings, 3 * j)),
                         zr_window_number(zx_get(bindings, 3 * j + 1)),
                         zr_window_number(zx_get(bindings, 3 * j + 2))};
      }
    }
    zr_gamepad_sample(i, &s);
  }
}
