#include "raygui.h"
#include <ziran_value.h>
#include <zx.h>

static Value set_style(Value context, Value args) {
  (void)context;
  GuiSetStyle((int)zx_number(zx_get(args, 0)), (int)zx_number(zx_get(args, 1)),
              (int)zx_number(zx_get(args, 2)));
  return zx_null();
}

static Value get_style(Value context, Value args) {
  (void)context;
  return zx(
      GuiGetStyle((int)zx_number(zx_get(args, 0)), (int)zx_number(zx_get(args, 1))));
}

static void zx_module_init(void) {
  zxv_export("GuiSetStyle", zxv_bind(set_style, zx_null()),
             "(control: number, property: number, value: number) => void");
  zxv_export("GuiGetStyle", zxv_bind(get_style, zx_null()),
             "(control: number, property: number) => number");
}
