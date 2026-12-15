/* Adapted from raygui 5.0, Copyright (c) 2014-2026 Ramon Santamaria.
 * Portable input and rendering for ZX. See RAYGUI-LICENSE.
 * Included by raygui.h after the primitive controls. */
#include <ctype.h>
#define SCROLLBAR_LEFT_SIDE 0
#define SCROLLBAR_RIGHT_SIDE 1
static int textBoxCursorIndex = 0;
static int autoCursorCounter = 0;

typedef enum {
  ICON_NONE = 0,
  ICON_FOLDER_FILE_OPEN = 1,
  ICON_FILE_SAVE_CLASSIC = 2,
  ICON_FOLDER_OPEN = 3,
  ICON_FOLDER_SAVE = 4,
  ICON_FILE_OPEN = 5,
  ICON_FILE_SAVE = 6,
  ICON_FILE_EXPORT = 7,
  ICON_FILE_ADD = 8,
  ICON_FILE_DELETE = 9,
  ICON_FILETYPE_TEXT = 10,
  ICON_FILETYPE_AUDIO = 11,
  ICON_FILETYPE_IMAGE = 12,
  ICON_FILETYPE_PLAY = 13,
  ICON_FILETYPE_VIDEO = 14,
  ICON_FILETYPE_INFO = 15,
  ICON_FILE_COPY = 16,
  ICON_FILE_CUT = 17,
  ICON_FILE_PASTE = 18,
  ICON_CURSOR_HAND = 19,
  ICON_CURSOR_POINTER = 20,
  ICON_CURSOR_CLASSIC = 21,
  ICON_PENCIL = 22,
  ICON_PENCIL_BIG = 23,
  ICON_BRUSH_CLASSIC = 24,
  ICON_BRUSH_PAINTER = 25,
  ICON_WATER_DROP = 26,
  ICON_COLOR_PICKER = 27,
  ICON_RUBBER = 28,
  ICON_COLOR_BUCKET = 29,
  ICON_TEXT_T = 30,
  ICON_TEXT_A = 31,
  ICON_SCALE = 32,
  ICON_RESIZE = 33,
  ICON_FILTER_POINT = 34,
  ICON_FILTER_BILINEAR = 35,
  ICON_CROP = 36,
  ICON_CROP_ALPHA = 37,
  ICON_SQUARE_TOGGLE = 38,
  ICON_SYMMETRY = 39,
  ICON_SYMMETRY_HORIZONTAL = 40,
  ICON_SYMMETRY_VERTICAL = 41,
  ICON_LENS = 42,
  ICON_LENS_BIG = 43,
  ICON_EYE_ON = 44,
  ICON_EYE_OFF = 45,
  ICON_FILTER_TOP = 46,
  ICON_FILTER = 47,
  ICON_TARGET_POINT = 48,
  ICON_TARGET_SMALL = 49,
  ICON_TARGET_BIG = 50,
  ICON_TARGET_MOVE = 51,
  ICON_CURSOR_MOVE = 52,
  ICON_CURSOR_SCALE = 53,
  ICON_CURSOR_SCALE_RIGHT = 54,
  ICON_CURSOR_SCALE_LEFT = 55,
  ICON_UNDO = 56,
  ICON_REDO = 57,
  ICON_REREDO = 58,
  ICON_MUTATE = 59,
  ICON_ROTATE = 60,
  ICON_REPEAT = 61,
  ICON_SHUFFLE = 62,
  ICON_EMPTYBOX = 63,
  ICON_TARGET = 64,
  ICON_TARGET_SMALL_FILL = 65,
  ICON_TARGET_BIG_FILL = 66,
  ICON_TARGET_MOVE_FILL = 67,
  ICON_CURSOR_MOVE_FILL = 68,
  ICON_CURSOR_SCALE_FILL = 69,
  ICON_CURSOR_SCALE_RIGHT_FILL = 70,
  ICON_CURSOR_SCALE_LEFT_FILL = 71,
  ICON_UNDO_FILL = 72,
  ICON_REDO_FILL = 73,
  ICON_REREDO_FILL = 74,
  ICON_MUTATE_FILL = 75,
  ICON_ROTATE_FILL = 76,
  ICON_REPEAT_FILL = 77,
  ICON_SHUFFLE_FILL = 78,
  ICON_EMPTYBOX_SMALL = 79,
  ICON_BOX = 80,
  ICON_BOX_TOP = 81,
  ICON_BOX_TOP_RIGHT = 82,
  ICON_BOX_RIGHT = 83,
  ICON_BOX_BOTTOM_RIGHT = 84,
  ICON_BOX_BOTTOM = 85,
  ICON_BOX_BOTTOM_LEFT = 86,
  ICON_BOX_LEFT = 87,
  ICON_BOX_TOP_LEFT = 88,
  ICON_BOX_CENTER = 89,
  ICON_BOX_CIRCLE_MASK = 90,
  ICON_POT = 91,
  ICON_ALPHA_MULTIPLY = 92,
  ICON_ALPHA_CLEAR = 93,
  ICON_DITHERING = 94,
  ICON_MIPMAPS = 95,
  ICON_BOX_GRID = 96,
  ICON_GRID = 97,
  ICON_BOX_CORNERS_SMALL = 98,
  ICON_BOX_CORNERS_BIG = 99,
  ICON_FOUR_BOXES = 100,
  ICON_GRID_FILL = 101,
  ICON_BOX_MULTISIZE = 102,
  ICON_ZOOM_SMALL = 103,
  ICON_ZOOM_MEDIUM = 104,
  ICON_ZOOM_BIG = 105,
  ICON_ZOOM_ALL = 106,
  ICON_ZOOM_CENTER = 107,
  ICON_BOX_DOTS_SMALL = 108,
  ICON_BOX_DOTS_BIG = 109,
  ICON_BOX_CONCENTRIC = 110,
  ICON_BOX_GRID_BIG = 111,
  ICON_OK_TICK = 112,
  ICON_CROSS = 113,
  ICON_ARROW_LEFT = 114,
  ICON_ARROW_RIGHT = 115,
  ICON_ARROW_DOWN = 116,
  ICON_ARROW_UP = 117,
  ICON_ARROW_LEFT_FILL = 118,
  ICON_ARROW_RIGHT_FILL = 119,
  ICON_ARROW_DOWN_FILL = 120,
  ICON_ARROW_UP_FILL = 121,
  ICON_AUDIO = 122,
  ICON_FX = 123,
  ICON_WAVE = 124,
  ICON_WAVE_SINUS = 125,
  ICON_WAVE_SQUARE = 126,
  ICON_WAVE_TRIANGULAR = 127,
  ICON_CROSS_SMALL = 128,
  ICON_PLAYER_PREVIOUS = 129,
  ICON_PLAYER_PLAY_BACK = 130,
  ICON_PLAYER_PLAY = 131,
  ICON_PLAYER_PAUSE = 132,
  ICON_PLAYER_STOP = 133,
  ICON_PLAYER_NEXT = 134,
  ICON_PLAYER_RECORD = 135,
  ICON_MAGNET = 136,
  ICON_LOCK_CLOSE = 137,
  ICON_LOCK_OPEN = 138,
  ICON_CLOCK = 139,
  ICON_TOOLS = 140,
  ICON_GEAR = 141,
  ICON_GEAR_BIG = 142,
  ICON_BIN = 143,
  ICON_HAND_POINTER = 144,
  ICON_LASER = 145,
  ICON_COIN = 146,
  ICON_EXPLOSION = 147,
  ICON_1UP = 148,
  ICON_PLAYER = 149,
  ICON_PLAYER_JUMP = 150,
  ICON_KEY = 151,
  ICON_DEMON = 152,
  ICON_TEXT_POPUP = 153,
  ICON_GEAR_EX = 154,
  ICON_CRACK = 155,
  ICON_CRACK_POINTS = 156,
  ICON_STAR = 157,
  ICON_DOOR = 158,
  ICON_EXIT = 159,
  ICON_MODE_2D = 160,
  ICON_MODE_3D = 161,
  ICON_CUBE = 162,
  ICON_CUBE_FACE_TOP = 163,
  ICON_CUBE_FACE_LEFT = 164,
  ICON_CUBE_FACE_FRONT = 165,
  ICON_CUBE_FACE_BOTTOM = 166,
  ICON_CUBE_FACE_RIGHT = 167,
  ICON_CUBE_FACE_BACK = 168,
  ICON_CAMERA = 169,
  ICON_SPECIAL = 170,
  ICON_LINK_NET = 171,
  ICON_LINK_BOXES = 172,
  ICON_LINK_MULTI = 173,
  ICON_LINK = 174,
  ICON_LINK_BROKE = 175,
  ICON_TEXT_NOTES = 176,
  ICON_NOTEBOOK = 177,
  ICON_SUITCASE = 178,
  ICON_SUITCASE_ZIP = 179,
  ICON_MAILBOX = 180,
  ICON_MONITOR = 181,
  ICON_PRINTER = 182,
  ICON_PHOTO_CAMERA = 183,
  ICON_PHOTO_CAMERA_FLASH = 184,
  ICON_HOUSE = 185,
  ICON_HEART = 186,
  ICON_CORNER = 187,
  ICON_VERTICAL_BARS = 188,
  ICON_VERTICAL_BARS_FILL = 189,
  ICON_LIFE_BARS = 190,
  ICON_INFO = 191,
  ICON_CROSSLINE = 192,
  ICON_HELP = 193,
  ICON_FILETYPE_ALPHA = 194,
  ICON_FILETYPE_HOME = 195,
  ICON_LAYERS_VISIBLE = 196,
  ICON_LAYERS = 197,
  ICON_WINDOW = 198,
  ICON_HIDPI = 199,
  ICON_FILETYPE_BINARY = 200,
  ICON_HEX = 201,
  ICON_SHIELD = 202,
  ICON_FILE_NEW = 203,
  ICON_FOLDER_ADD = 204,
  ICON_ALARM = 205,
  ICON_CPU = 206,
  ICON_ROM = 207,
  ICON_STEP_OVER = 208,
  ICON_STEP_INTO = 209,
  ICON_STEP_OUT = 210,
  ICON_RESTART = 211,
  ICON_BREAKPOINT_ON = 212,
  ICON_BREAKPOINT_OFF = 213,
  ICON_BURGER_MENU = 214,
  ICON_CASE_SENSITIVE = 215,
  ICON_REG_EXP = 216,
  ICON_FOLDER = 217,
  ICON_FILE = 218,
  ICON_SAND_TIMER = 219,
  ICON_WARNING = 220,
  ICON_HELP_BOX = 221,
  ICON_INFO_BOX = 222,
  ICON_PRIORITY = 223,
  ICON_LAYERS_ISO = 224,
  ICON_LAYERS2 = 225,
  ICON_MLAYERS = 226,
  ICON_MAPS = 227,
  ICON_HOT = 228,
  ICON_LABEL = 229,
  ICON_NAME_ID = 230,
  ICON_SLICING = 231,
  ICON_MANUAL_CONTROL = 232,
  ICON_COLLISION = 233,
  ICON_CIRCLE_ADD = 234,
  ICON_CIRCLE_ADD_FILL = 235,
  ICON_CIRCLE_WARNING = 236,
  ICON_CIRCLE_WARNING_FILL = 237,
  ICON_BOX_MORE = 238,
  ICON_BOX_MORE_FILL = 239,
  ICON_BOX_MINUS = 240,
  ICON_BOX_MINUS_FILL = 241,
  ICON_UNION = 242,
  ICON_INTERSECTION = 243,
  ICON_DIFFERENCE = 244,
  ICON_SPHERE = 245,
  ICON_CYLINDER = 246,
  ICON_CONE = 247,
  ICON_ELLIPSOID = 248,
  ICON_CAPSULE = 249,
  ICON_FILETYPE_FONT = 250,
  ICON_FILETYPE_3D = 251,
  ICON_FILETYPE_CODE_XML = 252,
  ICON_FILETYPE_CODE_C = 253,
  ICON_FILETYPE_CODE_PYTHON = 254,
  ICON_FILETYPE_CODE_JS = 255,
  ICON_FILETYPE_ICON = 256,
} GuiIconName;

static inline int GuiWindowBox(Rectangle bounds, const char *title);
static inline int GuiScrollPanel(Rectangle bounds, const char *text, Rectangle content,
                                 Vector2 *scroll, Rectangle *view);
static inline int GuiToggleGroup(Rectangle bounds, const char *text, int *active);
static inline int GuiToggleSlider(Rectangle bounds, const char *text, int *active);
static inline int GuiComboBox(Rectangle bounds, const char *text, int *active);
static inline int GuiDropdownBox(Rectangle bounds, const char *text, int *active,
                                 bool editMode);
static inline int GuiTextBox(Rectangle bounds, char *text, int textSize, bool editMode);
static inline int GuiSpinner(Rectangle bounds, const char *text, int *value,
                             int minValue, int maxValue, bool editMode);
static inline int GuiValueBox(Rectangle bounds, const char *text, int *value,
                              int minValue, int maxValue, bool editMode);
static inline int GuiValueBoxFloat(Rectangle bounds, const char *text, char *textValue,
                                   float *value, bool editMode);
static inline int GuiListView(Rectangle bounds, const char *text, int *scrollIndex,
                              int *active);
static inline int GuiListViewEx(Rectangle bounds, char **text, int count,
                                int *scrollIndex, int *active, int *focus);
static inline int GuiTabBar(Rectangle bounds, const char *text, int *hscroll,
                            int *active);
static inline int GuiTabBarEx(Rectangle bounds, char **text, int count, int *hscroll,
                              int *active, int *focus);
static inline int GuiMessageBox(Rectangle bounds, const char *title,
                                const char *message, const char *btnText,
                                int *btnActive);
static inline int GuiTextInputBox(Rectangle bounds, const char *title,
                                  const char *message, char *text, int textSize,
                                  const char *btnText, int *btnActive,
                                  bool *secretViewActive);
static inline int GuiScrollBar(Rectangle bounds, int value, int minValue, int maxValue);
static inline char **GuiTextSplit(const char *text, char delimiter, int *count);

static inline int GuiWindowBox(Rectangle bounds, const char *title) {
  int result = RESULT_NONE;
  int statusBarHeight = 24;
  int statusBorderWidth = GuiGetStyle(STATUSBAR, BORDER_WIDTH);
  Rectangle statusBar = {bounds.x, bounds.y, bounds.width, (float)statusBarHeight};
  if (bounds.height < statusBarHeight * 2.0f) {
    bounds.height = statusBarHeight * 2.0f;
  }
  const float vPadding = statusBarHeight / 2.0f - 18 / 2.0f;
  Rectangle windowPanel = {
      bounds.x, bounds.y + (float)statusBarHeight - (float)statusBorderWidth,
      bounds.width, bounds.height - (float)statusBarHeight + (float)statusBorderWidth};
  Rectangle closeButtonRec = {statusBar.x + statusBar.width - (float)statusBorderWidth -
                                  18 - vPadding,
                              statusBar.y + vPadding, 18, 18};
  GuiPanel(windowPanel, NULL);
  int tempTextAlignment = GuiGetStyle(STATUSBAR, TEXT_ALIGNMENT);
  GuiSetStyle(STATUSBAR, TEXT_ALIGNMENT, TEXT_ALIGN_LEFT);
  GuiStatusBar(statusBar, title);
  GuiSetStyle(STATUSBAR, TEXT_ALIGNMENT, tempTextAlignment);
  int tempBorderWidth = GuiGetStyle(BUTTON, BORDER_WIDTH);
  tempTextAlignment = GuiGetStyle(BUTTON, TEXT_ALIGNMENT);
  GuiSetStyle(BUTTON, BORDER_WIDTH, 1);
  GuiSetStyle(BUTTON, TEXT_ALIGNMENT, TEXT_ALIGN_CENTER);
  result = GuiButton(closeButtonRec, GuiIconText(ICON_CROSS_SMALL, NULL));
  GuiSetStyle(BUTTON, BORDER_WIDTH, tempBorderWidth);
  GuiSetStyle(BUTTON, TEXT_ALIGNMENT, tempTextAlignment);
  return result;
}

static inline int GuiScrollPanel(Rectangle bounds, const char *text, Rectangle content,
                                 Vector2 *scroll, Rectangle *view) {
  int result = RESULT_NONE;
  GuiState state = guiState;
  Rectangle temp = {0};
  if (view == NULL) {
    view = &temp;
  }
  Vector2 scrollPos = {0.0f, 0.0f};
  if (scroll != NULL) {
    scrollPos = *scroll;
  }
  Rectangle statusBar = {bounds.x, bounds.y, bounds.width, (float)24};
  if (bounds.height < 24 * 2.0f) {
    bounds.height = 24 * 2.0f;
  }
  if (text != NULL) {
    bounds.y += (float)24 - 1;
    bounds.height -= (float)24 + 1;
  }
  bool hasHorizontalScrollBar =
      (content.width > bounds.width - 2 * GuiGetStyle(DEFAULT, BORDER_WIDTH)) ? true
                                                                              : false;
  bool hasVerticalScrollBar =
      (content.height > bounds.height - 2 * GuiGetStyle(DEFAULT, BORDER_WIDTH)) ? true
                                                                                : false;
  if (!hasHorizontalScrollBar) {
    hasHorizontalScrollBar =
        (hasVerticalScrollBar &&
         (content.width > (bounds.width - 2 * GuiGetStyle(DEFAULT, BORDER_WIDTH) -
                           GuiGetStyle(LISTVIEW, SCROLLBAR_WIDTH))))
            ? true
            : false;
  }
  if (!hasVerticalScrollBar) {
    hasVerticalScrollBar =
        (hasHorizontalScrollBar &&
         (content.height > (bounds.height - 2 * GuiGetStyle(DEFAULT, BORDER_WIDTH) -
                            GuiGetStyle(LISTVIEW, SCROLLBAR_WIDTH))))
            ? true
            : false;
  }
  int horizontalScrollBarWidth =
      hasHorizontalScrollBar ? GuiGetStyle(LISTVIEW, SCROLLBAR_WIDTH) : 0;
  int verticalScrollBarWidth =
      hasVerticalScrollBar ? GuiGetStyle(LISTVIEW, SCROLLBAR_WIDTH) : 0;
  Rectangle horizontalScrollBar = {
      (float)((GuiGetStyle(LISTVIEW, SCROLLBAR_SIDE) == SCROLLBAR_LEFT_SIDE)
                  ? (float)bounds.x + verticalScrollBarWidth
                  : (float)bounds.x) +
          GuiGetStyle(DEFAULT, BORDER_WIDTH),
      (float)bounds.y + bounds.height - horizontalScrollBarWidth -
          GuiGetStyle(DEFAULT, BORDER_WIDTH),
      (float)bounds.width - verticalScrollBarWidth -
          2 * GuiGetStyle(DEFAULT, BORDER_WIDTH),
      (float)horizontalScrollBarWidth};
  Rectangle verticalScrollBar = {
      (float)((GuiGetStyle(LISTVIEW, SCROLLBAR_SIDE) == SCROLLBAR_LEFT_SIDE)
                  ? (float)bounds.x + GuiGetStyle(DEFAULT, BORDER_WIDTH)
                  : (float)bounds.x + bounds.width - verticalScrollBarWidth -
                        GuiGetStyle(DEFAULT, BORDER_WIDTH)),
      (float)bounds.y + GuiGetStyle(DEFAULT, BORDER_WIDTH),
      (float)verticalScrollBarWidth,
      (float)bounds.height - horizontalScrollBarWidth -
          2 * GuiGetStyle(DEFAULT, BORDER_WIDTH)};
  if (horizontalScrollBar.width < 40) {
    horizontalScrollBar.width = 40;
  }
  if (verticalScrollBar.height < 40) {
    verticalScrollBar.height = 40;
  }
  *view = (GuiGetStyle(LISTVIEW, SCROLLBAR_SIDE) == SCROLLBAR_LEFT_SIDE)
              ? (Rectangle){bounds.x + verticalScrollBarWidth +
                                GuiGetStyle(DEFAULT, BORDER_WIDTH),
                            bounds.y + GuiGetStyle(DEFAULT, BORDER_WIDTH),
                            bounds.width - 2 * GuiGetStyle(DEFAULT, BORDER_WIDTH) -
                                verticalScrollBarWidth,
                            bounds.height - 2 * GuiGetStyle(DEFAULT, BORDER_WIDTH) -
                                horizontalScrollBarWidth}
              : (Rectangle){bounds.x + GuiGetStyle(DEFAULT, BORDER_WIDTH),
                            bounds.y + GuiGetStyle(DEFAULT, BORDER_WIDTH),
                            bounds.width - 2 * GuiGetStyle(DEFAULT, BORDER_WIDTH) -
                                verticalScrollBarWidth,
                            bounds.height - 2 * GuiGetStyle(DEFAULT, BORDER_WIDTH) -
                                horizontalScrollBarWidth};
  if (view->width > content.width) {
    view->width = content.width;
  }
  if (view->height > content.height) {
    view->height = content.height;
  }
  float horizontalMin =
      hasHorizontalScrollBar
          ? ((GuiGetStyle(LISTVIEW, SCROLLBAR_SIDE) == SCROLLBAR_LEFT_SIDE)
                 ? (float)-verticalScrollBarWidth
                 : 0) -
                (float)GuiGetStyle(DEFAULT, BORDER_WIDTH)
          : (((float)GuiGetStyle(LISTVIEW, SCROLLBAR_SIDE) == SCROLLBAR_LEFT_SIDE)
                 ? (float)-verticalScrollBarWidth
                 : 0) -
                (float)GuiGetStyle(DEFAULT, BORDER_WIDTH);
  float horizontalMax =
      hasHorizontalScrollBar
          ? content.width - bounds.width + (float)verticalScrollBarWidth +
                GuiGetStyle(DEFAULT, BORDER_WIDTH) -
                (((float)GuiGetStyle(LISTVIEW, SCROLLBAR_SIDE) == SCROLLBAR_LEFT_SIDE)
                     ? (float)verticalScrollBarWidth
                     : 0)
          : (float)-GuiGetStyle(DEFAULT, BORDER_WIDTH);
  float verticalMin = -(float)GuiGetStyle(DEFAULT, BORDER_WIDTH);
  float verticalMax = hasVerticalScrollBar
                          ? content.height - bounds.height +
                                (float)horizontalScrollBarWidth +
                                (float)GuiGetStyle(DEFAULT, BORDER_WIDTH)
                          : (float)-GuiGetStyle(DEFAULT, BORDER_WIDTH);
  if ((state != STATE_DISABLED) && !guiLocked) {
    Vector2 mousePoint = GetMousePosition();
    if (CheckCollisionPointRec(mousePoint, bounds)) {
      if ((IsMouseButtonDown(MOUSE_BUTTON_LEFT) ||
           IsGamepadButtonDown(0, GAMEPAD_BUTTON_RIGHT_FACE_DOWN))) {
        state = STATE_PRESSED;
      } else {
        state = STATE_FOCUSED;
      }
      float scrollDelta = (GetMouseWheelMove() +
                           (GetGamepadAxisMovement(0, GAMEPAD_AXIS_RIGHT_TRIGGER) + 1) -
                           (GetGamepadAxisMovement(0, GAMEPAD_AXIS_LEFT_TRIGGER) + 1));
      Vector2 scrollSpeed = {content.width / bounds.width,
                             content.height / bounds.height};
      if (scrollSpeed.x < 20) {
        scrollSpeed.x = 20;
      }
      if (scrollSpeed.y < 20) {
        scrollSpeed.y = 20;
      }
      if (hasHorizontalScrollBar &&
          (IsKeyDown(KEY_LEFT_CONTROL) || IsKeyDown(KEY_LEFT_SHIFT))) {
        scrollPos.x += scrollDelta * scrollSpeed.x;
      } else {
        scrollPos.y += scrollDelta * scrollSpeed.y;
      }
    }
  }
  if (scrollPos.x > -horizontalMin) {
    scrollPos.x = -horizontalMin;
  }
  if (scrollPos.x < -horizontalMax) {
    scrollPos.x = -horizontalMax;
  }
  if (scrollPos.y > -verticalMin) {
    scrollPos.y = -verticalMin;
  }
  if (scrollPos.y < -verticalMax) {
    scrollPos.y = -verticalMax;
  }
  if (text != NULL) {
    result = GuiStatusBar(statusBar, text);
  }
  GuiDrawRectangle(bounds, 0, BLANK, GetColor(GuiGetStyle(DEFAULT, BACKGROUND_COLOR)));
  const int slider = GuiGetStyle(SCROLLBAR, SCROLL_SLIDER_SIZE);
  if (hasHorizontalScrollBar) {
    GuiSetStyle(SCROLLBAR, SCROLL_SLIDER_SIZE,
                (int)(((bounds.width - 2 * GuiGetStyle(DEFAULT, BORDER_WIDTH) -
                        verticalScrollBarWidth) /
                       (int)content.width) *
                      ((int)bounds.width - 2 * GuiGetStyle(DEFAULT, BORDER_WIDTH) -
                       verticalScrollBarWidth)));
    scrollPos.x = (float)-GuiScrollBar(horizontalScrollBar, (int)-scrollPos.x,
                                       (int)horizontalMin, (int)horizontalMax);
  } else {
    scrollPos.x = 0.0f;
  }
  if (hasVerticalScrollBar) {
    GuiSetStyle(SCROLLBAR, SCROLL_SLIDER_SIZE,
                (int)(((bounds.height - 2 * GuiGetStyle(DEFAULT, BORDER_WIDTH) -
                        horizontalScrollBarWidth) /
                       (int)content.height) *
                      ((int)bounds.height - 2 * GuiGetStyle(DEFAULT, BORDER_WIDTH) -
                       horizontalScrollBarWidth)));
    scrollPos.y = (float)-GuiScrollBar(verticalScrollBar, (int)-scrollPos.y,
                                       (int)verticalMin, (int)verticalMax);
  } else {
    scrollPos.y = 0.0f;
  }
  if (hasHorizontalScrollBar && hasVerticalScrollBar) {
    Rectangle corner = {(GuiGetStyle(LISTVIEW, SCROLLBAR_SIDE) == SCROLLBAR_LEFT_SIDE)
                            ? (bounds.x + GuiGetStyle(DEFAULT, BORDER_WIDTH) + 2)
                            : (horizontalScrollBar.x + horizontalScrollBar.width + 2),
                        verticalScrollBar.y + verticalScrollBar.height + 2,
                        (float)horizontalScrollBarWidth - 4,
                        (float)verticalScrollBarWidth - 4};
    GuiDrawRectangle(corner, 0, BLANK,
                     GetColor(GuiGetStyle(LISTVIEW, TEXT + (state * 3))));
  }
  GuiDrawRectangle(bounds, GuiGetStyle(LISTVIEW, BORDER_WIDTH),
                   GetColor(GuiGetStyle(LISTVIEW, BORDER + (state * 3))), BLANK);
  GuiSetStyle(SCROLLBAR, SCROLL_SLIDER_SIZE, slider);
  if (scroll != NULL) {
    *scroll = scrollPos;
  }
  return result;
}

static inline int GuiToggleGroup(Rectangle bounds, const char *text, int *active) {
  int result = RESULT_NONE;
  static char itemText[256] = {0};
  memset(itemText, 0, 256);
  int temp = 0;
  int prevActive = (active == NULL) ? 0 : *active;
  if (active == NULL) {
    active = &temp;
  }
  bool toggle = false;
  const char *textPtr = text;
  bool itemReady = false;
  float initBoundsX = bounds.x;
  float initBoundsY = bounds.y;
  if (GuiGetStyle(TOGGLE, GROUP_WIDTH_FULL)) {
    int itemCount = 1;
    for (int c = 0; textPtr[c] != '\0'; c++) {
      if (textPtr[c] == ';') {
        itemCount++;
      }
    }
    bounds.width /= itemCount;
  }
  for (int c = 0, k = 0, itemIndex = 0, row = 0, col = 0, exit = 0; exit == 0; c++) {
    if (textPtr[c] == '\n') {
      row++;
      col = 0;
      itemReady = true;
    } else if (textPtr[c] == ';') {
      col++;
      itemReady = true;
    } else if (textPtr[c] == '\0') {
      itemReady = true;
      exit = 1;
    } else {
      if (k < 255) {
        itemText[k++] = textPtr[c];
      }
    }
    if (itemReady) {
      if (itemIndex == (*active)) {
        toggle = true;
        GuiToggle(bounds, itemText, &toggle);
      } else {
        toggle = false;
        GuiToggle(bounds, itemText, &toggle);
        if (toggle) {
          *active = itemIndex;
        }
      }
      bounds.x =
          initBoundsX + col * (bounds.width + GuiGetStyle(TOGGLE, GROUP_PADDING));
      bounds.y =
          initBoundsY + row * (bounds.height + GuiGetStyle(TOGGLE, GROUP_PADDING));
      itemIndex++;
      itemReady = false;
      memset(itemText, 0, k + 1);
      k = 0;
    }
  }
  if (prevActive != *active) {
    result = RESULT_CHANGED;
  }
  return result;
}

static inline int GuiToggleSlider(Rectangle bounds, const char *text, int *active) {
  int result = RESULT_NONE;
  GuiState state = guiState;
  int temp = 0;
  int prevActive = (active == NULL) ? 0 : *active;
  if (active == NULL) {
    active = &temp;
  }
  int itemCount = 0;
  char **items = NULL;
  if (text != NULL) {
    items = GuiTextSplit(text, ';', &itemCount);
  }
  Rectangle slider = {0,
                      bounds.y + GuiGetStyle(SLIDER, BORDER_WIDTH) +
                          GuiGetStyle(SLIDER, SLIDER_PADDING),
                      (bounds.width - 2 * GuiGetStyle(SLIDER, BORDER_WIDTH) -
                       (itemCount + 1) * GuiGetStyle(SLIDER, SLIDER_PADDING)) /
                          itemCount,
                      bounds.height - 2 * GuiGetStyle(SLIDER, BORDER_WIDTH) -
                          2 * GuiGetStyle(SLIDER, SLIDER_PADDING)};
  if ((state != STATE_DISABLED) && !guiLocked) {
    Vector2 mousePoint = GetMousePosition();
    if (CheckCollisionPointRec(mousePoint, bounds)) {
      if ((IsMouseButtonDown(MOUSE_BUTTON_LEFT) ||
           IsGamepadButtonDown(0, GAMEPAD_BUTTON_RIGHT_FACE_DOWN))) {
        state = STATE_PRESSED;
      } else if ((IsMouseButtonReleased(MOUSE_BUTTON_LEFT) ||
                  IsGamepadButtonReleased(0, GAMEPAD_BUTTON_RIGHT_FACE_DOWN))) {
        state = STATE_PRESSED;
        (*active)++;
        result = 1;
      } else {
        state = STATE_FOCUSED;
      }
    }
    if ((*active) && (state != STATE_FOCUSED)) {
      state = STATE_PRESSED;
    }
  }
  if (*active >= itemCount) {
    *active = 0;
  }
  slider.x = bounds.x + GuiGetStyle(SLIDER, BORDER_WIDTH) +
             (*active + 1) * GuiGetStyle(SLIDER, SLIDER_PADDING) +
             (*active) * slider.width;
  if (prevActive != *active) {
    result = RESULT_CHANGED;
  }
  GuiDrawRectangle(bounds, GuiGetStyle(SLIDER, BORDER_WIDTH),
                   GetColor(GuiGetStyle(TOGGLE, BORDER + (state * 3))),
                   GetColor(GuiGetStyle(TOGGLE, BASE_COLOR_NORMAL)));
  if (state == STATE_NORMAL) {
    GuiDrawRectangle(slider, 0, BLANK,
                     GetColor(GuiGetStyle(SLIDER, BASE_COLOR_PRESSED)));
  } else if (state == STATE_FOCUSED) {
    GuiDrawRectangle(slider, 0, BLANK,
                     GetColor(GuiGetStyle(SLIDER, BASE_COLOR_FOCUSED)));
  } else if (state == STATE_PRESSED) {
    GuiDrawRectangle(slider, 0, BLANK,
                     GetColor(GuiGetStyle(SLIDER, BASE_COLOR_PRESSED)));
  }
  if (text != NULL) {
    Rectangle textBounds = {0};
    textBounds.width = (float)GuiGetTextWidth(text);
    textBounds.height = (float)GuiGetStyle(DEFAULT, TEXT_SIZE);
    textBounds.x = slider.x + slider.width / 2 - textBounds.width / 2;
    textBounds.y = bounds.y + bounds.height / 2 - GuiGetStyle(DEFAULT, TEXT_SIZE) / 2;
    GuiDrawText(items[*active], textBounds, GuiGetStyle(TOGGLE, TEXT_ALIGNMENT),
                Fade(GetColor(GuiGetStyle(TOGGLE, TEXT + (state * 3))), guiAlpha));
  }
  return result;
}

static inline int GuiComboBox(Rectangle bounds, const char *text, int *active) {
  int result = RESULT_NONE;
  GuiState state = guiState;
  int temp = 0;
  int prevActive = (active == NULL) ? 0 : *active;
  if (active == NULL) {
    active = &temp;
  }
  bounds.width -= (GuiGetStyle(COMBOBOX, COMBO_BUTTON_WIDTH) +
                   GuiGetStyle(COMBOBOX, COMBO_BUTTON_SPACING));
  Rectangle selector = {
      (float)bounds.x + bounds.width + GuiGetStyle(COMBOBOX, COMBO_BUTTON_SPACING),
      (float)bounds.y, (float)GuiGetStyle(COMBOBOX, COMBO_BUTTON_WIDTH),
      (float)bounds.height};
  int itemCount = 0;
  char **items = GuiTextSplit(text, ';', &itemCount);
  if (*active < 0) {
    *active = 0;
  } else if (*active > (itemCount - 1)) {
    *active = itemCount - 1;
  }
  if ((state != STATE_DISABLED) && !guiLocked && (itemCount > 1) &&
      !guiControlExclusiveMode) {
    Vector2 mousePoint = GetMousePosition();
    if (CheckCollisionPointRec(mousePoint, bounds) ||
        CheckCollisionPointRec(mousePoint, selector)) {
      if ((IsMouseButtonDown(MOUSE_BUTTON_LEFT) ||
           IsGamepadButtonDown(0, GAMEPAD_BUTTON_RIGHT_FACE_DOWN))) {
        state = STATE_PRESSED;
      } else {
        state = STATE_FOCUSED;
      }
      if ((IsMouseButtonPressed(MOUSE_BUTTON_LEFT) ||
           IsGamepadButtonPressed(0, GAMEPAD_BUTTON_RIGHT_FACE_DOWN))) {
        *active += 1;
        if (*active >= itemCount) {
          *active = 0;
        }
      }
    }
  }
  if (prevActive != *active) {
    result = RESULT_CHANGED;
  }
  GuiDrawRectangle(bounds, GuiGetStyle(COMBOBOX, BORDER_WIDTH),
                   GetColor(GuiGetStyle(COMBOBOX, BORDER + (state * 3))),
                   GetColor(GuiGetStyle(COMBOBOX, BASE + (state * 3))));
  GuiDrawText(items[*active], zgui_GetTextBounds(COMBOBOX, bounds),
              GuiGetStyle(COMBOBOX, TEXT_ALIGNMENT),
              GetColor(GuiGetStyle(COMBOBOX, TEXT + (state * 3))));
  int tempBorderWidth = GuiGetStyle(BUTTON, BORDER_WIDTH);
  int tempTextAlign = GuiGetStyle(BUTTON, TEXT_ALIGNMENT);
  GuiSetStyle(BUTTON, BORDER_WIDTH, 1);
  GuiSetStyle(BUTTON, TEXT_ALIGNMENT, TEXT_ALIGN_CENTER);
  GuiButton(selector, TextFormat("%i/%i", *active + 1, itemCount));
  GuiSetStyle(BUTTON, TEXT_ALIGNMENT, tempTextAlign);
  GuiSetStyle(BUTTON, BORDER_WIDTH, tempBorderWidth);
  return result;
}

static inline int GuiDropdownBox(Rectangle bounds, const char *text, int *active,
                                 bool editMode) {
  int result = RESULT_NONE;
  GuiState state = guiState;
  int temp = 0;
  int prevActive = (active == NULL) ? 0 : *active;
  if (active == NULL) {
    active = &temp;
  }
  int itemSelected = *active;
  int itemFocused = -1;
  int direction = 0;
  if (GuiGetStyle(DROPDOWNBOX, DROPDOWN_ROLL_UP) == 1) {
    direction = 1;
  }
  int itemCount = 0;
  char **items = GuiTextSplit(text, ';', &itemCount);
  Rectangle boundsOpen = bounds;
  boundsOpen.height =
      (itemCount + 1) *
      (bounds.height + GuiGetStyle(DROPDOWNBOX, DROPDOWN_ITEMS_SPACING));
  if (direction == 1) {
    boundsOpen.y -=
        itemCount * (bounds.height + GuiGetStyle(DROPDOWNBOX, DROPDOWN_ITEMS_SPACING)) +
        GuiGetStyle(DROPDOWNBOX, DROPDOWN_ITEMS_SPACING);
  }
  Rectangle itemBounds = bounds;
  if ((state != STATE_DISABLED) && (editMode || !guiLocked) && (itemCount > 1) &&
      !guiControlExclusiveMode) {
    Vector2 mousePoint = GetMousePosition();
    if (editMode) {
      state = STATE_PRESSED;
      if (!CheckCollisionPointRec(mousePoint, boundsOpen)) {
        if ((IsMouseButtonPressed(MOUSE_BUTTON_LEFT) ||
             IsGamepadButtonPressed(0, GAMEPAD_BUTTON_RIGHT_FACE_DOWN)) ||
            (IsMouseButtonReleased(MOUSE_BUTTON_LEFT) ||
             IsGamepadButtonReleased(0, GAMEPAD_BUTTON_RIGHT_FACE_DOWN))) {
          result = 1;
        }
      }
      if (CheckCollisionPointRec(mousePoint, bounds) &&
          (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) ||
           IsGamepadButtonPressed(0, GAMEPAD_BUTTON_RIGHT_FACE_DOWN))) {
        result = 1;
      }
      for (int i = 0; i < itemCount; i++) {
        if (direction == 0) {
          itemBounds.y +=
              (bounds.height + GuiGetStyle(DROPDOWNBOX, DROPDOWN_ITEMS_SPACING));
        } else {
          itemBounds.y -=
              (bounds.height + GuiGetStyle(DROPDOWNBOX, DROPDOWN_ITEMS_SPACING));
        }
        if (CheckCollisionPointRec(mousePoint, itemBounds)) {
          itemFocused = i;
          if ((IsMouseButtonReleased(MOUSE_BUTTON_LEFT) ||
               IsGamepadButtonReleased(0, GAMEPAD_BUTTON_RIGHT_FACE_DOWN))) {
            itemSelected = i;
            result = 1;
          }
          break;
        }
      }
      itemBounds = bounds;
    } else {
      if (CheckCollisionPointRec(mousePoint, bounds)) {
        if ((IsMouseButtonPressed(MOUSE_BUTTON_LEFT) ||
             IsGamepadButtonPressed(0, GAMEPAD_BUTTON_RIGHT_FACE_DOWN))) {
          result = 1;
          state = STATE_PRESSED;
        } else {
          state = STATE_FOCUSED;
        }
      }
    }
  }
  if (editMode) {
    GuiPanel(boundsOpen, NULL);
  }
  GuiDrawRectangle(bounds, GuiGetStyle(DROPDOWNBOX, BORDER_WIDTH),
                   GetColor(GuiGetStyle(DROPDOWNBOX, BORDER + state * 3)),
                   GetColor(GuiGetStyle(DROPDOWNBOX, BASE + state * 3)));
  GuiDrawText(items[itemSelected], zgui_GetTextBounds(DROPDOWNBOX, bounds),
              GuiGetStyle(DROPDOWNBOX, TEXT_ALIGNMENT),
              GetColor(GuiGetStyle(DROPDOWNBOX, TEXT + state * 3)));
  if (editMode) {
    for (int i = 0; i < itemCount; i++) {
      if (direction == 0) {
        itemBounds.y +=
            (bounds.height + GuiGetStyle(DROPDOWNBOX, DROPDOWN_ITEMS_SPACING));
      } else {
        itemBounds.y -=
            (bounds.height + GuiGetStyle(DROPDOWNBOX, DROPDOWN_ITEMS_SPACING));
      }
      if (i == itemSelected) {
        GuiDrawRectangle(itemBounds, GuiGetStyle(DROPDOWNBOX, BORDER_WIDTH),
                         GetColor(GuiGetStyle(DROPDOWNBOX, BORDER_COLOR_PRESSED)),
                         GetColor(GuiGetStyle(DROPDOWNBOX, BASE_COLOR_PRESSED)));
        GuiDrawText(items[i], zgui_GetTextBounds(DROPDOWNBOX, itemBounds),
                    GuiGetStyle(DROPDOWNBOX, TEXT_ALIGNMENT),
                    GetColor(GuiGetStyle(DROPDOWNBOX, TEXT_COLOR_PRESSED)));
      } else if (i == itemFocused) {
        GuiDrawRectangle(itemBounds, GuiGetStyle(DROPDOWNBOX, BORDER_WIDTH),
                         GetColor(GuiGetStyle(DROPDOWNBOX, BORDER_COLOR_FOCUSED)),
                         GetColor(GuiGetStyle(DROPDOWNBOX, BASE_COLOR_FOCUSED)));
        GuiDrawText(items[i], zgui_GetTextBounds(DROPDOWNBOX, itemBounds),
                    GuiGetStyle(DROPDOWNBOX, TEXT_ALIGNMENT),
                    GetColor(GuiGetStyle(DROPDOWNBOX, TEXT_COLOR_FOCUSED)));
      } else {
        GuiDrawText(items[i], zgui_GetTextBounds(DROPDOWNBOX, itemBounds),
                    GuiGetStyle(DROPDOWNBOX, TEXT_ALIGNMENT),
                    GetColor(GuiGetStyle(DROPDOWNBOX, TEXT_COLOR_NORMAL)));
      }
    }
  }
  if (!GuiGetStyle(DROPDOWNBOX, DROPDOWN_ARROW_HIDDEN)) {
    GuiDrawText(
        direction ? GuiIconText(ICON_ARROW_UP_FILL, NULL)
                  : GuiIconText(ICON_ARROW_DOWN_FILL, NULL),
        (Rectangle){bounds.x + bounds.width - GuiGetStyle(DROPDOWNBOX, ARROW_PADDING),
                    bounds.y + bounds.height / 2 - 6, 10, 10},
        TEXT_ALIGN_CENTER, GetColor(GuiGetStyle(DROPDOWNBOX, TEXT + (state * 3))));
  }
  *active = itemSelected;
  if (prevActive != *active) {
    result = RESULT_CHANGED;
  }
  return result;
}

static inline int GuiTextBox(Rectangle bounds, char *text, int textSize,
                             bool editMode) {
  int result = RESULT_NONE;
  GuiState state = guiState;
  bool multiline = false;
  int wrapMode = GuiGetStyle(DEFAULT, TEXT_WRAP_MODE);
  Rectangle textBounds = zgui_GetTextBounds(TEXTBOX, bounds);
  int textLength = (text != NULL) ? (int)strlen(text) : 0;
  int thisCursorIndex = textBoxCursorIndex;
  if (thisCursorIndex > textLength) {
    thisCursorIndex = textLength;
  }
  int textWidth = GuiGetTextWidth(text) - GuiGetTextWidth(text + thisCursorIndex);
  int textIndexOffset = 0;
  Rectangle cursor = {textBounds.x + textWidth + GuiGetStyle(DEFAULT, TEXT_SPACING),
                      textBounds.y + textBounds.height / 2 -
                          GuiGetStyle(DEFAULT, TEXT_SIZE),
                      2, (float)GuiGetStyle(DEFAULT, TEXT_SIZE) * 2};
  if (cursor.height >= bounds.height) {
    cursor.height = bounds.height - GuiGetStyle(TEXTBOX, BORDER_WIDTH) * 2;
  }
  if (cursor.y < (bounds.y + GuiGetStyle(TEXTBOX, BORDER_WIDTH))) {
    cursor.y = bounds.y + GuiGetStyle(TEXTBOX, BORDER_WIDTH);
  }
  Rectangle mouseCursor = cursor;
  mouseCursor.x = -1;
  mouseCursor.width = 1;
  if ((state != STATE_DISABLED) && !GuiGetStyle(TEXTBOX, TEXT_READONLY) && !guiLocked &&
      !guiControlExclusiveMode && (wrapMode == TEXT_WRAP_NONE)) {
    Vector2 mousePosition = GetMousePosition();
    if (editMode) {
      if (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_UP) ||
          IsKeyDown(KEY_DOWN) || IsKeyDown(KEY_BACKSPACE) || IsKeyDown(KEY_DELETE)) {
        autoCursorCounter++;
      } else {
        autoCursorCounter = 0;
      }
      bool autoCursorShouldTrigger =
          (autoCursorCounter > 20) && ((autoCursorCounter % 1) == 0);
      state = STATE_PRESSED;
      if (textBoxCursorIndex > textLength) {
        textBoxCursorIndex = textLength;
      }
      while (textIndexOffset < textBoxCursorIndex && textWidth >= textBounds.width) {
        int nextCodepointSize = 0;
        GetCodepointNext(text + textIndexOffset, &nextCodepointSize);
        textIndexOffset += nextCodepointSize;
        textWidth = GuiGetTextWidth(text + textIndexOffset) -
                    GuiGetTextWidth(text + textBoxCursorIndex);
      }
      int codepoint = GetCharPressed();
      if (multiline && IsKeyPressed(KEY_ENTER)) {
        codepoint = (int)'\n';
      }
      int codepointSize = 0;
      const char *charEncoded = CodepointToUTF8(codepoint, &codepointSize);
      if (((multiline && (codepoint == (int)'\n')) || (codepoint >= 32)) &&
          ((textLength + codepointSize) < textSize)) {
        for (int i = (textLength + codepointSize);
             i >= textBoxCursorIndex + codepointSize; i--) {
          text[i] = text[i - codepointSize];
        }
        for (int i = 0; i < codepointSize; i++) {
          text[textBoxCursorIndex + i] = charEncoded[i];
        }
        textBoxCursorIndex += codepointSize;
        textLength += codepointSize;
        text[textLength] = '\0';
      }
      if ((textLength > 0) && IsKeyPressed(KEY_HOME)) {
        textBoxCursorIndex = 0;
      }
      if ((textLength > textBoxCursorIndex) && IsKeyPressed(KEY_END)) {
        textBoxCursorIndex = textLength;
      }
      if ((textLength > textBoxCursorIndex) && IsKeyPressed(KEY_DELETE) &&
          (IsKeyDown(KEY_LEFT_CONTROL) || IsKeyDown(KEY_RIGHT_CONTROL))) {
        int offset = textBoxCursorIndex;
        int accCodepointSize = 0;
        int nextCodepointSize;
        int nextCodepoint;
        nextCodepoint = GetCodepointNext(text + offset, &nextCodepointSize);
        bool puctuation = ispunct(nextCodepoint & 0xff);
        while (offset < textLength) {
          if ((puctuation && !ispunct(nextCodepoint & 0xff)) ||
              (!puctuation &&
               (isspace(nextCodepoint & 0xff) || ispunct(nextCodepoint & 0xff)))) {
            break;
          }
          offset += nextCodepointSize;
          accCodepointSize += nextCodepointSize;
          nextCodepoint = GetCodepointNext(text + offset, &nextCodepointSize);
        }
        while (offset < textLength) {
          if (!isspace(nextCodepoint & 0xff)) {
            break;
          }
          offset += nextCodepointSize;
          accCodepointSize += nextCodepointSize;
          nextCodepoint = GetCodepointNext(text + offset, &nextCodepointSize);
        }
        for (int i = offset; i <= textLength; i++) {
          text[i - accCodepointSize] = text[i];
        }
        textLength -= accCodepointSize;
      } else if ((textLength > textBoxCursorIndex) &&
                 (IsKeyPressed(KEY_DELETE) ||
                  (IsKeyDown(KEY_DELETE) && autoCursorShouldTrigger))) {
        int nextCodepointSize = 0;
        GetCodepointNext(text + textBoxCursorIndex, &nextCodepointSize);
        for (int i = textBoxCursorIndex + nextCodepointSize; i <= textLength; i++) {
          text[i - nextCodepointSize] = text[i];
        }
        textLength -= nextCodepointSize;
      }
      if ((textBoxCursorIndex > 0) && IsKeyPressed(KEY_BACKSPACE) &&
          (IsKeyDown(KEY_LEFT_CONTROL) || IsKeyDown(KEY_RIGHT_CONTROL))) {
        int offset = textBoxCursorIndex;
        int accCodepointSize = 0;
        int prevCodepointSize = 0;
        int prevCodepoint = 0;
        while (offset > 0) {
          prevCodepoint = GetCodepointPrevious(text + offset, &prevCodepointSize);
          if (!isspace(prevCodepoint & 0xff)) {
            break;
          }
          offset -= prevCodepointSize;
          accCodepointSize += prevCodepointSize;
        }
        bool puctuation = ispunct(prevCodepoint & 0xff);
        while (offset > 0) {
          prevCodepoint = GetCodepointPrevious(text + offset, &prevCodepointSize);
          if ((puctuation && !ispunct(prevCodepoint & 0xff)) ||
              (!puctuation &&
               (isspace(prevCodepoint & 0xff) || ispunct(prevCodepoint & 0xff)))) {
            break;
          }
          offset -= prevCodepointSize;
          accCodepointSize += prevCodepointSize;
        }
        for (int i = textBoxCursorIndex; i <= textLength; i++) {
          text[i - accCodepointSize] = text[i];
        }
        textLength -= accCodepointSize;
        textBoxCursorIndex -= accCodepointSize;
      } else if ((textBoxCursorIndex > 0) &&
                 (IsKeyPressed(KEY_BACKSPACE) ||
                  (IsKeyDown(KEY_BACKSPACE) && autoCursorShouldTrigger))) {
        int prevCodepointSize = 0;
        GetCodepointPrevious(text + textBoxCursorIndex, &prevCodepointSize);
        for (int i = textBoxCursorIndex; i <= textLength; i++) {
          text[i - prevCodepointSize] = text[i];
        }
        textLength -= prevCodepointSize;
        textBoxCursorIndex -= prevCodepointSize;
      }
      if ((textBoxCursorIndex > 0) && IsKeyPressed(KEY_LEFT) &&
          (IsKeyDown(KEY_LEFT_CONTROL) || IsKeyDown(KEY_RIGHT_CONTROL))) {
        int offset = textBoxCursorIndex;
        int prevCodepointSize = 0;
        int prevCodepoint = 0;
        while (offset > 0) {
          prevCodepoint = GetCodepointPrevious(text + offset, &prevCodepointSize);
          if (!isspace(prevCodepoint & 0xff)) {
            break;
          }
          offset -= prevCodepointSize;
        }
        bool puctuation = ispunct(prevCodepoint & 0xff);
        while (offset > 0) {
          prevCodepoint = GetCodepointPrevious(text + offset, &prevCodepointSize);
          if ((puctuation && !ispunct(prevCodepoint & 0xff)) ||
              (!puctuation &&
               (isspace(prevCodepoint & 0xff) || ispunct(prevCodepoint & 0xff)))) {
            break;
          }
          offset -= prevCodepointSize;
        }
        textBoxCursorIndex = offset;
      } else if ((textBoxCursorIndex > 0) &&
                 (IsKeyPressed(KEY_LEFT) ||
                  (IsKeyDown(KEY_LEFT) && autoCursorShouldTrigger))) {
        int prevCodepointSize = 0;
        GetCodepointPrevious(text + textBoxCursorIndex, &prevCodepointSize);
        textBoxCursorIndex -= prevCodepointSize;
      } else if ((textLength > textBoxCursorIndex) && IsKeyPressed(KEY_RIGHT) &&
                 (IsKeyDown(KEY_LEFT_CONTROL) || IsKeyDown(KEY_RIGHT_CONTROL))) {
        int offset = textBoxCursorIndex;
        int nextCodepointSize;
        int nextCodepoint;
        nextCodepoint = GetCodepointNext(text + offset, &nextCodepointSize);
        bool puctuation = ispunct(nextCodepoint & 0xff);
        while (offset < textLength) {
          if ((puctuation && !ispunct(nextCodepoint & 0xff)) ||
              (!puctuation &&
               (isspace(nextCodepoint & 0xff) || ispunct(nextCodepoint & 0xff)))) {
            break;
          }
          offset += nextCodepointSize;
          nextCodepoint = GetCodepointNext(text + offset, &nextCodepointSize);
        }
        while (offset < textLength) {
          if (!isspace(nextCodepoint & 0xff)) {
            break;
          }
          offset += nextCodepointSize;
          nextCodepoint = GetCodepointNext(text + offset, &nextCodepointSize);
        }
        textBoxCursorIndex = offset;
      } else if ((textLength > textBoxCursorIndex) &&
                 (IsKeyPressed(KEY_RIGHT) ||
                  (IsKeyDown(KEY_RIGHT) && autoCursorShouldTrigger))) {
        int nextCodepointSize = 0;
        GetCodepointNext(text + textBoxCursorIndex, &nextCodepointSize);
        textBoxCursorIndex += nextCodepointSize;
      }
      if (IsFontValid(guiFont) && CheckCollisionPointRec(mousePosition, textBounds)) {
        float scaleFactor =
            (float)GuiGetStyle(DEFAULT, TEXT_SIZE) / (float)guiFont.baseSize;
        int codepointIndex = 0;
        float glyphWidth = 0.0f;
        float widthToMouseX = 0;
        int mouseCursorIndex = 0;
        for (int i = textIndexOffset; i < textLength; i += codepointSize) {
          codepoint = GetCodepointNext(&text[i], &codepointSize);
          codepointIndex = GetGlyphIndex(guiFont, codepoint);
          if (guiFont.glyphs[codepointIndex].advanceX == 0) {
            glyphWidth = ((float)guiFont.recs[codepointIndex].width * scaleFactor);
          } else {
            glyphWidth = ((float)guiFont.glyphs[codepointIndex].advanceX * scaleFactor);
          }
          if (mousePosition.x <= (textBounds.x + (widthToMouseX + glyphWidth / 2))) {
            mouseCursor.x = textBounds.x + widthToMouseX;
            mouseCursorIndex = i;
            break;
          }
          widthToMouseX += (glyphWidth + (float)GuiGetStyle(DEFAULT, TEXT_SPACING));
        }
        int textEndWidth = GuiGetTextWidth(text + textIndexOffset);
        if (GetMousePosition().x >= (textBounds.x + textEndWidth - glyphWidth / 2)) {
          mouseCursor.x = textBounds.x + textEndWidth;
          mouseCursorIndex = textLength;
        }
        if ((mouseCursor.x >= 0) &&
            (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) ||
             IsGamepadButtonPressed(0, GAMEPAD_BUTTON_RIGHT_FACE_DOWN))) {
          cursor.x = mouseCursor.x;
          textBoxCursorIndex = mouseCursorIndex;
        }
      } else {
        mouseCursor.x = -1;
      }
      cursor.x = bounds.x + GuiGetStyle(TEXTBOX, TEXT_PADDING) +
                 GuiGetTextWidth(text + textIndexOffset) -
                 GuiGetTextWidth(text + textBoxCursorIndex) +
                 GuiGetStyle(DEFAULT, TEXT_SPACING);
      if ((!multiline && IsKeyPressed(KEY_ENTER)) ||
          (!CheckCollisionPointRec(mousePosition, bounds) &&
           (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) ||
            IsGamepadButtonPressed(0, GAMEPAD_BUTTON_RIGHT_FACE_DOWN)))) {
        textBoxCursorIndex = 0;
        autoCursorCounter = 0;
        result = RESULT_PRESSED;
      }
    } else {
      if (CheckCollisionPointRec(mousePosition, bounds)) {
        state = STATE_FOCUSED;
        if ((IsMouseButtonPressed(MOUSE_BUTTON_LEFT) ||
             IsGamepadButtonPressed(0, GAMEPAD_BUTTON_RIGHT_FACE_DOWN))) {
          textBoxCursorIndex = textLength;
          autoCursorCounter = 0;
          result = RESULT_PRESSED;
        }
      }
    }
  }
  if (state == STATE_PRESSED) {
    GuiDrawRectangle(bounds, GuiGetStyle(TEXTBOX, BORDER_WIDTH),
                     GetColor(GuiGetStyle(TEXTBOX, BORDER + (state * 3))),
                     GetColor(GuiGetStyle(TEXTBOX, BASE_COLOR_PRESSED)));
  } else if (state == STATE_DISABLED) {
    GuiDrawRectangle(bounds, GuiGetStyle(TEXTBOX, BORDER_WIDTH),
                     GetColor(GuiGetStyle(TEXTBOX, BORDER + (state * 3))),
                     GetColor(GuiGetStyle(TEXTBOX, BASE_COLOR_DISABLED)));
  } else {
    GuiDrawRectangle(bounds, GuiGetStyle(TEXTBOX, BORDER_WIDTH),
                     GetColor(GuiGetStyle(TEXTBOX, BORDER + (state * 3))), BLANK);
  }
  GuiDrawText(text + textIndexOffset, textBounds, GuiGetStyle(TEXTBOX, TEXT_ALIGNMENT),
              GetColor(GuiGetStyle(TEXTBOX, TEXT + (state * 3))));
  if (editMode && !GuiGetStyle(TEXTBOX, TEXT_READONLY)) {
    GuiDrawRectangle(cursor, 0, BLANK,
                     GetColor(GuiGetStyle(TEXTBOX, BORDER_COLOR_PRESSED)));
    if (mouseCursor.x >= 0) {
      GuiDrawRectangle(mouseCursor, 0, BLANK,
                       GetColor(GuiGetStyle(TEXTBOX, BORDER_COLOR_PRESSED)));
    }
  } else if (state == STATE_FOCUSED) {
    GuiTooltip(bounds);
  }
  return result;
}

static inline int GuiSpinner(Rectangle bounds, const char *text, int *value,
                             int minValue, int maxValue, bool editMode) {
  int result = 1;
  GuiState state = guiState;
  int tempValue = *value;
  Rectangle valueBoxBounds = {bounds.x + GuiGetStyle(VALUEBOX, SPINNER_BUTTON_WIDTH) +
                                  GuiGetStyle(VALUEBOX, SPINNER_BUTTON_SPACING),
                              bounds.y,
                              bounds.width -
                                  2 * (GuiGetStyle(VALUEBOX, SPINNER_BUTTON_WIDTH) +
                                       GuiGetStyle(VALUEBOX, SPINNER_BUTTON_SPACING)),
                              bounds.height};
  Rectangle leftButtonBound = {(float)bounds.x, (float)bounds.y,
                               (float)GuiGetStyle(VALUEBOX, SPINNER_BUTTON_WIDTH),
                               (float)bounds.height};
  Rectangle rightButtonBound = {
      (float)bounds.x + bounds.width - GuiGetStyle(VALUEBOX, SPINNER_BUTTON_WIDTH),
      (float)bounds.y, (float)GuiGetStyle(VALUEBOX, SPINNER_BUTTON_WIDTH),
      (float)bounds.height};
  Rectangle textBounds = {0};
  if (text != NULL) {
    textBounds.width = (float)GuiGetTextWidth(text) + 2;
    textBounds.height = (float)GuiGetStyle(DEFAULT, TEXT_SIZE);
    textBounds.x = bounds.x + bounds.width + GuiGetStyle(VALUEBOX, TEXT_PADDING);
    textBounds.y = bounds.y + bounds.height / 2 - GuiGetStyle(DEFAULT, TEXT_SIZE) / 2;
    if (GuiGetStyle(VALUEBOX, TEXT_ALIGNMENT) == TEXT_ALIGN_LEFT) {
      textBounds.x = bounds.x - textBounds.width - GuiGetStyle(VALUEBOX, TEXT_PADDING);
    }
  }
  if ((state != STATE_DISABLED) && !guiLocked && !guiControlExclusiveMode) {
    Vector2 mousePoint = GetMousePosition();
    if (CheckCollisionPointRec(mousePoint, bounds)) {
      if ((IsMouseButtonDown(MOUSE_BUTTON_LEFT) ||
           IsGamepadButtonDown(0, GAMEPAD_BUTTON_RIGHT_FACE_DOWN))) {
        state = STATE_PRESSED;
      } else {
        state = STATE_FOCUSED;
      }
    }
  }
  if (GuiButton(leftButtonBound, GuiIconText(ICON_ARROW_LEFT_FILL, NULL))) {
    tempValue--;
  }
  if (GuiButton(rightButtonBound, GuiIconText(ICON_ARROW_RIGHT_FILL, NULL))) {
    tempValue++;
  }
  if (!editMode) {
    if (tempValue < minValue) {
      tempValue = minValue;
    }
    if (tempValue > maxValue) {
      tempValue = maxValue;
    }
  }
  result = GuiValueBox(valueBoxBounds, NULL, &tempValue, minValue, maxValue, editMode);
  int tempBorderWidth = GuiGetStyle(BUTTON, BORDER_WIDTH);
  int tempTextAlign = GuiGetStyle(BUTTON, TEXT_ALIGNMENT);
  GuiSetStyle(BUTTON, BORDER_WIDTH, GuiGetStyle(VALUEBOX, BORDER_WIDTH));
  GuiSetStyle(BUTTON, TEXT_ALIGNMENT, TEXT_ALIGN_CENTER);
  GuiSetStyle(BUTTON, TEXT_ALIGNMENT, tempTextAlign);
  GuiSetStyle(BUTTON, BORDER_WIDTH, tempBorderWidth);
  GuiDrawText(text, textBounds,
              (GuiGetStyle(VALUEBOX, TEXT_ALIGNMENT) == TEXT_ALIGN_RIGHT)
                  ? TEXT_ALIGN_LEFT
                  : TEXT_ALIGN_RIGHT,
              GetColor(GuiGetStyle(LABEL, TEXT + (state * 3))));
  *value = tempValue;
  return result;
}

static inline int GuiValueBox(Rectangle bounds, const char *text, int *value,
                              int minValue, int maxValue, bool editMode) {
  int result = RESULT_NONE;
  GuiState state = guiState;
  char textValue[32 + 1] = {0};
  snprintf(textValue, 32 + 1, "%i", *value);
  Rectangle textBounds = {0};
  if (text != NULL) {
    textBounds.width = (float)GuiGetTextWidth(text) + 2;
    textBounds.height = (float)GuiGetStyle(DEFAULT, TEXT_SIZE);
    textBounds.x = bounds.x + bounds.width + GuiGetStyle(VALUEBOX, TEXT_PADDING);
    textBounds.y = bounds.y + bounds.height / 2 - GuiGetStyle(DEFAULT, TEXT_SIZE) / 2;
    if (GuiGetStyle(VALUEBOX, TEXT_ALIGNMENT) == TEXT_ALIGN_LEFT) {
      textBounds.x = bounds.x - textBounds.width - GuiGetStyle(VALUEBOX, TEXT_PADDING);
    }
  }
  if ((state != STATE_DISABLED) && !guiLocked && !guiControlExclusiveMode) {
    Vector2 mousePoint = GetMousePosition();
    bool valueHasChanged = false;
    if (editMode) {
      state = STATE_PRESSED;
      int keyCount = (int)strlen(textValue);
      if (IsKeyPressed(KEY_MINUS)) {
        if (textValue[0] == '-') {
          for (int i = 0; i < keyCount; i++) {
            textValue[i] = textValue[i + 1];
          }
          keyCount--;
          valueHasChanged = true;
        } else if (keyCount < 32) {
          if (keyCount == 0) {
            textValue[0] = '0';
            textValue[1] = '\0';
            keyCount++;
          }
          for (int i = keyCount; i > -1; i--) {
            textValue[i + 1] = textValue[i];
          }
          textValue[0] = '-';
          keyCount++;
          valueHasChanged = true;
        }
      }
      if ((keyCount >= 0) && (keyCount < 32) &&
          (GuiGetTextWidth(textValue) < bounds.width)) {
        int key = GetCharPressed();
        if ((key >= 48) && (key <= 57)) {
          textValue[keyCount] = (char)key;
          keyCount++;
          valueHasChanged = true;
        }
      }
      if ((keyCount > 0) && IsKeyPressed(KEY_BACKSPACE)) {
        keyCount--;
        textValue[keyCount] = '\0';
        valueHasChanged = true;
      }
      if (valueHasChanged) {
        *value = TextToInteger(textValue);
      }
      if ((IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER)) ||
          (!CheckCollisionPointRec(mousePoint, bounds) &&
           (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) ||
            IsGamepadButtonPressed(0, GAMEPAD_BUTTON_RIGHT_FACE_DOWN)))) {
        if (*value > maxValue) {
          *value = maxValue;
        } else if (*value < minValue) {
          *value = minValue;
        }
        result = RESULT_PRESSED;
      }
    } else {
      if (*value > maxValue) {
        *value = maxValue;
      } else if (*value < minValue) {
        *value = minValue;
      }
      if (CheckCollisionPointRec(mousePoint, bounds)) {
        state = STATE_FOCUSED;
        if ((IsMouseButtonPressed(MOUSE_BUTTON_LEFT) ||
             IsGamepadButtonPressed(0, GAMEPAD_BUTTON_RIGHT_FACE_DOWN))) {
          result = RESULT_PRESSED;
        }
      }
    }
  }
  Color baseColor = BLANK;
  if (state == STATE_PRESSED) {
    baseColor = GetColor(GuiGetStyle(VALUEBOX, BASE_COLOR_PRESSED));
  } else if (state == STATE_DISABLED) {
    baseColor = GetColor(GuiGetStyle(VALUEBOX, BASE_COLOR_DISABLED));
  }
  GuiDrawRectangle(bounds, GuiGetStyle(VALUEBOX, BORDER_WIDTH),
                   GetColor(GuiGetStyle(VALUEBOX, BORDER + (state * 3))), baseColor);
  GuiDrawText(textValue, zgui_GetTextBounds(VALUEBOX, bounds), TEXT_ALIGN_CENTER,
              GetColor(GuiGetStyle(VALUEBOX, TEXT + (state * 3))));
  if (editMode) {
    Rectangle cursor = {bounds.x + GuiGetTextWidth(textValue) / 2 + bounds.width / 2 +
                            1,
                        bounds.y + GuiGetStyle(TEXTBOX, BORDER_WIDTH) + 2, 2,
                        bounds.height - GuiGetStyle(TEXTBOX, BORDER_WIDTH) * 2 - 4};
    if (cursor.height > bounds.height) {
      cursor.height = bounds.height - GuiGetStyle(TEXTBOX, BORDER_WIDTH) * 2;
    }
    GuiDrawRectangle(cursor, 0, BLANK,
                     GetColor(GuiGetStyle(VALUEBOX, BORDER_COLOR_PRESSED)));
  }
  GuiDrawText(text, textBounds,
              (GuiGetStyle(VALUEBOX, TEXT_ALIGNMENT) == TEXT_ALIGN_RIGHT)
                  ? TEXT_ALIGN_LEFT
                  : TEXT_ALIGN_RIGHT,
              GetColor(GuiGetStyle(LABEL, TEXT + (state * 3))));
  return result;
}

static inline int GuiValueBoxFloat(Rectangle bounds, const char *text, char *textValue,
                                   float *value, bool editMode) {
  int result = RESULT_NONE;
  GuiState state = guiState;
  Rectangle textBounds = {0};
  if (text != NULL) {
    textBounds.width = (float)GuiGetTextWidth(text) + 2;
    textBounds.height = (float)GuiGetStyle(DEFAULT, TEXT_SIZE);
    textBounds.x = bounds.x + bounds.width + GuiGetStyle(VALUEBOX, TEXT_PADDING);
    textBounds.y = bounds.y + bounds.height / 2 - GuiGetStyle(DEFAULT, TEXT_SIZE) / 2;
    if (GuiGetStyle(VALUEBOX, TEXT_ALIGNMENT) == TEXT_ALIGN_LEFT) {
      textBounds.x = bounds.x - textBounds.width - GuiGetStyle(VALUEBOX, TEXT_PADDING);
    }
  }
  if ((state != STATE_DISABLED) && !guiLocked && !guiControlExclusiveMode) {
    Vector2 mousePoint = GetMousePosition();
    bool valueHasChanged = false;
    if (editMode) {
      state = STATE_PRESSED;
      int keyCount = (int)strlen(textValue);
      if (IsKeyPressed(KEY_MINUS)) {
        if (textValue[0] == '-') {
          for (int i = 0; i < keyCount; i++) {
            textValue[i] = textValue[i + 1];
          }
          keyCount--;
          valueHasChanged = true;
        } else if (keyCount < (32 - 1)) {
          if (keyCount == 0) {
            textValue[0] = '0';
            textValue[1] = '\0';
            keyCount++;
          }
          for (int i = keyCount; i > -1; i--) {
            textValue[i + 1] = textValue[i];
          }
          textValue[0] = '-';
          keyCount++;
          valueHasChanged = true;
        }
      }
      if (keyCount < 32) {
        if (GuiGetTextWidth(textValue) < bounds.width) {
          int key = GetCharPressed();
          if (((key >= 48) && (key <= 57)) || (key == '.') ||
              ((keyCount == 0) && (key == '+')) || ((keyCount == 0) && (key == '-'))) {
            textValue[keyCount] = (char)key;
            keyCount++;
            valueHasChanged = true;
          }
        }
      }
      if (IsKeyPressed(KEY_BACKSPACE)) {
        if (keyCount > 0) {
          keyCount--;
          textValue[keyCount] = '\0';
          valueHasChanged = true;
        }
      }
      if (valueHasChanged) {
        *value = TextToFloat(textValue);
      }
      if ((IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_KP_ENTER)) ||
          (!CheckCollisionPointRec(mousePoint, bounds) &&
           (IsMouseButtonPressed(MOUSE_BUTTON_LEFT) ||
            IsGamepadButtonPressed(0, GAMEPAD_BUTTON_RIGHT_FACE_DOWN)))) {
        result = RESULT_PRESSED;
      }
    } else {
      if (CheckCollisionPointRec(mousePoint, bounds)) {
        state = STATE_FOCUSED;
        if ((IsMouseButtonPressed(MOUSE_BUTTON_LEFT) ||
             IsGamepadButtonPressed(0, GAMEPAD_BUTTON_RIGHT_FACE_DOWN))) {
          result = RESULT_PRESSED;
        }
      }
    }
  }
  Color baseColor = BLANK;
  if (state == STATE_PRESSED) {
    baseColor = GetColor(GuiGetStyle(VALUEBOX, BASE_COLOR_PRESSED));
  } else if (state == STATE_DISABLED) {
    baseColor = GetColor(GuiGetStyle(VALUEBOX, BASE_COLOR_DISABLED));
  }
  GuiDrawRectangle(bounds, GuiGetStyle(VALUEBOX, BORDER_WIDTH),
                   GetColor(GuiGetStyle(VALUEBOX, BORDER + (state * 3))), baseColor);
  GuiDrawText(textValue, zgui_GetTextBounds(VALUEBOX, bounds), TEXT_ALIGN_CENTER,
              GetColor(GuiGetStyle(VALUEBOX, TEXT + (state * 3))));
  if (editMode) {
    Rectangle cursor = {bounds.x + GuiGetTextWidth(textValue) / 2 + bounds.width / 2 +
                            1,
                        bounds.y + 2 * GuiGetStyle(VALUEBOX, BORDER_WIDTH), 4,
                        bounds.height - 4 * GuiGetStyle(VALUEBOX, BORDER_WIDTH)};
    GuiDrawRectangle(cursor, 0, BLANK,
                     GetColor(GuiGetStyle(VALUEBOX, BORDER_COLOR_PRESSED)));
  }
  GuiDrawText(text, textBounds,
              (GuiGetStyle(VALUEBOX, TEXT_ALIGNMENT) == TEXT_ALIGN_RIGHT)
                  ? TEXT_ALIGN_LEFT
                  : TEXT_ALIGN_RIGHT,
              GetColor(GuiGetStyle(LABEL, TEXT + (state * 3))));
  return result;
}

static inline int GuiListView(Rectangle bounds, const char *text, int *scrollIndex,
                              int *active) {
  int result = RESULT_NONE;
  int itemCount = 0;
  char **items = NULL;
  if (text != NULL) {
    items = GuiTextSplit(text, ';', &itemCount);
  }
  result = GuiListViewEx(bounds, items, itemCount, scrollIndex, active, NULL);
  return result;
}

static inline int GuiListViewEx(Rectangle bounds, char **text, int count,
                                int *scrollIndex, int *active, int *focus) {
  int result = RESULT_NONE;
  GuiState state = guiState;
  int itemFocused = (focus == NULL) ? -1 : *focus;
  int itemSelected = (active == NULL) ? -1 : *active;
  int prevActive = (active == NULL) ? 0 : *active;
  bool useScrollBar = false;
  if ((GuiGetStyle(LISTVIEW, LIST_ITEMS_HEIGHT) +
       GuiGetStyle(LISTVIEW, LIST_ITEMS_SPACING)) *
          count >
      bounds.height) {
    useScrollBar = true;
  }
  Rectangle itemBounds = {0};
  itemBounds.x = bounds.x + GuiGetStyle(LISTVIEW, LIST_ITEMS_SPACING);
  itemBounds.y = bounds.y + GuiGetStyle(LISTVIEW, LIST_ITEMS_SPACING) +
                 GuiGetStyle(DEFAULT, BORDER_WIDTH);
  itemBounds.width = bounds.width - 2 * GuiGetStyle(LISTVIEW, LIST_ITEMS_SPACING) -
                     GuiGetStyle(DEFAULT, BORDER_WIDTH);
  itemBounds.height = (float)GuiGetStyle(LISTVIEW, LIST_ITEMS_HEIGHT);
  if (useScrollBar) {
    itemBounds.width -= GuiGetStyle(LISTVIEW, SCROLLBAR_WIDTH);
  }
  int visibleItems = (int)bounds.height / (GuiGetStyle(LISTVIEW, LIST_ITEMS_HEIGHT) +
                                           GuiGetStyle(LISTVIEW, LIST_ITEMS_SPACING));
  if (visibleItems > count) {
    visibleItems = count;
  }
  int startIndex = (scrollIndex == NULL) ? 0 : *scrollIndex;
  if ((startIndex < 0) || (startIndex > (count - visibleItems))) {
    startIndex = 0;
  }
  int endIndex = startIndex + visibleItems;
  if ((state != STATE_DISABLED) && !guiLocked && !guiControlExclusiveMode) {
    Vector2 mousePoint = GetMousePosition();
    if (CheckCollisionPointRec(mousePoint, bounds)) {
      state = STATE_FOCUSED;
      for (int i = 0; i < visibleItems; i++) {
        if (CheckCollisionPointRec(mousePoint, itemBounds)) {
          itemFocused = startIndex + i;
          if ((IsMouseButtonPressed(MOUSE_BUTTON_LEFT) ||
               IsGamepadButtonPressed(0, GAMEPAD_BUTTON_RIGHT_FACE_DOWN))) {
            if (itemSelected == (startIndex + i)) {
              itemSelected = -1;
            } else {
              itemSelected = startIndex + i;
            }
          }
          break;
        }
        itemBounds.y += (GuiGetStyle(LISTVIEW, LIST_ITEMS_HEIGHT) +
                         GuiGetStyle(LISTVIEW, LIST_ITEMS_SPACING));
      }
      if (useScrollBar) {
        float scrollDelta =
            (GetMouseWheelMove() +
             (GetGamepadAxisMovement(0, GAMEPAD_AXIS_RIGHT_TRIGGER) + 1) -
             (GetGamepadAxisMovement(0, GAMEPAD_AXIS_LEFT_TRIGGER) + 1));
        startIndex -= (int)scrollDelta;
        if (startIndex < 0) {
          startIndex = 0;
        } else if (startIndex > (count - visibleItems)) {
          startIndex = count - visibleItems;
        }
        endIndex = startIndex + visibleItems;
        if (endIndex > count) {
          endIndex = count;
        }
      }
    } else {
      itemFocused = -1;
    }
    itemBounds.y = bounds.y + GuiGetStyle(LISTVIEW, LIST_ITEMS_SPACING) +
                   GuiGetStyle(DEFAULT, BORDER_WIDTH);
  }
  GuiDrawRectangle(bounds, GuiGetStyle(LISTVIEW, BORDER_WIDTH),
                   GetColor(GuiGetStyle(LISTVIEW, BORDER + state * 3)),
                   GetColor(GuiGetStyle(DEFAULT, BACKGROUND_COLOR)));
  for (int i = 0; ((i < visibleItems) && (text != NULL)); i++) {
    if (GuiGetStyle(LISTVIEW, LIST_ITEMS_BORDER_NORMAL)) {
      GuiDrawRectangle(itemBounds, GuiGetStyle(LISTVIEW, LIST_ITEMS_BORDER_WIDTH),
                       GetColor(GuiGetStyle(LISTVIEW, BORDER_COLOR_NORMAL)), BLANK);
    }
    if (state == STATE_DISABLED) {
      if ((startIndex + i) == itemSelected) {
        GuiDrawRectangle(itemBounds, GuiGetStyle(LISTVIEW, LIST_ITEMS_BORDER_WIDTH),
                         GetColor(GuiGetStyle(LISTVIEW, BORDER_COLOR_DISABLED)),
                         GetColor(GuiGetStyle(LISTVIEW, BASE_COLOR_DISABLED)));
      }
      GuiDrawText(text[startIndex + i], zgui_GetTextBounds(LISTVIEW, itemBounds),
                  GuiGetStyle(LISTVIEW, TEXT_ALIGNMENT),
                  GetColor(GuiGetStyle(LISTVIEW, TEXT_COLOR_DISABLED)));
    } else {
      if (((startIndex + i) == itemSelected) && (active != NULL)) {
        GuiDrawRectangle(itemBounds, GuiGetStyle(LISTVIEW, LIST_ITEMS_BORDER_WIDTH),
                         GetColor(GuiGetStyle(LISTVIEW, BORDER_COLOR_PRESSED)),
                         GetColor(GuiGetStyle(LISTVIEW, BASE_COLOR_PRESSED)));
        GuiDrawText(text[startIndex + i], zgui_GetTextBounds(LISTVIEW, itemBounds),
                    GuiGetStyle(LISTVIEW, TEXT_ALIGNMENT),
                    GetColor(GuiGetStyle(LISTVIEW, TEXT_COLOR_PRESSED)));
      } else if (((startIndex + i) == itemFocused)) {
        GuiDrawRectangle(itemBounds, GuiGetStyle(LISTVIEW, LIST_ITEMS_BORDER_WIDTH),
                         GetColor(GuiGetStyle(LISTVIEW, BORDER_COLOR_FOCUSED)),
                         GetColor(GuiGetStyle(LISTVIEW, BASE_COLOR_FOCUSED)));
        GuiDrawText(text[startIndex + i], zgui_GetTextBounds(LISTVIEW, itemBounds),
                    GuiGetStyle(LISTVIEW, TEXT_ALIGNMENT),
                    GetColor(GuiGetStyle(LISTVIEW, TEXT_COLOR_FOCUSED)));
      } else {
        GuiDrawText(text[startIndex + i], zgui_GetTextBounds(LISTVIEW, itemBounds),
                    GuiGetStyle(LISTVIEW, TEXT_ALIGNMENT),
                    GetColor(GuiGetStyle(LISTVIEW, TEXT_COLOR_NORMAL)));
      }
    }
    itemBounds.y += (GuiGetStyle(LISTVIEW, LIST_ITEMS_HEIGHT) +
                     GuiGetStyle(LISTVIEW, LIST_ITEMS_SPACING));
  }
  if (useScrollBar) {
    Rectangle scrollBarBounds = {
        bounds.x + bounds.width - GuiGetStyle(LISTVIEW, BORDER_WIDTH) -
            GuiGetStyle(LISTVIEW, SCROLLBAR_WIDTH),
        bounds.y + GuiGetStyle(LISTVIEW, BORDER_WIDTH),
        (float)GuiGetStyle(LISTVIEW, SCROLLBAR_WIDTH),
        bounds.height - 2 * GuiGetStyle(DEFAULT, BORDER_WIDTH)};
    float percentVisible = (float)(endIndex - startIndex) / count;
    float sliderSize = bounds.height * percentVisible;
    int prevSliderSize = GuiGetStyle(SCROLLBAR, SCROLL_SLIDER_SIZE);
    int prevScrollSpeed = GuiGetStyle(SCROLLBAR, SCROLL_SPEED);
    GuiSetStyle(SCROLLBAR, SCROLL_SLIDER_SIZE, (int)sliderSize);
    GuiSetStyle(SCROLLBAR, SCROLL_SPEED, count - visibleItems);
    startIndex = GuiScrollBar(scrollBarBounds, startIndex, 0, count - visibleItems);
    GuiSetStyle(SCROLLBAR, SCROLL_SPEED, prevScrollSpeed);
    GuiSetStyle(SCROLLBAR, SCROLL_SLIDER_SIZE, prevSliderSize);
  }
  if (active != NULL) {
    *active = itemSelected;
  }
  if (focus != NULL) {
    *focus = itemFocused;
  }
  if (scrollIndex != NULL) {
    *scrollIndex = startIndex;
  }
  if (prevActive != *active) {
    result = RESULT_CHANGED;
  }
  return result;
}

static inline int GuiTabBar(Rectangle bounds, const char *text, int *hscroll,
                            int *active) {
  int result = RESULT_NONE;
  int itemCount = 0;
  char **items = NULL;
  if (text != NULL) {
    items = GuiTextSplit(text, ';', &itemCount);
  }
  result = GuiTabBarEx(bounds, items, itemCount, hscroll, active, NULL);
  return result;
}

static inline int GuiTabBarEx(Rectangle bounds, char **text, int count, int *hscroll,
                              int *active, int *focus) {
  int result = RESULT_NONE;
  int tabItemsWidth = GuiGetStyle(TABBAR, TAB_ITEMS_WIDTH);
  Rectangle tabBounds = {bounds.x, bounds.y, (float)tabItemsWidth, bounds.height};
  if (*active < 0) {
    *active = 0;
  } else if (*active > count - 1) {
    *active = count - 1;
  }
  int prevActive = (active == NULL) ? 0 : *active;
  int offsetX = 0;
  offsetX = (*active * tabItemsWidth) - GetScreenWidth();
  if (offsetX < 0) {
    offsetX = 0;
  }
  bool toggle = false;
  for (int i = 0; i < count; i++) {
    tabBounds.x = bounds.x + (tabItemsWidth + 4) * i + offsetX;
    if (tabBounds.x < GetScreenWidth()) {
      int textAlignment = GuiGetStyle(TOGGLE, TEXT_ALIGNMENT);
      int textPadding = GuiGetStyle(TOGGLE, TEXT_PADDING);
      GuiSetStyle(TOGGLE, TEXT_ALIGNMENT, TEXT_ALIGN_LEFT);
      GuiSetStyle(TOGGLE, TEXT_PADDING, 8);
      if (i == (*active)) {
        toggle = true;
        GuiToggle(tabBounds, text[i], &toggle);
      } else {
        toggle = false;
        GuiToggle(tabBounds, text[i], &toggle);
        if (toggle) {
          *active = i;
        }
      }
      if (CheckCollisionPointRec(GetMousePosition(), tabBounds) &&
          (IsMouseButtonPressed(MOUSE_BUTTON_MIDDLE) ||
           IsGamepadButtonPressed(0, GAMEPAD_BUTTON_RIGHT_FACE_UP))) {
        result = RESULT_TAB_CLOSE;
      }
      GuiSetStyle(TOGGLE, TEXT_PADDING, textPadding);
      GuiSetStyle(TOGGLE, TEXT_ALIGNMENT, textAlignment);
      if (GuiGetStyle(TABBAR, TAB_CLOSE_BUTTON)) {
        int tempBorderWidth = GuiGetStyle(BUTTON, BORDER_WIDTH);
        int tempTextAlignment = GuiGetStyle(BUTTON, TEXT_ALIGNMENT);
        GuiSetStyle(BUTTON, BORDER_WIDTH, 1);
        GuiSetStyle(BUTTON, TEXT_ALIGNMENT, TEXT_ALIGN_CENTER);
        if (GuiButton((Rectangle){tabBounds.x + tabBounds.width - 14 - 5,
                                  tabBounds.y + 5, 14, 14},
                      GuiIconText(ICON_CROSS_SMALL, NULL))) {
          result = RESULT_TAB_CLOSE;
        }
        GuiSetStyle(BUTTON, BORDER_WIDTH, tempBorderWidth);
        GuiSetStyle(BUTTON, TEXT_ALIGNMENT, tempTextAlignment);
      }
    }
  }
  GuiDrawRectangle((Rectangle){bounds.x, bounds.y + bounds.height - 1, bounds.width, 1},
                   0, BLANK, GetColor(GuiGetStyle(TABBAR, BORDER_COLOR_NORMAL)));
  if ((result != RESULT_TAB_CLOSE) && (prevActive != *active)) {
    result = RESULT_CHANGED;
  }
  return result;
}

static inline int GuiMessageBox(Rectangle bounds, const char *title,
                                const char *message, const char *btnText,
                                int *btnActive) {
  int result = RESULT_NONE;
  int buttonCount = 0;
  char **btnTextList = GuiTextSplit(btnText, ';', &buttonCount);
  Rectangle buttonBounds = {0};
  buttonBounds.x = bounds.x + 12;
  buttonBounds.y = bounds.y + bounds.height - 24 - 12;
  buttonBounds.width = (bounds.width - 12 * (buttonCount + 1)) / buttonCount;
  buttonBounds.height = 24;
  Rectangle textBounds = {0};
  textBounds.x = bounds.x + 12;
  textBounds.y = bounds.y + 24 + 12;
  textBounds.width = bounds.width - 12 * 2;
  textBounds.height = bounds.height - 24 - 3 * 12 - 24;
  if (GuiWindowBox(bounds, title) == RESULT_PRESSED) {
    *btnActive = 0;
    result = RESULT_PRESSED;
  }
  int prevTextAlignment = GuiGetStyle(LABEL, TEXT_ALIGNMENT);
  GuiSetStyle(LABEL, TEXT_ALIGNMENT, TEXT_ALIGN_CENTER);
  GuiLabel(textBounds, message);
  GuiSetStyle(LABEL, TEXT_ALIGNMENT, prevTextAlignment);
  prevTextAlignment = GuiGetStyle(BUTTON, TEXT_ALIGNMENT);
  GuiSetStyle(BUTTON, TEXT_ALIGNMENT, TEXT_ALIGN_CENTER);
  for (int i = 0; i < buttonCount; i++) {
    if (GuiButton(buttonBounds, btnTextList[i])) {
      *btnActive = i + 1;
      result = RESULT_PRESSED;
    }
    buttonBounds.x += (buttonBounds.width + 12);
  }
  GuiSetStyle(BUTTON, TEXT_ALIGNMENT, prevTextAlignment);
  return result;
}

static inline int GuiTextInputBox(Rectangle bounds, const char *title,
                                  const char *message, char *text, int textSize,
                                  const char *btnText, int *btnActive,
                                  bool *secretViewActive) {
  int result = RESULT_NONE;
  static bool textEditMode = false;
  int buttonCount = 0;
  char **btnTextList = GuiTextSplit(btnText, ';', &buttonCount);
  Rectangle buttonBounds = {0};
  buttonBounds.x = bounds.x + 12;
  buttonBounds.y = bounds.y + bounds.height - 24 - 12;
  buttonBounds.width = (bounds.width - 12 * (buttonCount + 1)) / buttonCount;
  buttonBounds.height = 24;
  int messageInputHeight =
      (int)bounds.height - 24 - GuiGetStyle(STATUSBAR, BORDER_WIDTH) - 24 - 2 * 12;
  Rectangle textBounds = {0};
  if (message != NULL) {
    int textSize = GuiGetTextWidth(message) + 2;
    textBounds.x = bounds.x + bounds.width / 2 - textSize / 2;
    textBounds.y = bounds.y + 24 + messageInputHeight / 4 -
                   (float)GuiGetStyle(DEFAULT, TEXT_SIZE) / 2;
    textBounds.width = (float)textSize;
    textBounds.height = (float)GuiGetStyle(DEFAULT, TEXT_SIZE);
  }
  Rectangle textBoxBounds = {0};
  textBoxBounds.x = bounds.x + 12;
  textBoxBounds.y = bounds.y + 24 - 26 / 2;
  if (message == NULL) {
    textBoxBounds.y = bounds.y + 24 + 12;
  } else {
    textBoxBounds.y += (messageInputHeight / 2 + messageInputHeight / 4);
  }
  textBoxBounds.width = bounds.width - 12 * 2;
  textBoxBounds.height = 26;
  if (GuiWindowBox(bounds, title) == RESULT_PRESSED) {
    *btnActive = 0;
    result = RESULT_PRESSED;
  }
  if (message != NULL) {
    int prevTextAlignment = GuiGetStyle(LABEL, TEXT_ALIGNMENT);
    GuiSetStyle(LABEL, TEXT_ALIGNMENT, TEXT_ALIGN_CENTER);
    GuiLabel(textBounds, message);
    GuiSetStyle(LABEL, TEXT_ALIGNMENT, prevTextAlignment);
  }
  int prevTextBoxAlignment = GuiGetStyle(TEXTBOX, TEXT_ALIGNMENT);
  GuiSetStyle(TEXTBOX, TEXT_ALIGNMENT, TEXT_ALIGN_LEFT);
  if (secretViewActive != NULL) {
    static char stars[] = "****************";
    if (GuiTextBox((Rectangle){textBoxBounds.x, textBoxBounds.y,
                               textBoxBounds.width - 4 - 26, textBoxBounds.height},
                   ((*secretViewActive == 1) || textEditMode) ? text : stars, textSize,
                   textEditMode) == RESULT_PRESSED) {
      textEditMode = !textEditMode;
    }
    GuiToggle((Rectangle){textBoxBounds.x + textBoxBounds.width - 26, textBoxBounds.y,
                          26, 26},
              (*secretViewActive == 1) ? GuiIconText(ICON_EYE_ON, NULL)
                                       : GuiIconText(ICON_EYE_OFF, NULL),
              secretViewActive);
  } else {
    if (GuiTextBox(textBoxBounds, text, textSize, textEditMode) == RESULT_PRESSED) {
      textEditMode = !textEditMode;
    }
  }
  GuiSetStyle(TEXTBOX, TEXT_ALIGNMENT, prevTextBoxAlignment);
  int prevBtnTextAlignment = GuiGetStyle(BUTTON, TEXT_ALIGNMENT);
  GuiSetStyle(BUTTON, TEXT_ALIGNMENT, TEXT_ALIGN_CENTER);
  for (int i = 0; i < buttonCount; i++) {
    if (GuiButton(buttonBounds, btnTextList[i])) {
      *btnActive = i + 1;
      result = RESULT_PRESSED;
    }
    buttonBounds.x += (buttonBounds.width + 12);
  }
  if (result == RESULT_PRESSED) {
    textEditMode = false;
  }
  GuiSetStyle(BUTTON, TEXT_ALIGNMENT, prevBtnTextAlignment);
  return result;
}

static inline int GuiScrollBar(Rectangle bounds, int value, int minValue,
                               int maxValue) {
  GuiState state = guiState;
  bool isVertical = (bounds.width > bounds.height) ? false : true;
  const int spinnerSize =
      GuiGetStyle(SCROLLBAR, ARROWS_VISIBLE)
          ? (isVertical ? (int)bounds.width - 2 * GuiGetStyle(SCROLLBAR, BORDER_WIDTH)
                        : (int)bounds.height - 2 * GuiGetStyle(SCROLLBAR, BORDER_WIDTH))
          : 0;
  Rectangle arrowUpLeft = {0};
  Rectangle arrowDownRight = {0};
  Rectangle scrollbar = {0};
  Rectangle slider = {0};
  if (value > maxValue) {
    value = maxValue;
  }
  if (value < minValue) {
    value = minValue;
  }
  int valueRange = maxValue - minValue;
  if (valueRange <= 0) {
    valueRange = 1;
  }
  int sliderSize = GuiGetStyle(SCROLLBAR, SCROLL_SLIDER_SIZE);
  if (sliderSize < 1) {
    sliderSize = 1;
  }
  arrowUpLeft = (Rectangle){(float)bounds.x + GuiGetStyle(SCROLLBAR, BORDER_WIDTH),
                            (float)bounds.y + GuiGetStyle(SCROLLBAR, BORDER_WIDTH),
                            (float)spinnerSize, (float)spinnerSize};
  if (isVertical) {
    arrowDownRight = (Rectangle){(float)bounds.x + GuiGetStyle(SCROLLBAR, BORDER_WIDTH),
                                 (float)bounds.y + bounds.height - spinnerSize -
                                     GuiGetStyle(SCROLLBAR, BORDER_WIDTH),
                                 (float)spinnerSize, (float)spinnerSize};
    scrollbar = (Rectangle){bounds.x + GuiGetStyle(SCROLLBAR, BORDER_WIDTH) +
                                GuiGetStyle(SCROLLBAR, SCROLL_PADDING),
                            arrowUpLeft.y + arrowUpLeft.height,
                            bounds.width - 2 * (GuiGetStyle(SCROLLBAR, BORDER_WIDTH) +
                                                GuiGetStyle(SCROLLBAR, SCROLL_PADDING)),
                            bounds.height - arrowUpLeft.height - arrowDownRight.height -
                                2 * GuiGetStyle(SCROLLBAR, BORDER_WIDTH)};
    sliderSize =
        (sliderSize >= scrollbar.height) ? ((int)scrollbar.height - 2) : sliderSize;
    slider =
        (Rectangle){bounds.x + GuiGetStyle(SCROLLBAR, BORDER_WIDTH) +
                        GuiGetStyle(SCROLLBAR, SCROLL_SLIDER_PADDING),
                    scrollbar.y + (int)(((float)(value - minValue) / valueRange) *
                                        (scrollbar.height - sliderSize)),
                    bounds.width - 2 * (GuiGetStyle(SCROLLBAR, BORDER_WIDTH) +
                                        GuiGetStyle(SCROLLBAR, SCROLL_SLIDER_PADDING)),
                    (float)sliderSize};
  } else {
    arrowDownRight = (Rectangle){(float)bounds.x + bounds.width - spinnerSize -
                                     GuiGetStyle(SCROLLBAR, BORDER_WIDTH),
                                 (float)bounds.y + GuiGetStyle(SCROLLBAR, BORDER_WIDTH),
                                 (float)spinnerSize, (float)spinnerSize};
    scrollbar =
        (Rectangle){arrowUpLeft.x + arrowUpLeft.width,
                    bounds.y + GuiGetStyle(SCROLLBAR, BORDER_WIDTH) +
                        GuiGetStyle(SCROLLBAR, SCROLL_PADDING),
                    bounds.width - arrowUpLeft.width - arrowDownRight.width -
                        2 * GuiGetStyle(SCROLLBAR, BORDER_WIDTH),
                    bounds.height - 2 * (GuiGetStyle(SCROLLBAR, BORDER_WIDTH) +
                                         GuiGetStyle(SCROLLBAR, SCROLL_PADDING))};
    sliderSize =
        (sliderSize >= scrollbar.width) ? ((int)scrollbar.width - 2) : sliderSize;
    slider = (Rectangle){scrollbar.x + (int)(((float)(value - minValue) / valueRange) *
                                             (scrollbar.width - sliderSize)),
                         bounds.y + GuiGetStyle(SCROLLBAR, BORDER_WIDTH) +
                             GuiGetStyle(SCROLLBAR, SCROLL_SLIDER_PADDING),
                         (float)sliderSize,
                         bounds.height -
                             2 * (GuiGetStyle(SCROLLBAR, BORDER_WIDTH) +
                                  GuiGetStyle(SCROLLBAR, SCROLL_SLIDER_PADDING))};
  }
  if ((state != STATE_DISABLED) && !guiLocked) {
    Vector2 mousePoint = GetMousePosition();
    if (guiControlExclusiveMode) {
      if ((IsMouseButtonDown(MOUSE_BUTTON_LEFT) ||
           IsGamepadButtonDown(0, GAMEPAD_BUTTON_RIGHT_FACE_DOWN)) &&
          !CheckCollisionPointRec(mousePoint, arrowUpLeft) &&
          !CheckCollisionPointRec(mousePoint, arrowDownRight)) {
        if ((((int)bounds.x == (int)guiControlExclusiveRec.x) &&
             ((int)bounds.y == (int)guiControlExclusiveRec.y) &&
             ((int)bounds.width == (int)guiControlExclusiveRec.width) &&
             ((int)bounds.height == (int)guiControlExclusiveRec.height))) {
          state = STATE_PRESSED;
          if (isVertical) {
            value = (int)(((float)(mousePoint.y - scrollbar.y - slider.height / 2) *
                           valueRange) /
                              (scrollbar.height - slider.height) +
                          minValue);
          } else {
            value = (int)(((float)(mousePoint.x - scrollbar.x - slider.width / 2) *
                           valueRange) /
                              (scrollbar.width - slider.width) +
                          minValue);
          }
        }
      } else {
        guiControlExclusiveMode = false;
        guiControlExclusiveRec = (Rectangle){0, 0, 0, 0};
      }
    } else if (CheckCollisionPointRec(mousePoint, bounds)) {
      state = STATE_FOCUSED;
      float scrollDelta = (GetMouseWheelMove() +
                           (GetGamepadAxisMovement(0, GAMEPAD_AXIS_RIGHT_TRIGGER) + 1) -
                           (GetGamepadAxisMovement(0, GAMEPAD_AXIS_LEFT_TRIGGER) + 1));
      if (scrollDelta != 0) {
        value += (int)scrollDelta;
      }
      if ((IsMouseButtonPressed(MOUSE_BUTTON_LEFT) ||
           IsGamepadButtonPressed(0, GAMEPAD_BUTTON_RIGHT_FACE_DOWN))) {
        guiControlExclusiveMode = true;
        guiControlExclusiveRec = bounds;
        if (CheckCollisionPointRec(mousePoint, arrowUpLeft)) {
          value -= valueRange / GuiGetStyle(SCROLLBAR, SCROLL_SPEED);
        } else if (CheckCollisionPointRec(mousePoint, arrowDownRight)) {
          value += valueRange / GuiGetStyle(SCROLLBAR, SCROLL_SPEED);
        } else if (!CheckCollisionPointRec(mousePoint, slider)) {
          if (isVertical) {
            value = (int)(((float)(mousePoint.y - scrollbar.y - slider.height / 2) *
                           valueRange) /
                              (scrollbar.height - slider.height) +
                          minValue);
          } else {
            value = (int)(((float)(mousePoint.x - scrollbar.x - slider.width / 2) *
                           valueRange) /
                              (scrollbar.width - slider.width) +
                          minValue);
          }
        }
        state = STATE_PRESSED;
      }
    }
    if (value > maxValue) {
      value = maxValue;
    }
    if (value < minValue) {
      value = minValue;
    }
  }
  GuiDrawRectangle(bounds, GuiGetStyle(SCROLLBAR, BORDER_WIDTH),
                   GetColor(GuiGetStyle(LISTVIEW, BORDER + state * 3)),
                   GetColor(GuiGetStyle(DEFAULT, BORDER_COLOR_DISABLED)));
  GuiDrawRectangle(scrollbar, 0, BLANK,
                   GetColor(GuiGetStyle(BUTTON, BASE_COLOR_NORMAL)));
  GuiDrawRectangle(slider, 0, BLANK, GetColor(GuiGetStyle(SLIDER, BORDER + state * 3)));
  if (GuiGetStyle(SCROLLBAR, ARROWS_VISIBLE)) {
    GuiDrawText(isVertical ? GuiIconText(ICON_ARROW_UP_FILL, NULL)
                           : GuiIconText(ICON_ARROW_LEFT_FILL, NULL),
                (Rectangle){arrowUpLeft.x, arrowUpLeft.y,
                            isVertical ? bounds.width : bounds.height,
                            isVertical ? bounds.width : bounds.height},
                TEXT_ALIGN_CENTER, GetColor(GuiGetStyle(SCROLLBAR, TEXT + state * 3)));
    GuiDrawText(isVertical ? GuiIconText(ICON_ARROW_DOWN_FILL, NULL)
                           : GuiIconText(ICON_ARROW_RIGHT_FILL, NULL),
                (Rectangle){arrowDownRight.x, arrowDownRight.y,
                            isVertical ? bounds.width : bounds.height,
                            isVertical ? bounds.width : bounds.height},
                TEXT_ALIGN_CENTER, GetColor(GuiGetStyle(SCROLLBAR, TEXT + state * 3)));
  }
  return value;
}

static inline char **GuiTextSplit(const char *text, char delimiter, int *count) {
  static char *itemPtrs[128] = {0};
  static char buffer[1024] = {0};
  memset(buffer, 0, 1024);
  itemPtrs[0] = buffer;
  int itemCounter = 1;
  for (int i = 0; i < 1024 - 1; i++) {
    buffer[i] = text[i];
    if (buffer[i] == '\0') {
      break;
    } else if ((buffer[i] == delimiter) || (buffer[i] == '\n')) {
      itemPtrs[itemCounter] = buffer + i + 1;
      buffer[i] = '\0';
      itemCounter++;
      if (itemCounter >= 128) {
        break;
      }
    }
  }
  *count = itemCounter;
  return itemPtrs;
}

/* The rGS and rGI headers use little-endian integers, including on hosts
 * where the input buffer is unaligned. Check the complete table before
 * changing any of the active style or icon data. */
static inline unsigned int zgui_u16(const unsigned char *src) {
  return src[0] | (src[1] << 8);
}

static inline unsigned int zgui_u32(const unsigned char *src) {
  return zgui_u16(src) | (zgui_u16(src + 2) << 16);
}

static inline void GuiLoadStyleFromMemory(const unsigned char *data, int size) {
  if (!data || size < 16 || memcmp(data, "rGS ", 4)) {
    return;
  }
  unsigned int count = zgui_u32(data + 8);
  if (count > (unsigned int)(size - 16) / 8) {
    return;
  }
  for (unsigned int i = 0; i < count; i++) {
    const unsigned char *p = data + 12 + 8 * i;
    GuiSetStyle(zgui_u16(p), zgui_u16(p + 2), (int)zgui_u32(p + 4));
  }
}

static inline void GuiLoadStyle(const char *path) {
  if (!guiStyleLoaded) {
    GuiLoadStyleDefault();
  }
  int size;
  unsigned char *data = LoadFileData(path, &size);
  if (!data) {
    return;
  }
  if (size > 0 && data[0] == '#') {
    // Custom binary file readers need not append a string terminator.
    char *text = malloc((size_t)size + 1);
    if (!text) {
      UnloadFileData(data);
      return;
    }
    memcpy(text, data, size);
    text[size] = 0;
    const char *line = text;
    while (line && *line) {
      if (*line == 'p') {
        char *end;
        long control = strtol(line + 1, &end, 10);
        if (end != line + 1) {
          const char *key = end;
          long property = strtol(key, &end, 10);
          if (end != key) {
            const char *number = end;
            unsigned long value = strtoul(number, &end, 16);
            if (end != number) {
              GuiSetStyle((int)control, (int)property, (int)value);
            }
          }
        }
      }
      line = strchr(line, '\n');
      if (line) {
        line++;
      }
    }
    free(text);
  } else {
    GuiLoadStyleFromMemory(data, size);
  }
  UnloadFileData(data);
}

static inline char **GuiLoadIconsFromMemory(const unsigned char *data, int size,
                                            bool loadNames) {
  if (!data || size < 12 || memcmp(data, "rGI ", 4)) {
    return NULL;
  }
  int count = zgui_u16(data + 8);
  if (count < 1 || count > 512 || zgui_u16(data + 10) != 16 || size < 12 + 64 * count) {
    return NULL;
  }
  char **names = NULL;
  if (loadNames) {
    names = calloc(512, sizeof(char *));
    if (!names) {
      return NULL;
    }
    for (int i = 0; i < count; i++) {
      names[i] = calloc(33, 1);
      if (!names[i]) {
        for (int j = 0; j < i; j++) {
          free(names[j]);
        }
        free(names);
        return NULL;
      }
      memcpy(names[i], data + 12 + i * 32, 32);
    }
  }
  const unsigned char *bits = data + 12 + 32 * count;
  memset(zgui_icons, 0, sizeof(zgui_icons));
  for (int i = 0; i < count * 8; i++) {
    zgui_icons[i] = zgui_u32(bits + 4 * i);
  }
  return names;
}

static inline char **GuiLoadIcons(const char *path, bool loadNames) {
  int size;
  unsigned char *data = LoadFileData(path, &size);
  char **names = GuiLoadIconsFromMemory(data, size, loadNames);
  UnloadFileData(data);
  return names;
}
