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

static void bind_GuiEnable(void) {
  GuiEnable();
}

static void bind_GuiDisable(void) {
  GuiDisable();
}

static void bind_GuiLock(void) {
  GuiLock();
}

static void bind_GuiUnlock(void) {
  GuiUnlock();
}

static void bind_GuiLoadStyleDefault(void) {
  GuiLoadStyleDefault();
}

static double bind_GuiGetState(void) {
  return GuiGetState();
}

static Value bind_GuiIsLocked(void) {
  return zx_bool(GuiIsLocked());
}

static void bind_GuiSetState(double state) {
  GuiSetState(state);
}

static void bind_GuiSetAlpha(double alpha) {
  GuiSetAlpha(alpha);
}

static void bind_GuiSetIconScale(double scale) {
  GuiSetIconScale(scale);
}

static void zx_module_init(void) {
  Value api = zx_object();
  zx_set(api, "GuiSetStyle", zxv_bind(set_style, zx_null()));
  zxv_export("GuiSetStyle", zx_get(api, "GuiSetStyle"),
             "(control: number, property: number, value: number) => void");
  zx_set(api, "GuiGetStyle", zxv_bind(get_style, zx_null()));
  zxv_export("GuiGetStyle", zx_get(api, "GuiGetStyle"),
             "(control: number, property: number) => number");
  zx_set(api, "GuiEnable", zxv_callback(bind_GuiEnable));
  zxv_export("GuiEnable", zx_get(api, "GuiEnable"), "() => void");
  zx_set(api, "GuiDisable", zxv_callback(bind_GuiDisable));
  zxv_export("GuiDisable", zx_get(api, "GuiDisable"), "() => void");
  zx_set(api, "GuiLock", zxv_callback(bind_GuiLock));
  zxv_export("GuiLock", zx_get(api, "GuiLock"), "() => void");
  zx_set(api, "GuiUnlock", zxv_callback(bind_GuiUnlock));
  zxv_export("GuiUnlock", zx_get(api, "GuiUnlock"), "() => void");
  zx_set(api, "GuiLoadStyleDefault", zxv_callback(bind_GuiLoadStyleDefault));
  zxv_export("GuiLoadStyleDefault", zx_get(api, "GuiLoadStyleDefault"), "() => void");
  zx_set(api, "GuiGetState", zxv_callback(bind_GuiGetState));
  zxv_export("GuiGetState", zx_get(api, "GuiGetState"), "() => number");
  zx_set(api, "GuiIsLocked", zxv_callback(bind_GuiIsLocked));
  zxv_export("GuiIsLocked", zx_get(api, "GuiIsLocked"), "() => boolean");
  zx_set(api, "GuiSetState", zxv_callback(bind_GuiSetState));
  zxv_export("GuiSetState", zx_get(api, "GuiSetState"), "(state: number) => void");
  zx_set(api, "GuiSetAlpha", zxv_callback(bind_GuiSetAlpha));
  zxv_export("GuiSetAlpha", zx_get(api, "GuiSetAlpha"), "(alpha: number) => void");
  zx_set(api, "GuiSetIconScale", zxv_callback(bind_GuiSetIconScale));
  zxv_export("GuiSetIconScale", zx_get(api, "GuiSetIconScale"),
             "(scale: number) => void");
  zxv_export("Raygui", api,
             "{ GuiSetStyle(control: number, property: number, value: number): void; "
             "GuiGetStyle(control: number, property: number): number; GuiEnable(): "
             "void; GuiDisable(): void; GuiLock(): void; GuiUnlock(): void; "
             "GuiLoadStyleDefault(): void; GuiGetState(): number; GuiIsLocked(): "
             "boolean; GuiSetState(state: number): void; GuiSetAlpha(alpha: number): "
             "void; GuiSetIconScale(scale: number): void; }");
}
