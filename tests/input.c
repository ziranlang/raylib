/* ziran run modules/raylib/tests/input.c
 * Feed complete event bursts to the window poller without timing a real mouse. */
#include <zx.h>
#include <assert.h>

typedef struct {
  int kind, x, y;
} Event;

static const Event *next_event;

static zx_value request_event(zx_value request) {
  if (!zxv_equal(zx_get(request, 0), zxv_string("event")) || !next_event->kind) {
    return zx_undefined();
  }
  const Event *e = next_event++;
  return zx_list(e->kind, e->x, e->y);
}

#undef zxv_call1
#define zxv_call1(service, request) request_event(request)
#include "../raylib.h"

static void frame(int x, int y, bool pressed, bool down, bool released) {
  PollInputEvents();
  assert(GetMouseX() == x && GetMouseY() == y);
  assert(IsMouseButtonPressed(MOUSE_BUTTON_LEFT) == pressed);
  assert(IsMouseButtonDown(MOUSE_BUTTON_LEFT) == down);
  assert(IsMouseButtonReleased(MOUSE_BUTTON_LEFT) == released);
}

int main(void) {
  SetConfigFlags(FLAG_WINDOW_HIDDEN);
  InitWindow(320, 240, "Input");
  zr_host_window = true;
  const Event click[] = {{5, 10, 20}, {6, 0, 1}, {6, 0, 0}, {5, 18, 26}, {0}};
  next_event = click;
  frame(10, 20, true, true, false);
  frame(10, 20, false, false, true);
  frame(18, 26, false, false, false);

  const Event twice[] = {{6, 0, 1}, {6, 0, 0}, {6, 0, 1}, {6, 0, 0}, {0}};
  next_event = twice;
  for (int i = 0; i < 2; i++) {
    frame(18, 26, true, true, false);
    frame(18, 26, false, false, true);
  }
  frame(18, 26, false, false, false);

  const Event drag[] = {{6, 0, 1}, {5, 20, 30}, {5, 70, 90}, {6, 0, 0}, {0}};
  next_event = drag;
  frame(18, 26, true, true, false);
  frame(70, 90, false, true, false);
  frame(70, 90, false, false, true);

  const Event key[] = {{7, 4, 1}, {7, 4, 0}, {0}};
  next_event = key;
  PollInputEvents();
  assert(IsKeyPressed(KEY_A) && GetKeyPressed() == KEY_A);
  PollInputEvents();
  assert(IsKeyReleased(KEY_A) && GetKeyPressed() == 0);
  CloseWindow();
  puts("Quick click, double click, drag and key tap passed");
  return 0;
}
