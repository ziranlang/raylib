#include "raylib.h"
#include <ziran_value.h>
#include <zx.h>

static Rectangle rect(Value r) {
  return (Rectangle){zx_number(zx_get(r, "x")), zx_number(zx_get(r, "y")),
                     zx_number(zx_get(r, "width")), zx_number(zx_get(r, "height"))};
}

static Value overlaps(Value context, Value args) {
  (void)context;
  return zx_bool(CheckCollisionRecs(rect(zx_get(args, 0)), rect(zx_get(args, 1))));
}

static Value lerp(Value context, Value args) {
  (void)context;
  Color a = GetColor((unsigned int)zx_number(zx_get(args, 0)));
  Color b = GetColor((unsigned int)zx_number(zx_get(args, 1)));
  return zx(
      (double)(unsigned int)ColorToInt(ColorLerp(a, b, zx_number(zx_get(args, 2)))));
}

static void zx_module_init(void) {
  zxv_export("CheckCollisionRecs", zxv_bind(overlaps, zx_null()),
             "(a: { x: number, y: number, width: number, height: number }, b: { x: "
             "number, y: number, width: number, height: number }) => boolean");
  zxv_export("ColorLerpRGBA", zxv_bind(lerp, zx_null()),
             "(a: number, b: number, factor: number) => number");
}
