/* Adapted from raygui 5.0, Copyright (c) 2014-2026 Ramon Santamaria.
   Modified for portable C99, caller-owned font atlases and ZX. See RAYGUI-LICENSE. */
#ifndef ZIRAN_RAYGUI_H
#define ZIRAN_RAYGUI_H
#include "raylib.h"
#define RAYGUI_VERSION "5.0"
#define RAYGUI_VERSION_MAJOR 5
#define RAYGUI_VERSION_MINOR 0
#define RAYGUI_VERSION_PATCH 0

/* Programs supply their own 16x16 monochrome icons through GuiGetIcons(). */
static unsigned int zgui_icons[512 * 8];
static int guiIconScale = 1;

static inline void GuiSetIconScale(int scale) {
  if (scale > 0) {
    guiIconScale = scale;
  }
}

static inline unsigned int *GuiGetIcons(void) {
  return zgui_icons;
}

static inline void GuiDrawIcon(int id, int x, int y, int size, Color tint) {
  if (id < 0 || id >= 512 || size <= 0) {
    return;
  }
  for (int i = 0; i < 256; i++) {
    if (zgui_icons[id * 8 + i / 32] & (1U << (i % 32))) {
      DrawRectangle(x + i % 16 * size, y + i / 16 * size, size, size, tint);
    }
  }
}

typedef struct GuiStyleProp {
  unsigned short controlId;
  unsigned short propertyId;
  int propertyValue;
} GuiStyleProp;

typedef enum {
  RESULT_NONE = 0,
  RESULT_PRESSED = 1,
  RESULT_CHANGED = 2,
  RESULT_TAB_CLOSE = 4
} GuiResult;

typedef enum {
  STATE_NORMAL = 0,
  STATE_FOCUSED,
  STATE_PRESSED,
  STATE_DISABLED
} GuiState;

typedef enum {
  TEXT_ALIGN_LEFT = 0,
  TEXT_ALIGN_CENTER,
  TEXT_ALIGN_RIGHT
} GuiTextAlignment;

typedef enum {
  TEXT_ALIGN_TOP = 0,
  TEXT_ALIGN_MIDDLE,
  TEXT_ALIGN_BOTTOM
} GuiTextAlignmentVertical;

typedef enum { TEXT_WRAP_NONE = 0, TEXT_WRAP_CHAR, TEXT_WRAP_WORD } GuiTextWrapMode;

typedef enum {
  DEFAULT = 0,
  LABEL = 1,
  BUTTON = 2,
  TOGGLE = 3,
  SLIDER = 4,
  PROGRESSBAR = 5,
  CHECKBOX = 6,
  COMBOBOX = 7,
  DROPDOWNBOX = 8,
  TEXTBOX = 9,
  VALUEBOX = 10,
  TABBAR = 11,
  LISTVIEW = 12,
  COLORPICKER = 13,
  SCROLLBAR = 14,
  STATUSBAR = 15
} GuiControl;

typedef enum {
  BORDER_COLOR_NORMAL = 0,
  BASE_COLOR_NORMAL = 1,
  TEXT_COLOR_NORMAL = 2,
  BORDER_COLOR_FOCUSED = 3,
  BASE_COLOR_FOCUSED = 4,
  TEXT_COLOR_FOCUSED = 5,
  BORDER_COLOR_PRESSED = 6,
  BASE_COLOR_PRESSED = 7,
  TEXT_COLOR_PRESSED = 8,
  BORDER_COLOR_DISABLED = 9,
  BASE_COLOR_DISABLED = 10,
  TEXT_COLOR_DISABLED = 11,
  BORDER_WIDTH = 12,
  TEXT_PADDING = 13,
  TEXT_ALIGNMENT = 14,
  BASEPROP16 = 15
} GuiControlProperty;

typedef enum {
  TEXT_SIZE = 16,
  TEXT_SPACING = 17,
  LINE_COLOR = 18,
  BACKGROUND_COLOR = 19,
  TEXT_LINE_SPACING = 20,
  TEXT_ALIGNMENT_VERTICAL = 21,
  TEXT_WRAP_MODE = 22,
  EXTPROP08 = 23
} GuiDefaultProperty;

typedef enum { GROUP_PADDING = 16, GROUP_WIDTH_FULL } GuiToggleProperty;

typedef enum { SLIDER_WIDTH = 16, SLIDER_PADDING } GuiSliderProperty;

typedef enum {
  PROGRESS_PADDING = 16,
  PROGRESS_SIDE,
} GuiProgressBarProperty;

typedef enum {
  ARROWS_SIZE = 16,
  ARROWS_VISIBLE,
  SCROLL_SLIDER_PADDING,
  SCROLL_SLIDER_SIZE,
  SCROLL_PADDING,
  SCROLL_SPEED,
} GuiScrollBarProperty;

typedef enum { CHECK_PADDING = 16 } GuiCheckBoxProperty;

typedef enum { COMBO_BUTTON_WIDTH = 16, COMBO_BUTTON_SPACING } GuiComboBoxProperty;

typedef enum {
  ARROW_PADDING = 16,
  DROPDOWN_ITEMS_SPACING,
  DROPDOWN_ARROW_HIDDEN,
  DROPDOWN_ROLL_UP
} GuiDropdownBoxProperty;

typedef enum {
  TEXT_READONLY = 16,
} GuiTextBoxProperty;

typedef enum {
  SPINNER_BUTTON_WIDTH = 16,
  SPINNER_BUTTON_SPACING,
} GuiValueBoxProperty;

typedef enum {
  TAB_ITEMS_WIDTH = 16,
  TAB_CLOSE_BUTTON,
  TAB_LINE_SIDE,
} GuiTabBarProperty;

typedef enum {
  LIST_ITEMS_HEIGHT = 16,
  LIST_ITEMS_SPACING,
  SCROLLBAR_WIDTH,
  SCROLLBAR_SIDE,
  LIST_ITEMS_BORDER_NORMAL,
  LIST_ITEMS_BORDER_WIDTH
} GuiListViewProperty;

typedef enum {
  COLOR_SELECTOR_SIZE = 16,
  HUEBAR_WIDTH,
  HUEBAR_PADDING,
  HUEBAR_SELECTOR_HEIGHT,
  HUEBAR_SELECTOR_OVERFLOW
} GuiColorPickerProperty;

typedef enum { BORDER = 0, BASE, TEXT, OTHER } GuiPropertyElement;

static GuiState guiState = STATE_NORMAL;
static Font guiFont = {0};
static bool guiLocked = false;
static float guiAlpha = 1.0f;
static bool guiTooltip = false;
static const char *guiTooltipPtr = NULL;
static bool guiControlExclusiveMode = false;
static Rectangle guiControlExclusiveRec = {0};
static unsigned int guiStyle[16 * (16 + 8)] = {0};
static bool guiStyleLoaded = false;
static inline void GuiEnable(void);
static inline void GuiDisable(void);
static inline void GuiLock(void);
static inline void GuiUnlock(void);
static inline bool GuiIsLocked(void);
static inline void GuiSetAlpha(float alpha);
static inline void GuiSetState(int state);
static inline int GuiGetState(void);
static inline void GuiSetFont(Font font);
static inline Font GuiGetFont(void);
static inline void GuiSetStyle(int control, int property, int value);
static inline int GuiGetStyle(int control, int property);
static inline void GuiEnableTooltip(void);
static inline void GuiDisableTooltip(void);
static inline void GuiSetTooltip(const char *tooltip);
static inline const char *GuiIconText(int iconId, const char *text);
static inline int GuiGetTextWidth(const char *text);
static inline int GuiGroupBox(Rectangle bounds, const char *text);
static inline int GuiLine(Rectangle bounds, const char *text);
static inline int GuiPanel(Rectangle bounds, const char *text);
static inline int GuiLabel(Rectangle bounds, const char *text);
static inline int GuiButton(Rectangle bounds, const char *text);
static inline int GuiLabelButton(Rectangle bounds, const char *text);
static inline int GuiToggle(Rectangle bounds, const char *text, bool *active);
static inline int GuiCheckBox(Rectangle bounds, const char *text, bool *checked);
static inline int GuiSlider(Rectangle bounds, const char *textLeft,
                            const char *textRight, float *value, float minValue,
                            float maxValue);
static inline int GuiSliderBar(Rectangle bounds, const char *textLeft,
                               const char *textRight, float *value, float minValue,
                               float maxValue);
static inline int GuiProgressBar(Rectangle bounds, const char *textLeft,
                                 const char *textRight, float *value, float minValue,
                                 float maxValue);
static inline int GuiStatusBar(Rectangle bounds, const char *text);
static inline int GuiDummyRec(Rectangle bounds, const char *text);
static inline int GuiGrid(Rectangle bounds, const char *text, float spacing,
                          int subdivs, Vector2 *mouseCell);
static inline void GuiDrawRectangle(Rectangle rec, int borderWidth, Color borderColor,
                                    Color color);
static inline void GuiTooltip(Rectangle controlRec);
static inline Color GuiFade(Color color, float alpha);
static inline int zgui_GetLineWidth(const char *text);
static inline Rectangle zgui_GetTextBounds(int control, Rectangle bounds);
static inline const char **zgui_GetTextLines(const char *text, int *count);
static inline float zgui_GetNextSpaceWidth(const char *text, int *nextSpaceIndex);
static inline void GuiDrawText(const char *text, Rectangle textBounds, int alignment,
                               Color tint);
static inline const char *zgui_GetTextIcon(const char *text, int *iconId);
static inline int GuiColorBarAlpha(Rectangle bounds, const char *text, float *alpha);
static inline int GuiColorBarHue(Rectangle bounds, const char *text, float *hue);
static inline int GuiColorPanel(Rectangle bounds, const char *text, Color *color);
static inline int GuiColorPicker(Rectangle bounds, const char *text, Color *color);
static inline int GuiColorPanelHSV(Rectangle bounds, const char *text,
                                   Vector3 *colorHsv);
static inline int GuiColorPickerHSV(Rectangle bounds, const char *text,
                                    Vector3 *colorHsv);
static inline Vector3 zgui_ConvertHSVtoRGB(Vector3 hsv);
static inline Vector3 zgui_ConvertRGBtoHSV(Vector3 rgb);
static inline void GuiLoadStyleDefault(void);

static inline void GuiEnable(void) {
  if (guiState == STATE_DISABLED) {
    guiState = STATE_NORMAL;
  }
}

static inline void GuiDisable(void) {
  if (guiState == STATE_NORMAL) {
    guiState = STATE_DISABLED;
  }
}

static inline void GuiLock(void) {
  guiLocked = true;
}

static inline void GuiUnlock(void) {
  guiLocked = false;
}

static inline bool GuiIsLocked(void) {
  return guiLocked;
}

static inline void GuiSetAlpha(float alpha) {
  if (alpha < 0.0f) {
    alpha = 0.0f;
  } else if (alpha > 1.0f) {
    alpha = 1.0f;
  }
  guiAlpha = alpha;
}

static inline void GuiSetState(int state) {
  guiState = (GuiState)state;
}

static inline int GuiGetState(void) {
  return guiState;
}

static inline void GuiSetFont(Font font) {
  if (font.texture.id > 0) {
    if (!guiStyleLoaded) {
      GuiLoadStyleDefault();
    }
    guiFont = font;
  }
}

static inline Font GuiGetFont(void) {
  return guiFont;
}

static inline void GuiSetStyle(int control, int property, int value) {
  if (control < 0 || control >= 16 || property < 0 || property >= 24) {
    return;
  }
  if (!guiStyleLoaded) {
    GuiLoadStyleDefault();
  }
  guiStyle[control * (16 + 8) + property] = value;
  if ((control == 0) && (property < 16)) {
    for (int i = 1; i < 16; i++) {
      guiStyle[i * (16 + 8) + property] = value;
    }
  }
}

static inline int GuiGetStyle(int control, int property) {
  if (!guiStyleLoaded) {
    GuiLoadStyleDefault();
  }
  if (control < 0 || control >= 16 || property < 0 || property >= 24) {
    return 0;
  }
  return guiStyle[control * (16 + 8) + property];
}

static inline void GuiEnableTooltip(void) {
  guiTooltip = true;
}

static inline void GuiDisableTooltip(void) {
  guiTooltip = false;
}

static inline void GuiSetTooltip(const char *tooltip) {
  guiTooltipPtr = tooltip;
}

static inline const char *GuiIconText(int iconId, const char *text) {
  static char buffer[1024] = {0};
  static char iconBuffer[16] = {0};
  if (text != NULL) {
    memset(buffer, 0, 1024);
    snprintf(buffer, 1024, "#%03i#", iconId);
    for (int i = 5; i < 1024; i++) {
      buffer[i] = text[i - 5];
      if (text[i - 5] == '\0') {
        break;
      }
    }
    return buffer;
  } else {
    snprintf(iconBuffer, 16, "#%03i#", iconId);
    return iconBuffer;
  }
}

static inline int GuiGetTextWidth(const char *text) {
  if (text == NULL) {
    return 0;
  }
  int maxWidth = 0;
  const char *linePtr = text;
  while ((linePtr[0] != '\0') && ((linePtr - text) < 1024)) {
    int lineWidth = zgui_GetLineWidth(linePtr);
    if (lineWidth > maxWidth) {
      maxWidth = lineWidth;
    }
    while ((linePtr[0] != '\0') && (linePtr[0] != '\n') && ((linePtr - text) < 1024)) {
      linePtr++;
    }
    if (linePtr[0] == '\n') {
      linePtr++;
    }
  }
  return maxWidth;
}

static inline int GuiGroupBox(Rectangle bounds, const char *text) {
  int result = RESULT_NONE;
  GuiState state = guiState;
  GuiDrawRectangle((Rectangle){bounds.x, bounds.y, 1, bounds.height}, 0, BLANK,
                   GetColor(GuiGetStyle(DEFAULT, (state == STATE_DISABLED)
                                                     ? (int)BORDER_COLOR_DISABLED
                                                     : (int)LINE_COLOR)));
  GuiDrawRectangle((Rectangle){bounds.x, bounds.y + bounds.height - 1, bounds.width, 1},
                   0, BLANK,
                   GetColor(GuiGetStyle(DEFAULT, (state == STATE_DISABLED)
                                                     ? (int)BORDER_COLOR_DISABLED
                                                     : (int)LINE_COLOR)));
  GuiDrawRectangle((Rectangle){bounds.x + bounds.width - 1, bounds.y, 1, bounds.height},
                   0, BLANK,
                   GetColor(GuiGetStyle(DEFAULT, (state == STATE_DISABLED)
                                                     ? (int)BORDER_COLOR_DISABLED
                                                     : (int)LINE_COLOR)));
  GuiLine((Rectangle){bounds.x, bounds.y - GuiGetStyle(DEFAULT, TEXT_SIZE) / 2,
                      bounds.width, (float)GuiGetStyle(DEFAULT, TEXT_SIZE)},
          text);
  return result;
}

static inline int GuiLine(Rectangle bounds, const char *text) {
  int result = RESULT_NONE;
  GuiState state = guiState;
  Color color = GetColor(GuiGetStyle(DEFAULT, (state == STATE_DISABLED)
                                                  ? (int)BORDER_COLOR_DISABLED
                                                  : (int)LINE_COLOR));
  if (text == NULL) {
    GuiDrawRectangle(
        (Rectangle){bounds.x, bounds.y + bounds.height / 2, bounds.width, 1}, 0, BLANK,
        color);
  } else {
    Rectangle textBounds = {0};
    textBounds.width = (float)GuiGetTextWidth(text) + 2;
    textBounds.height = bounds.height;
    textBounds.x = bounds.x + 12;
    textBounds.y = bounds.y;
    GuiDrawRectangle((Rectangle){bounds.x, bounds.y + bounds.height / 2, 12 - 4, 1}, 0,
                     BLANK, color);
    GuiDrawText(text, textBounds, TEXT_ALIGN_LEFT, color);
    GuiDrawRectangle((Rectangle){bounds.x + 12 + textBounds.width + 4,
                                 bounds.y + bounds.height / 2,
                                 bounds.width - textBounds.width - 12 - 4, 1},
                     0, BLANK, color);
  }
  return result;
}

static inline int GuiPanel(Rectangle bounds, const char *text) {
  int result = RESULT_NONE;
  GuiState state = guiState;
  Rectangle statusBar = {bounds.x, bounds.y, bounds.width, (float)24};
  if ((text != NULL) && (bounds.height < 24 * 2.0f)) {
    bounds.height = 24 * 2.0f;
  }
  if (text != NULL) {
    bounds.y += (float)24 - 1;
    bounds.height -= (float)24 - 1;
  }
  if (text != NULL) {
    result = GuiStatusBar(statusBar, text);
  }
  GuiDrawRectangle(bounds, 1,
                   GetColor(GuiGetStyle(DEFAULT, (state == STATE_DISABLED)
                                                     ? (int)BORDER_COLOR_DISABLED
                                                     : (int)LINE_COLOR)),
                   GetColor(GuiGetStyle(DEFAULT, (state == STATE_DISABLED)
                                                     ? (int)BASE_COLOR_DISABLED
                                                     : (int)BACKGROUND_COLOR)));
  return result;
}

static inline int GuiLabel(Rectangle bounds, const char *text) {
  int result = RESULT_NONE;
  GuiState state = guiState;
  GuiDrawText(text, zgui_GetTextBounds(LABEL, bounds),
              GuiGetStyle(LABEL, TEXT_ALIGNMENT),
              GetColor(GuiGetStyle(LABEL, TEXT + (state * 3))));
  return result;
}

static inline int GuiButton(Rectangle bounds, const char *text) {
  int result = RESULT_NONE;
  GuiState state = guiState;
  if ((state != STATE_DISABLED) && !guiLocked && !guiControlExclusiveMode) {
    Vector2 mousePoint = GetMousePosition();
    if (CheckCollisionPointRec(mousePoint, bounds)) {
      if ((IsMouseButtonDown(0) ||
           IsGamepadButtonDown(0, GAMEPAD_BUTTON_RIGHT_FACE_DOWN))) {
        state = STATE_PRESSED;
      } else {
        state = STATE_FOCUSED;
      }
      if ((IsMouseButtonReleased(0) ||
           IsGamepadButtonReleased(0, GAMEPAD_BUTTON_RIGHT_FACE_DOWN))) {
        result = RESULT_PRESSED;
      }
    }
  }
  GuiDrawRectangle(bounds, GuiGetStyle(BUTTON, BORDER_WIDTH),
                   GetColor(GuiGetStyle(BUTTON, BORDER + (state * 3))),
                   GetColor(GuiGetStyle(BUTTON, BASE + (state * 3))));
  GuiDrawText(text, zgui_GetTextBounds(BUTTON, bounds),
              GuiGetStyle(BUTTON, TEXT_ALIGNMENT),
              GetColor(GuiGetStyle(BUTTON, TEXT + (state * 3))));
  if (state == STATE_FOCUSED) {
    GuiTooltip(bounds);
  }
  return result;
}

static inline int GuiLabelButton(Rectangle bounds, const char *text) {
  int result = RESULT_NONE;
  GuiState state = guiState;
  float textWidth = (float)GuiGetTextWidth(text);
  if ((bounds.width - 2 * GuiGetStyle(LABEL, BORDER_WIDTH) -
       2 * GuiGetStyle(LABEL, TEXT_PADDING)) < textWidth) {
    bounds.width = textWidth + 2 * GuiGetStyle(LABEL, BORDER_WIDTH) +
                   2 * GuiGetStyle(LABEL, TEXT_PADDING) + 2;
  }
  if ((state != STATE_DISABLED) && !guiLocked && !guiControlExclusiveMode) {
    Vector2 mousePoint = GetMousePosition();
    if (CheckCollisionPointRec(mousePoint, bounds)) {
      if ((IsMouseButtonDown(0) ||
           IsGamepadButtonDown(0, GAMEPAD_BUTTON_RIGHT_FACE_DOWN))) {
        state = STATE_PRESSED;
      } else {
        state = STATE_FOCUSED;
      }
      if ((IsMouseButtonReleased(0) ||
           IsGamepadButtonReleased(0, GAMEPAD_BUTTON_RIGHT_FACE_DOWN))) {
        result = RESULT_PRESSED;
      }
    }
  }
  GuiDrawText(text, zgui_GetTextBounds(LABEL, bounds),
              GuiGetStyle(LABEL, TEXT_ALIGNMENT),
              GetColor(GuiGetStyle(LABEL, TEXT + (state * 3))));
  return result;
}

static inline int GuiToggle(Rectangle bounds, const char *text, bool *active) {
  int result = RESULT_NONE;
  GuiState state = guiState;
  bool temp = false;
  if (active == NULL) {
    active = &temp;
  }
  if ((state != STATE_DISABLED) && !guiLocked && !guiControlExclusiveMode) {
    Vector2 mousePoint = GetMousePosition();
    if (CheckCollisionPointRec(mousePoint, bounds)) {
      if ((IsMouseButtonDown(0) ||
           IsGamepadButtonDown(0, GAMEPAD_BUTTON_RIGHT_FACE_DOWN))) {
        state = STATE_PRESSED;
      } else if ((IsMouseButtonReleased(0) ||
                  IsGamepadButtonReleased(0, GAMEPAD_BUTTON_RIGHT_FACE_DOWN))) {
        state = STATE_NORMAL;
        *active = !(*active);
        result = RESULT_CHANGED;
      } else {
        state = STATE_FOCUSED;
      }
    }
  }
  if (state == STATE_NORMAL) {
    GuiDrawRectangle(bounds, GuiGetStyle(TOGGLE, BORDER_WIDTH),
                     GetColor(GuiGetStyle(TOGGLE, ((*active) ? BORDER_COLOR_PRESSED
                                                             : (BORDER + state * 3)))),
                     GetColor(GuiGetStyle(TOGGLE, ((*active) ? BASE_COLOR_PRESSED
                                                             : (BASE + state * 3)))));
    GuiDrawText(text, zgui_GetTextBounds(TOGGLE, bounds),
                GuiGetStyle(TOGGLE, TEXT_ALIGNMENT),
                GetColor(GuiGetStyle(
                    TOGGLE, ((*active) ? TEXT_COLOR_PRESSED : (TEXT + state * 3)))));
  } else {
    GuiDrawRectangle(bounds, GuiGetStyle(TOGGLE, BORDER_WIDTH),
                     GetColor(GuiGetStyle(TOGGLE, BORDER + state * 3)),
                     GetColor(GuiGetStyle(TOGGLE, BASE + state * 3)));
    GuiDrawText(text, zgui_GetTextBounds(TOGGLE, bounds),
                GuiGetStyle(TOGGLE, TEXT_ALIGNMENT),
                GetColor(GuiGetStyle(TOGGLE, TEXT + state * 3)));
  }
  if (state == STATE_FOCUSED) {
    GuiTooltip(bounds);
  }
  return result;
}

static inline int GuiCheckBox(Rectangle bounds, const char *text, bool *checked) {
  int result = RESULT_NONE;
  GuiState state = guiState;
  bool temp = false;
  if (checked == NULL) {
    checked = &temp;
  }
  Rectangle textBounds = {0};
  if (text != NULL) {
    textBounds.width = (float)GuiGetTextWidth(text) + 2;
    textBounds.height = (float)GuiGetStyle(DEFAULT, TEXT_SIZE);
    textBounds.x = bounds.x + bounds.width + GuiGetStyle(CHECKBOX, TEXT_PADDING);
    textBounds.y = bounds.y + bounds.height / 2 - GuiGetStyle(DEFAULT, TEXT_SIZE) / 2;
    if (GuiGetStyle(CHECKBOX, TEXT_ALIGNMENT) == TEXT_ALIGN_LEFT) {
      textBounds.x = bounds.x - textBounds.width - GuiGetStyle(CHECKBOX, TEXT_PADDING);
    }
  }
  if ((state != STATE_DISABLED) && !guiLocked && !guiControlExclusiveMode) {
    Vector2 mousePoint = GetMousePosition();
    Rectangle totalBounds = {
        (GuiGetStyle(CHECKBOX, TEXT_ALIGNMENT) == TEXT_ALIGN_LEFT) ? textBounds.x
                                                                   : bounds.x,
        bounds.y,
        bounds.width + textBounds.width + GuiGetStyle(CHECKBOX, TEXT_PADDING),
        bounds.height,
    };
    if (CheckCollisionPointRec(mousePoint, totalBounds)) {
      if ((IsMouseButtonDown(0) ||
           IsGamepadButtonDown(0, GAMEPAD_BUTTON_RIGHT_FACE_DOWN))) {
        state = STATE_PRESSED;
      } else {
        state = STATE_FOCUSED;
      }
      if ((IsMouseButtonReleased(0) ||
           IsGamepadButtonReleased(0, GAMEPAD_BUTTON_RIGHT_FACE_DOWN))) {
        *checked = !(*checked);
        result = RESULT_CHANGED;
      }
    }
  }
  GuiDrawRectangle(bounds, GuiGetStyle(CHECKBOX, BORDER_WIDTH),
                   GetColor(GuiGetStyle(CHECKBOX, BORDER + (state * 3))), BLANK);
  if (*checked) {
    Rectangle check = {bounds.x + GuiGetStyle(CHECKBOX, BORDER_WIDTH) +
                           GuiGetStyle(CHECKBOX, CHECK_PADDING),
                       bounds.y + GuiGetStyle(CHECKBOX, BORDER_WIDTH) +
                           GuiGetStyle(CHECKBOX, CHECK_PADDING),
                       bounds.width - 2 * (GuiGetStyle(CHECKBOX, BORDER_WIDTH) +
                                           GuiGetStyle(CHECKBOX, CHECK_PADDING)),
                       bounds.height - 2 * (GuiGetStyle(CHECKBOX, BORDER_WIDTH) +
                                            GuiGetStyle(CHECKBOX, CHECK_PADDING))};
    GuiDrawRectangle(check, 0, BLANK,
                     GetColor(GuiGetStyle(CHECKBOX, TEXT + state * 3)));
  }
  GuiDrawText(text, textBounds,
              (GuiGetStyle(CHECKBOX, TEXT_ALIGNMENT) == TEXT_ALIGN_RIGHT)
                  ? TEXT_ALIGN_LEFT
                  : TEXT_ALIGN_RIGHT,
              GetColor(GuiGetStyle(LABEL, TEXT + (state * 3))));
  return result;
}

static inline int GuiSlider(Rectangle bounds, const char *textLeft,
                            const char *textRight, float *value, float minValue,
                            float maxValue) {
  int result = RESULT_NONE;
  GuiState state = guiState;
  float temp = (maxValue - minValue) / 2.0f;
  if (value == NULL) {
    value = &temp;
  }
  float prevValue = *value;
  int sliderWidth = GuiGetStyle(SLIDER, SLIDER_WIDTH);
  Rectangle slider = {bounds.x,
                      bounds.y + GuiGetStyle(SLIDER, BORDER_WIDTH) +
                          GuiGetStyle(SLIDER, SLIDER_PADDING),
                      0,
                      bounds.height - 2 * GuiGetStyle(SLIDER, BORDER_WIDTH) -
                          2 * GuiGetStyle(SLIDER, SLIDER_PADDING)};
  if ((state != STATE_DISABLED) && !guiLocked) {
    Vector2 mousePoint = GetMousePosition();
    if (guiControlExclusiveMode) {
      if ((IsMouseButtonDown(0) ||
           IsGamepadButtonDown(0, GAMEPAD_BUTTON_RIGHT_FACE_DOWN))) {
        if (((int)bounds.x == (int)guiControlExclusiveRec.x &&
             (int)bounds.y == (int)guiControlExclusiveRec.y &&
             (int)bounds.width == (int)guiControlExclusiveRec.width &&
             (int)bounds.height == (int)guiControlExclusiveRec.height)) {
          state = STATE_PRESSED;
          *value =
              (maxValue - minValue) * ((mousePoint.x - bounds.x - sliderWidth / 2) /
                                       (bounds.width - sliderWidth)) +
              minValue;
        }
      } else {
        guiControlExclusiveMode = false;
        guiControlExclusiveRec = (Rectangle){0, 0, 0, 0};
      }
    } else if (CheckCollisionPointRec(mousePoint, bounds)) {
      if ((IsMouseButtonDown(0) ||
           IsGamepadButtonDown(0, GAMEPAD_BUTTON_RIGHT_FACE_DOWN))) {
        state = STATE_PRESSED;
        guiControlExclusiveMode = true;
        guiControlExclusiveRec = bounds;
        if (!CheckCollisionPointRec(mousePoint, slider)) {
          *value =
              (maxValue - minValue) * ((mousePoint.x - bounds.x - sliderWidth / 2) /
                                       (bounds.width - sliderWidth)) +
              minValue;
        }
      } else {
        state = STATE_FOCUSED;
      }
    }
    if (*value > maxValue) {
      *value = maxValue;
    } else if (*value < minValue) {
      *value = minValue;
    }
  }
  float sliderValue =
      (((*value - minValue) / (maxValue - minValue)) *
       (bounds.width - sliderWidth - 2 * GuiGetStyle(SLIDER, BORDER_WIDTH)));
  if (sliderWidth > 0) {
    slider.x += sliderValue;
    slider.width = (float)sliderWidth;
    if (slider.x <= (bounds.x + GuiGetStyle(SLIDER, BORDER_WIDTH))) {
      slider.x = bounds.x + GuiGetStyle(SLIDER, BORDER_WIDTH);
    } else if ((slider.x + slider.width) >= (bounds.x + bounds.width)) {
      slider.x =
          bounds.x + bounds.width - slider.width - GuiGetStyle(SLIDER, BORDER_WIDTH);
    }
  } else if (sliderWidth == 0) {
    slider.x += GuiGetStyle(SLIDER, BORDER_WIDTH);
    slider.width = sliderValue;
    if (slider.width > bounds.width) {
      slider.width = bounds.width - 2 * GuiGetStyle(SLIDER, BORDER_WIDTH);
    }
  }
  if (prevValue != *value) {
    result = RESULT_CHANGED;
  }
  GuiDrawRectangle(
      bounds, GuiGetStyle(SLIDER, BORDER_WIDTH),
      GetColor(GuiGetStyle(SLIDER, BORDER + (state * 3))),
      GetColor(GuiGetStyle(SLIDER, (state != STATE_DISABLED) ? BASE_COLOR_NORMAL
                                                             : BASE_COLOR_DISABLED)));
  if (state == STATE_NORMAL) {
    GuiDrawRectangle(slider, 0, BLANK,
                     GetColor(GuiGetStyle(SLIDER, BASE_COLOR_PRESSED)));
  } else if (state == STATE_FOCUSED) {
    GuiDrawRectangle(slider, 0, BLANK,
                     GetColor(GuiGetStyle(SLIDER, TEXT_COLOR_FOCUSED)));
  } else if (state == STATE_PRESSED) {
    GuiDrawRectangle(slider, 0, BLANK,
                     GetColor(GuiGetStyle(SLIDER, TEXT_COLOR_PRESSED)));
  } else if (state == STATE_DISABLED) {
    GuiDrawRectangle(slider, 0, BLANK,
                     GetColor(GuiGetStyle(SLIDER, TEXT_COLOR_DISABLED)));
  }
  if (textLeft != NULL) {
    Rectangle textBounds = {0};
    textBounds.width = (float)GuiGetTextWidth(textLeft);
    textBounds.height = (float)GuiGetStyle(DEFAULT, TEXT_SIZE);
    textBounds.x = bounds.x - textBounds.width - GuiGetStyle(SLIDER, TEXT_PADDING);
    textBounds.y = bounds.y + bounds.height / 2 - GuiGetStyle(DEFAULT, TEXT_SIZE) / 2;
    GuiDrawText(textLeft, textBounds, TEXT_ALIGN_RIGHT,
                GetColor(GuiGetStyle(LABEL, TEXT + (state * 3))));
  }
  if (textRight != NULL) {
    Rectangle textBounds = {0};
    textBounds.width = (float)GuiGetTextWidth(textRight);
    textBounds.height = (float)GuiGetStyle(DEFAULT, TEXT_SIZE);
    textBounds.x = bounds.x + bounds.width + GuiGetStyle(SLIDER, TEXT_PADDING);
    textBounds.y = bounds.y + bounds.height / 2 - GuiGetStyle(DEFAULT, TEXT_SIZE) / 2;
    GuiDrawText(textRight, textBounds, TEXT_ALIGN_LEFT,
                GetColor(GuiGetStyle(LABEL, TEXT + (state * 3))));
  }
  return result;
}

static inline int GuiSliderBar(Rectangle bounds, const char *textLeft,
                               const char *textRight, float *value, float minValue,
                               float maxValue) {
  int result = RESULT_NONE;
  int preSliderWidth = GuiGetStyle(SLIDER, SLIDER_WIDTH);
  GuiSetStyle(SLIDER, SLIDER_WIDTH, 0);
  result = GuiSlider(bounds, textLeft, textRight, value, minValue, maxValue);
  GuiSetStyle(SLIDER, SLIDER_WIDTH, preSliderWidth);
  return result;
}

static inline int GuiProgressBar(Rectangle bounds, const char *textLeft,
                                 const char *textRight, float *value, float minValue,
                                 float maxValue) {
  int result = RESULT_NONE;
  GuiState state = guiState;
  float temp = (maxValue - minValue) / 2.0f;
  if (value == NULL) {
    value = &temp;
  }
  float prevValue = *value;
  Rectangle progress = {bounds.x + GuiGetStyle(PROGRESSBAR, BORDER_WIDTH),
                        bounds.y + GuiGetStyle(PROGRESSBAR, BORDER_WIDTH) +
                            GuiGetStyle(PROGRESSBAR, PROGRESS_PADDING),
                        0,
                        bounds.height - GuiGetStyle(PROGRESSBAR, BORDER_WIDTH) -
                            2 * GuiGetStyle(PROGRESSBAR, PROGRESS_PADDING) - 1};
  if (*value > maxValue) {
    *value = maxValue;
  }
  if ((state != STATE_DISABLED)) {
    progress.width = ((float)*value / (maxValue - minValue)) *
                     (bounds.width - 2 * GuiGetStyle(PROGRESSBAR, BORDER_WIDTH));
  }
  if (prevValue != *value) {
    result = RESULT_CHANGED;
  }
  if (state == STATE_DISABLED) {
    GuiDrawRectangle(bounds, GuiGetStyle(PROGRESSBAR, BORDER_WIDTH),
                     GetColor(GuiGetStyle(PROGRESSBAR, BORDER + (state * 3))), BLANK);
  } else {
    if (*value > minValue) {
      GuiDrawRectangle((Rectangle){bounds.x, bounds.y,
                                   (int)progress.width +
                                       (float)GuiGetStyle(PROGRESSBAR, BORDER_WIDTH),
                                   (float)GuiGetStyle(PROGRESSBAR, BORDER_WIDTH)},
                       0, BLANK,
                       GetColor(GuiGetStyle(PROGRESSBAR, BORDER_COLOR_FOCUSED)));
      GuiDrawRectangle(
          (Rectangle){bounds.x, bounds.y + 1,
                      (float)GuiGetStyle(PROGRESSBAR, BORDER_WIDTH), bounds.height - 2},
          0, BLANK, GetColor(GuiGetStyle(PROGRESSBAR, BORDER_COLOR_FOCUSED)));
      GuiDrawRectangle((Rectangle){bounds.x, bounds.y + bounds.height - 1,
                                   (int)progress.width +
                                       (float)GuiGetStyle(PROGRESSBAR, BORDER_WIDTH),
                                   (float)GuiGetStyle(PROGRESSBAR, BORDER_WIDTH)},
                       0, BLANK,
                       GetColor(GuiGetStyle(PROGRESSBAR, BORDER_COLOR_FOCUSED)));
    } else {
      GuiDrawRectangle(
          (Rectangle){bounds.x, bounds.y, (float)GuiGetStyle(PROGRESSBAR, BORDER_WIDTH),
                      bounds.height + GuiGetStyle(PROGRESSBAR, BORDER_WIDTH) - 1},
          0, BLANK, GetColor(GuiGetStyle(PROGRESSBAR, BORDER_COLOR_NORMAL)));
    }
    if (*value >= maxValue) {
      GuiDrawRectangle(
          (Rectangle){bounds.x + progress.width +
                          (float)GuiGetStyle(PROGRESSBAR, BORDER_WIDTH),
                      bounds.y, (float)GuiGetStyle(PROGRESSBAR, BORDER_WIDTH),
                      bounds.height + GuiGetStyle(PROGRESSBAR, BORDER_WIDTH) - 1},
          0, BLANK, GetColor(GuiGetStyle(PROGRESSBAR, BORDER_COLOR_FOCUSED)));
    } else {
      GuiDrawRectangle(
          (Rectangle){bounds.x + (int)progress.width +
                          (float)GuiGetStyle(PROGRESSBAR, BORDER_WIDTH),
                      bounds.y,
                      bounds.width - (float)GuiGetStyle(PROGRESSBAR, BORDER_WIDTH) -
                          (int)progress.width - 1,
                      (float)GuiGetStyle(PROGRESSBAR, BORDER_WIDTH)},
          0, BLANK, GetColor(GuiGetStyle(PROGRESSBAR, BORDER_COLOR_NORMAL)));
      GuiDrawRectangle(
          (Rectangle){bounds.x + (int)progress.width +
                          (float)GuiGetStyle(PROGRESSBAR, BORDER_WIDTH),
                      bounds.y + bounds.height - 1,
                      bounds.width - (float)GuiGetStyle(PROGRESSBAR, BORDER_WIDTH) -
                          (int)progress.width - 1,
                      (float)GuiGetStyle(PROGRESSBAR, BORDER_WIDTH)},
          0, BLANK, GetColor(GuiGetStyle(PROGRESSBAR, BORDER_COLOR_NORMAL)));
      GuiDrawRectangle(
          (Rectangle){bounds.x + bounds.width -
                          (float)GuiGetStyle(PROGRESSBAR, BORDER_WIDTH),
                      bounds.y, (float)GuiGetStyle(PROGRESSBAR, BORDER_WIDTH),
                      bounds.height + GuiGetStyle(PROGRESSBAR, BORDER_WIDTH) - 1},
          0, BLANK, GetColor(GuiGetStyle(PROGRESSBAR, BORDER_COLOR_NORMAL)));
    }
    if (GuiGetStyle(PROGRESSBAR, PROGRESS_SIDE) == 0) {
      GuiDrawRectangle(progress, 0, BLANK,
                       GetColor(GuiGetStyle(PROGRESSBAR, BASE_COLOR_PRESSED)));
    } else {
      progress.x = bounds.x + bounds.width - progress.width -
                   GuiGetStyle(PROGRESSBAR, BORDER_WIDTH);
      GuiDrawRectangle(progress, 0, BLANK,
                       GetColor(GuiGetStyle(PROGRESSBAR, BASE_COLOR_PRESSED)));
    }
  }
  if (textLeft != NULL) {
    Rectangle textBounds = {0};
    textBounds.width = (float)GuiGetTextWidth(textLeft);
    textBounds.height = (float)GuiGetStyle(DEFAULT, TEXT_SIZE);
    textBounds.x = bounds.x - textBounds.width - GuiGetStyle(PROGRESSBAR, TEXT_PADDING);
    textBounds.y = bounds.y + bounds.height / 2 - GuiGetStyle(DEFAULT, TEXT_SIZE) / 2;
    GuiDrawText(textLeft, textBounds, TEXT_ALIGN_RIGHT,
                GetColor(GuiGetStyle(LABEL, TEXT + (state * 3))));
  }
  if (textRight != NULL) {
    Rectangle textBounds = {0};
    textBounds.width = (float)GuiGetTextWidth(textRight);
    textBounds.height = (float)GuiGetStyle(DEFAULT, TEXT_SIZE);
    textBounds.x = bounds.x + bounds.width + GuiGetStyle(PROGRESSBAR, TEXT_PADDING);
    textBounds.y = bounds.y + bounds.height / 2 - GuiGetStyle(DEFAULT, TEXT_SIZE) / 2;
    GuiDrawText(textRight, textBounds, TEXT_ALIGN_LEFT,
                GetColor(GuiGetStyle(LABEL, TEXT + (state * 3))));
  }
  return result;
}

static inline int GuiStatusBar(Rectangle bounds, const char *text) {
  int result = RESULT_NONE;
  GuiState state = guiState;
  if ((state != STATE_DISABLED) && !guiLocked && !guiControlExclusiveMode) {
    Vector2 mousePoint = GetMousePosition();
    if (CheckCollisionPointRec(mousePoint, bounds)) {
      if ((IsMouseButtonReleased(0) ||
           IsGamepadButtonReleased(0, GAMEPAD_BUTTON_RIGHT_FACE_DOWN))) {
        result = RESULT_PRESSED;
      }
    }
  }
  GuiDrawRectangle(bounds, GuiGetStyle(STATUSBAR, BORDER_WIDTH),
                   GetColor(GuiGetStyle(STATUSBAR, BORDER + (state * 3))),
                   GetColor(GuiGetStyle(STATUSBAR, BASE + (state * 3))));
  GuiDrawText(text, zgui_GetTextBounds(STATUSBAR, bounds),
              GuiGetStyle(STATUSBAR, TEXT_ALIGNMENT),
              GetColor(GuiGetStyle(STATUSBAR, TEXT + (state * 3))));
  return result;
}

static inline int GuiDummyRec(Rectangle bounds, const char *text) {
  int result = RESULT_NONE;
  GuiState state = guiState;
  if ((state != STATE_DISABLED) && !guiLocked && !guiControlExclusiveMode) {
    Vector2 mousePoint = GetMousePosition();
    if (CheckCollisionPointRec(mousePoint, bounds)) {
      if ((IsMouseButtonDown(0) ||
           IsGamepadButtonDown(0, GAMEPAD_BUTTON_RIGHT_FACE_DOWN))) {
        state = STATE_PRESSED;
      } else {
        state = STATE_FOCUSED;
      }
      if ((IsMouseButtonReleased(0) ||
           IsGamepadButtonReleased(0, GAMEPAD_BUTTON_RIGHT_FACE_DOWN))) {
        result = RESULT_PRESSED;
      }
    }
  }
  GuiDrawRectangle(
      bounds, 0, BLANK,
      GetColor(GuiGetStyle(DEFAULT, (state != STATE_DISABLED) ? BASE_COLOR_NORMAL
                                                              : BASE_COLOR_DISABLED)));
  GuiDrawText(
      text, zgui_GetTextBounds(DEFAULT, bounds), TEXT_ALIGN_CENTER,
      GetColor(GuiGetStyle(BUTTON, (state != STATE_DISABLED) ? TEXT_COLOR_NORMAL
                                                             : TEXT_COLOR_DISABLED)));
  return result;
}

static inline int GuiGrid(Rectangle bounds, const char *text, float spacing,
                          int subdivs, Vector2 *mouseCell) {
  int result = RESULT_NONE;
  GuiState state = guiState;
  Vector2 mousePoint = GetMousePosition();
  Vector2 currentMouseCell = {-1, -1};
  float spaceWidth = spacing / (float)subdivs;
  int linesV = (int)(bounds.width / spaceWidth) + 1;
  int linesH = (int)(bounds.height / spaceWidth) + 1;
  int color = GuiGetStyle(DEFAULT, LINE_COLOR);
  if ((state != STATE_DISABLED) && !guiLocked && !guiControlExclusiveMode) {
    if (CheckCollisionPointRec(mousePoint, bounds)) {
      currentMouseCell.x = floor((mousePoint.x - bounds.x) / spacing);
      currentMouseCell.y = floor((mousePoint.y - bounds.y) / spacing);
      result = RESULT_PRESSED;
    }
  }
  if (state == STATE_DISABLED) {
    color = GuiGetStyle(DEFAULT, BORDER_COLOR_DISABLED);
  }
  if (subdivs > 0) {
    for (int i = 0; i < linesV; i++) {
      Rectangle lineV = {bounds.x + spacing * i / subdivs, bounds.y, 1,
                         bounds.height + 1};
      GuiDrawRectangle(lineV, 0, BLANK,
                       ((i % subdivs) == 0) ? GuiFade(GetColor(color), 0.15f * 4)
                                            : GuiFade(GetColor(color), 0.15f));
    }
    for (int i = 0; i < linesH; i++) {
      Rectangle lineH = {bounds.x, bounds.y + spacing * i / subdivs, bounds.width + 1,
                         1};
      GuiDrawRectangle(lineH, 0, BLANK,
                       ((i % subdivs) == 0) ? GuiFade(GetColor(color), 0.15f * 4)
                                            : GuiFade(GetColor(color), 0.15f));
    }
  }
  if (mouseCell != NULL) {
    *mouseCell = currentMouseCell;
  }
  return result;
}

static inline void GuiDrawRectangle(Rectangle rec, int borderWidth, Color borderColor,
                                    Color color) {
  if (color.a > 0) {
    DrawRectangle((int)rec.x, (int)rec.y, (int)rec.width, (int)rec.height,
                  GuiFade(color, guiAlpha));
  }
  if (borderWidth > 0) {
    DrawRectangle((int)rec.x, (int)rec.y, (int)rec.width, borderWidth,
                  GuiFade(borderColor, guiAlpha));
    DrawRectangle((int)rec.x, (int)rec.y + borderWidth, borderWidth,
                  (int)rec.height - 2 * borderWidth, GuiFade(borderColor, guiAlpha));
    DrawRectangle((int)rec.x + (int)rec.width - borderWidth, (int)rec.y + borderWidth,
                  borderWidth, (int)rec.height - 2 * borderWidth,
                  GuiFade(borderColor, guiAlpha));
    DrawRectangle((int)rec.x, (int)rec.y + (int)rec.height - borderWidth,
                  (int)rec.width, borderWidth, GuiFade(borderColor, guiAlpha));
  }
}

static inline void GuiTooltip(Rectangle controlRec) {
  if (!guiLocked && guiTooltip && (guiTooltipPtr != NULL) && !guiControlExclusiveMode) {
    Vector2 textSize =
        MeasureTextEx(guiFont, guiTooltipPtr, (float)GuiGetStyle(DEFAULT, TEXT_SIZE),
                      (float)GuiGetStyle(DEFAULT, TEXT_SPACING));
    if ((controlRec.x + textSize.x + 16) > GetScreenWidth()) {
      controlRec.x -= (textSize.x + 16 - controlRec.width);
    }
    int lineCount = 0;
    zgui_GetTextLines(guiTooltipPtr, &lineCount);
    if ((controlRec.y + controlRec.height + textSize.y + 4 + 8 * lineCount) >
        GetScreenHeight()) {
      controlRec.y -= (controlRec.height + textSize.y + 4 + 8 * lineCount);
    }
    GuiPanel((Rectangle){controlRec.x, controlRec.y + controlRec.height + 4,
                         textSize.x + 16, textSize.y + 8.0f * lineCount},
             NULL);
    int textPadding = GuiGetStyle(LABEL, TEXT_PADDING);
    int textAlignment = GuiGetStyle(LABEL, TEXT_ALIGNMENT);
    GuiSetStyle(LABEL, TEXT_PADDING, 0);
    GuiSetStyle(LABEL, TEXT_ALIGNMENT, TEXT_ALIGN_CENTER);
    GuiLabel((Rectangle){controlRec.x, controlRec.y + controlRec.height + 4,
                         textSize.x + 16, textSize.y + 8.0f * lineCount},
             guiTooltipPtr);
    GuiSetStyle(LABEL, TEXT_ALIGNMENT, textAlignment);
    GuiSetStyle(LABEL, TEXT_PADDING, textPadding);
  }
}

static inline Color GuiFade(Color color, float alpha) {
  if (alpha < 0.0f) {
    alpha = 0.0f;
  } else if (alpha > 1.0f) {
    alpha = 1.0f;
  }
  Color result = {color.r, color.g, color.b, (unsigned char)(color.a * alpha)};
  return result;
}

static inline int zgui_GetLineWidth(const char *text) {
  Vector2 textSize = {0};
  int textIconOffset = 0;
  if ((text != NULL) && (text[0] != '\0')) {
    if (text[0] == '#') {
      int pos = 1;
      while ((pos < 4) && (text[pos] >= '0') && (text[pos] <= '9')) {
        pos++;
      }
      if (text[pos] == '#') {
        textIconOffset = pos + 1;
      }
    }
    text += textIconOffset;
    float fontSize = (float)GuiGetStyle(DEFAULT, TEXT_SIZE);
    if ((guiFont.texture.id > 0) && (text != NULL)) {
      int size = 0;
      for (int i = 0; i < 1024; i++) {
        if ((text[i] != '\0') && (text[i] != '\n')) {
          size++;
        } else {
          break;
        }
      }
      float scaleFactor = fontSize / (float)guiFont.baseSize;
      textSize.y = (float)guiFont.baseSize * scaleFactor;
      float glyphWidth = 0.0f;
      for (int i = 0, codepointSize = 0; i < size; i += codepointSize) {
        int codepoint = GetCodepointNext(&text[i], &codepointSize);
        int codepointIndex = GetGlyphIndex(guiFont, codepoint);
        if (guiFont.glyphs[codepointIndex].advanceX == 0) {
          glyphWidth = ((float)guiFont.recs[codepointIndex].width * scaleFactor);
        } else {
          glyphWidth = ((float)guiFont.glyphs[codepointIndex].advanceX * scaleFactor);
        }
        textSize.x += (glyphWidth + (float)GuiGetStyle(DEFAULT, TEXT_SPACING));
      }
    }
    if (textIconOffset > 0) {
      textSize.x += (16 + 4);
    }
  }
  return (int)textSize.x;
}

static inline Rectangle zgui_GetTextBounds(int control, Rectangle bounds) {
  Rectangle textBounds = bounds;
  textBounds.x = bounds.x + GuiGetStyle(control, BORDER_WIDTH);
  textBounds.y = bounds.y + GuiGetStyle(control, BORDER_WIDTH) +
                 GuiGetStyle(control, TEXT_PADDING);
  textBounds.width = bounds.width - 2 * GuiGetStyle(control, BORDER_WIDTH) -
                     2 * GuiGetStyle(control, TEXT_PADDING);
  textBounds.height = bounds.height - 2 * GuiGetStyle(control, BORDER_WIDTH) -
                      2 * GuiGetStyle(control, TEXT_PADDING);
  switch (control) {
  case COMBOBOX:
  case DROPDOWNBOX:
  case LISTVIEW:
  case SLIDER:
  case CHECKBOX:
  case VALUEBOX:
  case TABBAR:
  default: {
    if (GuiGetStyle(control, TEXT_ALIGNMENT) == TEXT_ALIGN_RIGHT) {
      textBounds.x -= GuiGetStyle(control, TEXT_PADDING);
    } else {
      textBounds.x += GuiGetStyle(control, TEXT_PADDING);
    }
  } break;
  }
  return textBounds;
}

static inline const char **zgui_GetTextLines(const char *text, int *count) {
  static const char *lines[128] = {0};
  for (int i = 0; i < 128; i++) {
    lines[i] = NULL;
  }
  int textLength = (int)strlen(text);
  lines[0] = text;
  *count = 1;
  for (int i = 0; (i < textLength) && (*count < 128); i++) {
    if ((text[i] == '\n') && ((i + 1) < textLength)) {
      lines[*count] = &text[i + 1];
      *count += 1;
    }
  }
  return lines;
}

static inline float zgui_GetNextSpaceWidth(const char *text, int *nextSpaceIndex) {
  float width = 0;
  int codepointByteCount = 0;
  int codepoint = 0;
  int index = 0;
  float glyphWidth = 0;
  float scaleFactor = (float)GuiGetStyle(DEFAULT, TEXT_SIZE) / guiFont.baseSize;
  for (int i = 0; text[i] != '\0'; i++) {
    if (text[i] != ' ') {
      codepoint = GetCodepoint(&text[i], &codepointByteCount);
      index = GetGlyphIndex(guiFont, codepoint);
      glyphWidth = (guiFont.glyphs[index].advanceX == 0)
                       ? guiFont.recs[index].width * scaleFactor
                       : guiFont.glyphs[index].advanceX * scaleFactor;
      width += (glyphWidth + (float)GuiGetStyle(DEFAULT, TEXT_SPACING));
    } else {
      *nextSpaceIndex = i;
      break;
    }
  }
  return width;
}

static inline void GuiDrawText(const char *text, Rectangle textBounds, int alignment,
                               Color tint) {
  if (!IsFontValid(guiFont)) {
    return;
  }
  if ((text == NULL) || (text[0] == '\0')) {
    return;
  }
  int lineCount = 0;
  const char **lines = zgui_GetTextLines(text, &lineCount);
  int alignmentVertical = GuiGetStyle(DEFAULT, TEXT_ALIGNMENT_VERTICAL);
  int wrapMode = GuiGetStyle(DEFAULT, TEXT_WRAP_MODE);
  float totalHeight =
      (float)(lineCount * GuiGetStyle(DEFAULT, TEXT_SIZE) +
              (lineCount - 1) * GuiGetStyle(DEFAULT, TEXT_LINE_SPACING));
  float posOffsetY = 0.0f;
  for (int i = 0; i < lineCount; i++) {
    int iconId = 0;
    lines[i] = zgui_GetTextIcon(lines[i], &iconId);
    Vector2 textBoundsPosition = {textBounds.x, textBounds.y};
    float textBoundsWidthOffset = 0.0f;
    int textSizeX = zgui_GetLineWidth(lines[i]);
    if (iconId >= 0) {
      textSizeX += 16 * guiIconScale;
      if ((lines[i] != NULL) && (lines[i][0] != '\0')) {
        textSizeX += 4;
      }
    }
    switch (alignment) {
    case TEXT_ALIGN_LEFT:
      textBoundsPosition.x = textBounds.x;
      break;
    case TEXT_ALIGN_CENTER:
      textBoundsPosition.x = textBounds.x + textBounds.width / 2 - textSizeX / 2;
      break;
    case TEXT_ALIGN_RIGHT:
      textBoundsPosition.x = textBounds.x + textBounds.width - textSizeX;
      break;
    default:
      break;
    }
    if (textSizeX > textBounds.width && (lines[i] != NULL) && (lines[i][0] != '\0')) {
      textBoundsPosition.x = textBounds.x;
    }
    switch (alignmentVertical) {
    case TEXT_ALIGN_TOP:
      textBoundsPosition.y = textBounds.y + posOffsetY;
      break;
    case TEXT_ALIGN_MIDDLE:
      textBoundsPosition.y = textBounds.y + posOffsetY + textBounds.height / 2 -
                             totalHeight / 2 + ((int)textBounds.height % 2);
      break;
    case TEXT_ALIGN_BOTTOM:
      textBoundsPosition.y = textBounds.y + posOffsetY + textBounds.height -
                             totalHeight + ((int)textBounds.height % 2);
      break;
    default:
      break;
    }
    textBoundsPosition.x = (float)((int)textBoundsPosition.x);
    textBoundsPosition.y = (float)((int)textBoundsPosition.y);
    if (iconId >= 0) {
      GuiDrawIcon(iconId, (int)textBoundsPosition.x,
                  (int)(textBounds.y + textBounds.height / 2 - 16 * guiIconScale / 2 +
                        ((int)textBounds.height % 2)),
                  guiIconScale, tint);
      textBoundsPosition.x += (float)(16 * guiIconScale + 4);
      textBoundsWidthOffset = (float)(16 * guiIconScale + 4);
    }
    int lineSize = 0;
    for (int c = 0;
         (lines[i][c] != '\0') && (lines[i][c] != '\n') && (lines[i][c] != '\r');
         c++, lineSize++) {
    }
    float scaleFactor = (float)GuiGetStyle(DEFAULT, TEXT_SIZE) / guiFont.baseSize;
    int lastSpaceIndex = 0;
    bool tempWrapCharMode = false;
    int textOffsetY = 0;
    float textOffsetX = 0.0f;
    float glyphWidth = 0;
    int ellipsisWidth = GuiGetTextWidth("...");
    bool textOverflow = false;
    for (int c = 0, codepointSize = 0; c < lineSize; c += codepointSize) {
      int codepoint = GetCodepointNext(&lines[i][c], &codepointSize);
      int index = GetGlyphIndex(guiFont, codepoint);
      if (codepoint == 0x3f) {
        codepointSize = 1;
      }
      if (guiFont.glyphs[index].advanceX == 0) {
        glyphWidth = ((float)guiFont.recs[index].width * scaleFactor);
      } else {
        glyphWidth = (float)guiFont.glyphs[index].advanceX * scaleFactor;
      }
      if (wrapMode == TEXT_WRAP_CHAR) {
        if ((textOffsetX + glyphWidth) > textBounds.width - textBoundsWidthOffset) {
          textOffsetX = 0.0f;
          textOffsetY += (GuiGetStyle(DEFAULT, TEXT_SIZE) +
                          GuiGetStyle(DEFAULT, TEXT_LINE_SPACING));
          if (tempWrapCharMode) {
            wrapMode = TEXT_WRAP_WORD;
            tempWrapCharMode = false;
          }
        }
      } else if (wrapMode == TEXT_WRAP_WORD) {
        if (codepoint == 32) {
          lastSpaceIndex = c;
        }
        int nextSpaceIndex = 0;
        float nextSpaceWidth = zgui_GetNextSpaceWidth(lines[i] + c, &nextSpaceIndex);
        int nextSpaceIndex2 = 0;
        float nextWordSize =
            zgui_GetNextSpaceWidth(lines[i] + lastSpaceIndex + 1, &nextSpaceIndex2);
        if (nextWordSize > textBounds.width - textBoundsWidthOffset) {
          tempWrapCharMode = true;
          wrapMode = TEXT_WRAP_CHAR;
        } else if ((textOffsetX + nextSpaceWidth) >
                   textBounds.width - textBoundsWidthOffset) {
          textOffsetX = 0.0f;
          textOffsetY += (GuiGetStyle(DEFAULT, TEXT_SIZE) +
                          GuiGetStyle(DEFAULT, TEXT_LINE_SPACING));
        }
      }
      if (codepoint == '\n') {
        break;
      } else {
        if ((codepoint != ' ') && (codepoint != '\t')) {
          if (wrapMode == TEXT_WRAP_NONE) {
            if (textSizeX > textBounds.width) {
              if (textOffsetX <= (textBounds.width - glyphWidth -
                                  textBoundsWidthOffset - ellipsisWidth)) {
                DrawTextCodepoint(guiFont, codepoint,
                                  (Vector2){textBoundsPosition.x + textOffsetX,
                                            textBoundsPosition.y + textOffsetY},
                                  (float)GuiGetStyle(DEFAULT, TEXT_SIZE),
                                  GuiFade(tint, guiAlpha));
              } else if (!textOverflow) {
                textOverflow = true;
                for (int j = 0; j < ellipsisWidth; j += ellipsisWidth / 3) {
                  DrawTextCodepoint(guiFont, '.',
                                    (Vector2){textBoundsPosition.x + textOffsetX + j,
                                              textBoundsPosition.y + textOffsetY},
                                    (float)GuiGetStyle(DEFAULT, TEXT_SIZE),
                                    GuiFade(tint, guiAlpha));
                }
              }
            } else {
              DrawTextCodepoint(guiFont, codepoint,
                                (Vector2){textBoundsPosition.x + textOffsetX,
                                          textBoundsPosition.y + textOffsetY},
                                (float)GuiGetStyle(DEFAULT, TEXT_SIZE),
                                GuiFade(tint, guiAlpha));
            }
          } else if ((wrapMode == TEXT_WRAP_CHAR) || (wrapMode == TEXT_WRAP_WORD)) {
            if ((textBoundsPosition.y + textOffsetY) <=
                (textBounds.y + textBounds.height - GuiGetStyle(DEFAULT, TEXT_SIZE))) {
              DrawTextCodepoint(guiFont, codepoint,
                                (Vector2){textBoundsPosition.x + textOffsetX,
                                          textBoundsPosition.y + textOffsetY},
                                (float)GuiGetStyle(DEFAULT, TEXT_SIZE),
                                GuiFade(tint, guiAlpha));
            }
          }
        }
        if (guiFont.glyphs[index].advanceX == 0) {
          textOffsetX += ((float)guiFont.recs[index].width * scaleFactor +
                          (float)GuiGetStyle(DEFAULT, TEXT_SPACING));
        } else {
          textOffsetX += ((float)guiFont.glyphs[index].advanceX * scaleFactor +
                          (float)GuiGetStyle(DEFAULT, TEXT_SPACING));
        }
      }
    }
    if (wrapMode == TEXT_WRAP_NONE) {
      posOffsetY += (float)(GuiGetStyle(DEFAULT, TEXT_SIZE) +
                            GuiGetStyle(DEFAULT, TEXT_LINE_SPACING));
    } else if ((wrapMode == TEXT_WRAP_CHAR) || (wrapMode == TEXT_WRAP_WORD)) {
      posOffsetY += (textOffsetY + GuiGetStyle(DEFAULT, TEXT_SIZE));
    }
  }
}

static inline const char *zgui_GetTextIcon(const char *text, int *iconId) {
  *iconId = -1;
  if (text[0] == '#') {
    char iconValue[4] = {0};
    int pos = 1;
    while ((pos < 4) && (text[pos] >= '0') && (text[pos] <= '9')) {
      iconValue[pos - 1] = text[pos];
      pos++;
    }
    if (text[pos] == '#') {
      int rawIconId = TextToInteger(iconValue);
      if (rawIconId < 512) {
        *iconId = rawIconId;
        if (*iconId >= 0) {
          text += (pos + 1);
        }
      }
    }
  }
  return text;
}

static inline int GuiColorBarAlpha(Rectangle bounds, const char *text, float *alpha) {
  int result = RESULT_NONE;
  GuiState state = guiState;
  float prevAlpha = *alpha;
  Rectangle selector = {
      (float)bounds.x + (*alpha) * bounds.width -
          GuiGetStyle(COLORPICKER, HUEBAR_SELECTOR_HEIGHT) / 2,
      (float)bounds.y - GuiGetStyle(COLORPICKER, HUEBAR_SELECTOR_OVERFLOW),
      (float)GuiGetStyle(COLORPICKER, HUEBAR_SELECTOR_HEIGHT),
      (float)bounds.height + GuiGetStyle(COLORPICKER, HUEBAR_SELECTOR_OVERFLOW) * 2};
  if ((state != STATE_DISABLED) && !guiLocked) {
    Vector2 mousePoint = GetMousePosition();
    if (guiControlExclusiveMode) {
      if ((IsMouseButtonDown(0) ||
           IsGamepadButtonDown(0, GAMEPAD_BUTTON_RIGHT_FACE_DOWN))) {
        if (((int)bounds.x == (int)guiControlExclusiveRec.x &&
             (int)bounds.y == (int)guiControlExclusiveRec.y &&
             (int)bounds.width == (int)guiControlExclusiveRec.width &&
             (int)bounds.height == (int)guiControlExclusiveRec.height)) {
          state = STATE_PRESSED;
          *alpha = (mousePoint.x - bounds.x) / bounds.width;
          if (*alpha <= 0.0f) {
            *alpha = 0.0f;
          }
          if (*alpha >= 1.0f) {
            *alpha = 1.0f;
          }
        }
      } else {
        guiControlExclusiveMode = false;
        guiControlExclusiveRec = (Rectangle){0, 0, 0, 0};
      }
    } else if (CheckCollisionPointRec(mousePoint, bounds) ||
               CheckCollisionPointRec(mousePoint, selector)) {
      if ((IsMouseButtonDown(0) ||
           IsGamepadButtonDown(0, GAMEPAD_BUTTON_RIGHT_FACE_DOWN))) {
        state = STATE_PRESSED;
        guiControlExclusiveMode = true;
        guiControlExclusiveRec = bounds;
        *alpha = (mousePoint.x - bounds.x) / bounds.width;
        if (*alpha <= 0.0f) {
          *alpha = 0.0f;
        }
        if (*alpha >= 1.0f) {
          *alpha = 1.0f;
        }
      } else {
        state = STATE_FOCUSED;
      }
    }
  }
  if (prevAlpha != *alpha) {
    result = RESULT_CHANGED;
  }
  if (state != STATE_DISABLED) {
    int checksX = (int)bounds.width / 10;
    int checksY = (int)bounds.height / 10;
    for (int x = 0; x < checksX; x++) {
      for (int y = 0; y < checksY; y++) {
        Rectangle check = {bounds.x + x * 10, bounds.y + y * 10, 10, 10};
        GuiDrawRectangle(
            check, 0, BLANK,
            ((x + y) % 2)
                ? Fade(GetColor(GuiGetStyle(COLORPICKER, BORDER_COLOR_DISABLED)), 0.4f)
                : Fade(GetColor(GuiGetStyle(COLORPICKER, BASE_COLOR_DISABLED)), 0.4f));
      }
    }
    DrawRectangleGradientEx(
        bounds, (Color){255, 255, 255, 0}, (Color){255, 255, 255, 0},
        Fade((Color){0, 0, 0, 255}, guiAlpha), Fade((Color){0, 0, 0, 255}, guiAlpha));
  } else {
    DrawRectangleGradientEx(
        bounds, Fade(GetColor(GuiGetStyle(COLORPICKER, BASE_COLOR_DISABLED)), 0.1f),
        Fade(GetColor(GuiGetStyle(COLORPICKER, BASE_COLOR_DISABLED)), 0.1f),
        Fade(GetColor(GuiGetStyle(COLORPICKER, BORDER_COLOR_DISABLED)), guiAlpha),
        Fade(GetColor(GuiGetStyle(COLORPICKER, BORDER_COLOR_DISABLED)), guiAlpha));
  }
  GuiDrawRectangle(bounds, GuiGetStyle(COLORPICKER, BORDER_WIDTH),
                   GetColor(GuiGetStyle(COLORPICKER, BORDER + state * 3)), BLANK);
  GuiDrawRectangle(selector, 0, BLANK,
                   GetColor(GuiGetStyle(COLORPICKER, BORDER + state * 3)));
  return result;
}

static inline int GuiColorBarHue(Rectangle bounds, const char *text, float *hue) {
  int result = RESULT_NONE;
  GuiState state = guiState;
  float prevHue = *hue;
  Rectangle selector = {
      (float)bounds.x - GuiGetStyle(COLORPICKER, HUEBAR_SELECTOR_OVERFLOW),
      (float)bounds.y + (*hue) / 360.0f * bounds.height -
          GuiGetStyle(COLORPICKER, HUEBAR_SELECTOR_HEIGHT) / 2,
      (float)bounds.width + GuiGetStyle(COLORPICKER, HUEBAR_SELECTOR_OVERFLOW) * 2,
      (float)GuiGetStyle(COLORPICKER, HUEBAR_SELECTOR_HEIGHT)};
  if ((state != STATE_DISABLED) && !guiLocked) {
    Vector2 mousePoint = GetMousePosition();
    if (guiControlExclusiveMode) {
      if ((IsMouseButtonDown(0) ||
           IsGamepadButtonDown(0, GAMEPAD_BUTTON_RIGHT_FACE_DOWN))) {
        if (((int)bounds.x == (int)guiControlExclusiveRec.x &&
             (int)bounds.y == (int)guiControlExclusiveRec.y &&
             (int)bounds.width == (int)guiControlExclusiveRec.width &&
             (int)bounds.height == (int)guiControlExclusiveRec.height)) {
          state = STATE_PRESSED;
          *hue = (mousePoint.y - bounds.y) * 360 / bounds.height;
          if (*hue <= 0.0f) {
            *hue = 0.0f;
          }
          if (*hue >= 359.0f) {
            *hue = 359.0f;
          }
        }
      } else {
        guiControlExclusiveMode = false;
        guiControlExclusiveRec = (Rectangle){0, 0, 0, 0};
      }
    } else if (CheckCollisionPointRec(mousePoint, bounds) ||
               CheckCollisionPointRec(mousePoint, selector)) {
      if ((IsMouseButtonDown(0) ||
           IsGamepadButtonDown(0, GAMEPAD_BUTTON_RIGHT_FACE_DOWN))) {
        state = STATE_PRESSED;
        guiControlExclusiveMode = true;
        guiControlExclusiveRec = bounds;
        *hue = (mousePoint.y - bounds.y) * 360 / bounds.height;
        if (*hue <= 0.0f) {
          *hue = 0.0f;
        }
        if (*hue >= 359.0f) {
          *hue = 359.0f;
        }
      } else {
        state = STATE_FOCUSED;
      }
    }
  }
  if (prevHue != *hue) {
    result = RESULT_CHANGED;
  }
  if (state != STATE_DISABLED) {
    DrawRectangleGradientEx(
        (Rectangle){bounds.x, bounds.y, bounds.width, bounds.height / 6.0f},
        Fade((Color){255, 0, 0, 255}, guiAlpha),
        Fade((Color){255, 255, 0, 255}, guiAlpha),
        Fade((Color){255, 255, 0, 255}, guiAlpha),
        Fade((Color){255, 0, 0, 255}, guiAlpha));
    DrawRectangleGradientEx((Rectangle){bounds.x, bounds.y + 1 * (bounds.height / 6.0f),
                                        bounds.width, bounds.height / 6.0f},
                            Fade((Color){255, 255, 0, 255}, guiAlpha),
                            Fade((Color){0, 255, 0, 255}, guiAlpha),
                            Fade((Color){0, 255, 0, 255}, guiAlpha),
                            Fade((Color){255, 255, 0, 255}, guiAlpha));
    DrawRectangleGradientEx((Rectangle){bounds.x, bounds.y + 2 * (bounds.height / 6.0f),
                                        bounds.width, bounds.height / 6.0f},
                            Fade((Color){0, 255, 0, 255}, guiAlpha),
                            Fade((Color){0, 255, 255, 255}, guiAlpha),
                            Fade((Color){0, 255, 255, 255}, guiAlpha),
                            Fade((Color){0, 255, 0, 255}, guiAlpha));
    DrawRectangleGradientEx((Rectangle){bounds.x, bounds.y + 3 * (bounds.height / 6.0f),
                                        bounds.width, bounds.height / 6.0f},
                            Fade((Color){0, 255, 255, 255}, guiAlpha),
                            Fade((Color){0, 0, 255, 255}, guiAlpha),
                            Fade((Color){0, 0, 255, 255}, guiAlpha),
                            Fade((Color){0, 255, 255, 255}, guiAlpha));
    DrawRectangleGradientEx((Rectangle){bounds.x, bounds.y + 4 * (bounds.height / 6.0f),
                                        bounds.width, bounds.height / 6.0f},
                            Fade((Color){0, 0, 255, 255}, guiAlpha),
                            Fade((Color){255, 0, 255, 255}, guiAlpha),
                            Fade((Color){255, 0, 255, 255}, guiAlpha),
                            Fade((Color){0, 0, 255, 255}, guiAlpha));
    DrawRectangleGradientEx((Rectangle){bounds.x, bounds.y + 5 * (bounds.height / 6.0f),
                                        bounds.width, bounds.height / 6.0f},
                            Fade((Color){255, 0, 255, 255}, guiAlpha),
                            Fade((Color){255, 0, 0, 255}, guiAlpha),
                            Fade((Color){255, 0, 0, 255}, guiAlpha),
                            Fade((Color){255, 0, 255, 255}, guiAlpha));
  } else {
    DrawRectangleGradientEx(
        bounds,
        Fade(Fade(GetColor(GuiGetStyle(COLORPICKER, BASE_COLOR_DISABLED)), 0.1f),
             guiAlpha),
        Fade(GetColor(GuiGetStyle(COLORPICKER, BORDER_COLOR_DISABLED)), guiAlpha),
        Fade(GetColor(GuiGetStyle(COLORPICKER, BORDER_COLOR_DISABLED)), guiAlpha),
        Fade(Fade(GetColor(GuiGetStyle(COLORPICKER, BASE_COLOR_DISABLED)), 0.1f),
             guiAlpha));
  }
  GuiDrawRectangle(bounds, GuiGetStyle(COLORPICKER, BORDER_WIDTH),
                   GetColor(GuiGetStyle(COLORPICKER, BORDER + state * 3)), BLANK);
  GuiDrawRectangle(selector, 0, BLANK,
                   GetColor(GuiGetStyle(COLORPICKER, BORDER + state * 3)));
  return result;
}

static inline int GuiColorPanel(Rectangle bounds, const char *text, Color *color) {
  int result = RESULT_NONE;
  Vector3 vcolor = {(float)color->r / 255.0f, (float)color->g / 255.0f,
                    (float)color->b / 255.0f};
  Vector3 hsv = zgui_ConvertRGBtoHSV(vcolor);
  Vector3 prevHsv = hsv;
  result = GuiColorPanelHSV(bounds, text, &hsv);
  if ((hsv.x != prevHsv.x) || (hsv.y != prevHsv.y) || (hsv.z != prevHsv.z)) {
    Vector3 rgb = zgui_ConvertHSVtoRGB(hsv);
    *color = (Color){(unsigned char)(255.0f * rgb.x), (unsigned char)(255.0f * rgb.y),
                     (unsigned char)(255.0f * rgb.z), color->a};
  }
  return result;
}

static inline int GuiColorPicker(Rectangle bounds, const char *text, Color *color) {
  int result = RESULT_NONE;
  Color temp = {200, 0, 0, 255};
  if (color == NULL) {
    color = &temp;
  }
  result = GuiColorPanel(bounds, NULL, color);
  Rectangle boundsHue = {(float)bounds.x + bounds.width +
                             GuiGetStyle(COLORPICKER, HUEBAR_PADDING),
                         (float)bounds.y, (float)GuiGetStyle(COLORPICKER, HUEBAR_WIDTH),
                         (float)bounds.height};
  Vector3 hsv = zgui_ConvertRGBtoHSV(
      (Vector3){(*color).r / 255.0f, (*color).g / 255.0f, (*color).b / 255.0f});
  if (result != RESULT_CHANGED) {
    result = GuiColorBarHue(boundsHue, NULL, &hsv.x);
  }
  Vector3 rgb = zgui_ConvertHSVtoRGB(hsv);
  *color = (Color){(unsigned char)round(rgb.x * 255.0f),
                   (unsigned char)round(rgb.y * 255.0f),
                   (unsigned char)round(rgb.z * 255.0f), (*color).a};
  return result;
}

static inline int GuiColorPanelHSV(Rectangle bounds, const char *text,
                                   Vector3 *colorHsv) {
  int result = RESULT_NONE;
  GuiState state = guiState;
  Vector3 prevColorHsv = *colorHsv;
  Vector2 pickerSelector = {0};
  const Color colWhite = {255, 255, 255, 255};
  const Color colBlack = {0, 0, 0, 255};
  pickerSelector.x = bounds.x + (float)colorHsv->y * bounds.width;
  pickerSelector.y = bounds.y + (1.0f - (float)colorHsv->z) * bounds.height;
  Vector3 maxHue = {colorHsv->x, 1.0f, 1.0f};
  Vector3 rgbHue = zgui_ConvertHSVtoRGB(maxHue);
  Color maxHueCol = {(unsigned char)(255.0f * rgbHue.x),
                     (unsigned char)(255.0f * rgbHue.y),
                     (unsigned char)(255.0f * rgbHue.z), 255};
  if ((state != STATE_DISABLED) && !guiLocked) {
    Vector2 mousePoint = GetMousePosition();
    if (guiControlExclusiveMode) {
      if ((IsMouseButtonDown(0) ||
           IsGamepadButtonDown(0, GAMEPAD_BUTTON_RIGHT_FACE_DOWN))) {
        if (((int)bounds.x == (int)guiControlExclusiveRec.x &&
             (int)bounds.y == (int)guiControlExclusiveRec.y &&
             (int)bounds.width == (int)guiControlExclusiveRec.width &&
             (int)bounds.height == (int)guiControlExclusiveRec.height)) {
          pickerSelector = mousePoint;
          if (pickerSelector.x < bounds.x) {
            pickerSelector.x = bounds.x;
          }
          if (pickerSelector.x > bounds.x + bounds.width) {
            pickerSelector.x = bounds.x + bounds.width;
          }
          if (pickerSelector.y < bounds.y) {
            pickerSelector.y = bounds.y;
          }
          if (pickerSelector.y > bounds.y + bounds.height) {
            pickerSelector.y = bounds.y + bounds.height;
          }
          Vector2 colorPick = {pickerSelector.x - bounds.x,
                               pickerSelector.y - bounds.y};
          colorPick.x /= (float)bounds.width;
          colorPick.y /= (float)bounds.height;
          colorHsv->y = colorPick.x;
          colorHsv->z = 1.0f - colorPick.y;
        }
      } else {
        guiControlExclusiveMode = false;
        guiControlExclusiveRec = (Rectangle){0, 0, 0, 0};
      }
    } else if (CheckCollisionPointRec(mousePoint, bounds)) {
      if ((IsMouseButtonDown(0) ||
           IsGamepadButtonDown(0, GAMEPAD_BUTTON_RIGHT_FACE_DOWN))) {
        state = STATE_PRESSED;
        guiControlExclusiveMode = true;
        guiControlExclusiveRec = bounds;
        pickerSelector = mousePoint;
        Vector2 colorPick = {pickerSelector.x - bounds.x, pickerSelector.y - bounds.y};
        colorPick.x /= (float)bounds.width;
        colorPick.y /= (float)bounds.height;
        colorHsv->y = colorPick.x;
        colorHsv->z = 1.0f - colorPick.y;
      } else {
        state = STATE_FOCUSED;
      }
    }
  }
  if ((prevColorHsv.x != colorHsv->x) || (prevColorHsv.y != colorHsv->y) ||
      (prevColorHsv.z != colorHsv->z)) {
    result = RESULT_CHANGED;
  }
  if (state != STATE_DISABLED) {
    DrawRectangleGradientEx(bounds, Fade(colWhite, guiAlpha), Fade(colWhite, guiAlpha),
                            Fade(maxHueCol, guiAlpha), Fade(maxHueCol, guiAlpha));
    DrawRectangleGradientEx(bounds, Fade(colBlack, 0), Fade(colBlack, guiAlpha),
                            Fade(colBlack, guiAlpha), Fade(colBlack, 0));
    Rectangle selector = {
        pickerSelector.x - GuiGetStyle(COLORPICKER, COLOR_SELECTOR_SIZE) / 2,
        pickerSelector.y - GuiGetStyle(COLORPICKER, COLOR_SELECTOR_SIZE) / 2,
        (float)GuiGetStyle(COLORPICKER, COLOR_SELECTOR_SIZE),
        (float)GuiGetStyle(COLORPICKER, COLOR_SELECTOR_SIZE)};
    GuiDrawRectangle(selector, 0, BLANK, colWhite);
  } else {
    DrawRectangleGradientEx(
        bounds,
        Fade(Fade(GetColor(GuiGetStyle(COLORPICKER, BASE_COLOR_DISABLED)), 0.1f),
             guiAlpha),
        Fade(Fade(colBlack, 0.6f), guiAlpha), Fade(Fade(colBlack, 0.6f), guiAlpha),
        Fade(Fade(GetColor(GuiGetStyle(COLORPICKER, BORDER_COLOR_DISABLED)), 0.6f),
             guiAlpha));
  }
  GuiDrawRectangle(bounds, GuiGetStyle(COLORPICKER, BORDER_WIDTH),
                   GetColor(GuiGetStyle(COLORPICKER, BORDER + state * 3)), BLANK);
  return result;
}

static inline int GuiColorPickerHSV(Rectangle bounds, const char *text,
                                    Vector3 *colorHsv) {
  int result = RESULT_NONE;
  Vector3 tempHsv = {0};
  if (colorHsv == NULL) {
    const Vector3 tempColor = {200.0f / 255.0f, 0.0f, 0.0f};
    tempHsv = zgui_ConvertRGBtoHSV(tempColor);
    colorHsv = &tempHsv;
  }
  result = GuiColorPanelHSV(bounds, NULL, colorHsv);
  Rectangle boundsHue = {(float)bounds.x + bounds.width +
                             GuiGetStyle(COLORPICKER, HUEBAR_PADDING),
                         (float)bounds.y, (float)GuiGetStyle(COLORPICKER, HUEBAR_WIDTH),
                         (float)bounds.height};
  if (result == RESULT_NONE) {
    result = GuiColorBarHue(boundsHue, NULL, &colorHsv->x);
  }
  return result;
}

static inline Vector3 zgui_ConvertHSVtoRGB(Vector3 hsv) {
  Vector3 rgb = {0};
  float hh = 0.0f, p = 0.0f, q = 0.0f, t = 0.0f, ff = 0.0f;
  long i = 0;
  if (hsv.y <= 0.0f) {
    rgb.x = hsv.z;
    rgb.y = hsv.z;
    rgb.z = hsv.z;
    return rgb;
  }
  hh = hsv.x;
  if (hh >= 360.0f) {
    hh = 0.0f;
  }
  hh /= 60.0f;
  i = (long)hh;
  ff = hh - i;
  p = hsv.z * (1.0f - hsv.y);
  q = hsv.z * (1.0f - (hsv.y * ff));
  t = hsv.z * (1.0f - (hsv.y * (1.0f - ff)));
  switch (i) {
  case 0: {
    rgb.x = hsv.z;
    rgb.y = t;
    rgb.z = p;
  } break;
  case 1: {
    rgb.x = q;
    rgb.y = hsv.z;
    rgb.z = p;
  } break;
  case 2: {
    rgb.x = p;
    rgb.y = hsv.z;
    rgb.z = t;
  } break;
  case 3: {
    rgb.x = p;
    rgb.y = q;
    rgb.z = hsv.z;
  } break;
  case 4: {
    rgb.x = t;
    rgb.y = p;
    rgb.z = hsv.z;
  } break;
  case 5:
  default: {
    rgb.x = hsv.z;
    rgb.y = p;
    rgb.z = q;
  } break;
  }
  return rgb;
}

static inline Vector3 zgui_ConvertRGBtoHSV(Vector3 rgb) {
  Vector3 hsv = {0};
  float min = 0.0f;
  float max = 0.0f;
  float delta = 0.0f;
  min = (rgb.x < rgb.y) ? rgb.x : rgb.y;
  min = (min < rgb.z) ? min : rgb.z;
  max = (rgb.x > rgb.y) ? rgb.x : rgb.y;
  max = (max > rgb.z) ? max : rgb.z;
  hsv.z = max;
  delta = max - min;
  if (delta < 0.00001f) {
    hsv.y = 0.0f;
    hsv.x = 0.0f;
    return hsv;
  }
  if (max > 0.0f) {
    hsv.y = (delta / max);
  } else {
    hsv.y = 0.0f;
    hsv.x = 0.0f;
    return hsv;
  }
  if (rgb.x >= max) {
    hsv.x = (rgb.y - rgb.z) / delta;
  } else {
    if (rgb.y >= max) {
      hsv.x = 2.0f + (rgb.z - rgb.x) / delta;
    } else {
      hsv.x = 4.0f + (rgb.x - rgb.y) / delta;
    }
  }
  hsv.x *= 60.0f;
  if (hsv.x < 0.0f) {
    hsv.x += 360.0f;
  }
  return hsv;
}

static inline void GuiLoadStyleDefault(void) {
  guiStyleLoaded = true;
  GuiSetStyle(DEFAULT, BORDER_COLOR_NORMAL, 0x838383ff);
  GuiSetStyle(DEFAULT, BASE_COLOR_NORMAL, 0xc9c9c9ff);
  GuiSetStyle(DEFAULT, TEXT_COLOR_NORMAL, 0x686868ff);
  GuiSetStyle(DEFAULT, BORDER_COLOR_FOCUSED, 0x5bb2d9ff);
  GuiSetStyle(DEFAULT, BASE_COLOR_FOCUSED, 0xc9effeff);
  GuiSetStyle(DEFAULT, TEXT_COLOR_FOCUSED, 0x6c9bbcff);
  GuiSetStyle(DEFAULT, BORDER_COLOR_PRESSED, 0x0492c7ff);
  GuiSetStyle(DEFAULT, BASE_COLOR_PRESSED, 0x97e8ffff);
  GuiSetStyle(DEFAULT, TEXT_COLOR_PRESSED, 0x368bafff);
  GuiSetStyle(DEFAULT, BORDER_COLOR_DISABLED, 0xb5c1c2ff);
  GuiSetStyle(DEFAULT, BASE_COLOR_DISABLED, 0xe6e9e9ff);
  GuiSetStyle(DEFAULT, TEXT_COLOR_DISABLED, 0xaeb7b8ff);
  GuiSetStyle(DEFAULT, BORDER_WIDTH, 1);
  GuiSetStyle(DEFAULT, TEXT_PADDING, 0);
  GuiSetStyle(DEFAULT, TEXT_ALIGNMENT, TEXT_ALIGN_CENTER);
  GuiSetStyle(DEFAULT, TEXT_SIZE, 10);
  GuiSetStyle(DEFAULT, TEXT_SPACING, 1);
  GuiSetStyle(DEFAULT, LINE_COLOR, 0x90abb5ff);
  GuiSetStyle(DEFAULT, BACKGROUND_COLOR, 0xf5f5f5ff);
  GuiSetStyle(DEFAULT, TEXT_LINE_SPACING, 12);
  GuiSetStyle(DEFAULT, TEXT_ALIGNMENT_VERTICAL, TEXT_ALIGN_MIDDLE);
  GuiSetStyle(LABEL, TEXT_ALIGNMENT, TEXT_ALIGN_LEFT);
  GuiSetStyle(BUTTON, BORDER_WIDTH, 2);
  GuiSetStyle(SLIDER, TEXT_PADDING, 4);
  GuiSetStyle(PROGRESSBAR, TEXT_PADDING, 4);
  GuiSetStyle(CHECKBOX, TEXT_PADDING, 4);
  GuiSetStyle(CHECKBOX, TEXT_ALIGNMENT, TEXT_ALIGN_RIGHT);
  GuiSetStyle(DROPDOWNBOX, TEXT_PADDING, 0);
  GuiSetStyle(DROPDOWNBOX, TEXT_ALIGNMENT, TEXT_ALIGN_CENTER);
  GuiSetStyle(TEXTBOX, TEXT_PADDING, 4);
  GuiSetStyle(TEXTBOX, TEXT_ALIGNMENT, TEXT_ALIGN_LEFT);
  GuiSetStyle(VALUEBOX, TEXT_PADDING, 0);
  GuiSetStyle(VALUEBOX, TEXT_ALIGNMENT, TEXT_ALIGN_LEFT);
  GuiSetStyle(STATUSBAR, TEXT_PADDING, 8);
  GuiSetStyle(STATUSBAR, TEXT_ALIGNMENT, TEXT_ALIGN_LEFT);
  GuiSetStyle(TABBAR, TAB_ITEMS_WIDTH, 160);
  GuiSetStyle(TOGGLE, GROUP_PADDING, 2);
  GuiSetStyle(SLIDER, SLIDER_WIDTH, 16);
  GuiSetStyle(SLIDER, SLIDER_PADDING, 1);
  GuiSetStyle(PROGRESSBAR, PROGRESS_PADDING, 1);
  GuiSetStyle(CHECKBOX, CHECK_PADDING, 1);
  GuiSetStyle(COMBOBOX, COMBO_BUTTON_WIDTH, 32);
  GuiSetStyle(COMBOBOX, COMBO_BUTTON_SPACING, 2);
  GuiSetStyle(DROPDOWNBOX, ARROW_PADDING, 16);
  GuiSetStyle(DROPDOWNBOX, DROPDOWN_ITEMS_SPACING, 2);
  GuiSetStyle(VALUEBOX, SPINNER_BUTTON_WIDTH, 24);
  GuiSetStyle(VALUEBOX, SPINNER_BUTTON_SPACING, 2);
  GuiSetStyle(SCROLLBAR, BORDER_WIDTH, 0);
  GuiSetStyle(SCROLLBAR, ARROWS_VISIBLE, 0);
  GuiSetStyle(SCROLLBAR, ARROWS_SIZE, 6);
  GuiSetStyle(SCROLLBAR, SCROLL_SLIDER_PADDING, 0);
  GuiSetStyle(SCROLLBAR, SCROLL_SLIDER_SIZE, 16);
  GuiSetStyle(SCROLLBAR, SCROLL_PADDING, 0);
  GuiSetStyle(SCROLLBAR, SCROLL_SPEED, 12);
  GuiSetStyle(LISTVIEW, LIST_ITEMS_HEIGHT, 28);
  GuiSetStyle(LISTVIEW, LIST_ITEMS_SPACING, 2);
  GuiSetStyle(LISTVIEW, LIST_ITEMS_BORDER_WIDTH, 1);
  GuiSetStyle(LISTVIEW, SCROLLBAR_WIDTH, 12);
  GuiSetStyle(LISTVIEW, SCROLLBAR_SIDE, 1);
  GuiSetStyle(COLORPICKER, COLOR_SELECTOR_SIZE, 8);
  GuiSetStyle(COLORPICKER, HUEBAR_WIDTH, 16);
  GuiSetStyle(COLORPICKER, HUEBAR_PADDING, 8);
  GuiSetStyle(COLORPICKER, HUEBAR_SELECTOR_HEIGHT, 8);
  GuiSetStyle(COLORPICKER, HUEBAR_SELECTOR_OVERFLOW, 2);
  guiFont = (Font){0};
}
#endif
