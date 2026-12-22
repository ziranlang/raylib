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

static double color_brightness(double rgba, double factor) {
  Color color = ColorBrightness(GetColor((unsigned int)rgba), factor);
  return (double)(unsigned int)ColorToInt(color);
}

static double color_contrast(double rgba, double contrast) {
  Color color = ColorContrast(GetColor((unsigned int)rgba), contrast);
  return (double)(unsigned int)ColorToInt(color);
}

static void zx_module_init(void) {
  zxv_type_source(
      "export declare const CheckCollisionRecs: (a: { x: number; y: number; "
      "width: number; height: number; }, b: { x: number; y: number; width: "
      "number; height: number; }) => boolean;\n"
      "export declare const ColorLerpRGBA: (a: number, b: number, factor: "
      "number) => number;\n"
      "export declare const ColorBrightnessRGBA: (rgba: number, factor: number) "
      "=> number;\n"
      "export declare const ColorContrastRGBA: (rgba: number, contrast: number) "
      "=> number;\n"
      "export declare const Raylib: { CheckCollisionRecs(a: { x: number; y: "
      "number; width: number; height: number; }, b: { x: number; y: number; "
      "width: number; height: number; }): boolean; ColorLerpRGBA(a: number, b: "
      "number, factor: number): number; ColorBrightnessRGBA(rgba: number, "
      "factor: number): number; ColorContrastRGBA(rgba: number, contrast: "
      "number): number; };\n");
  Value api = zx_object();
  zx_set(api, "CheckCollisionRecs", zxv_bind(overlaps, zx_null()));
  zxv_export("CheckCollisionRecs", zx_get(api, "CheckCollisionRecs"));
  zx_set(api, "ColorLerpRGBA", zxv_bind(lerp, zx_null()));
  zxv_export("ColorLerpRGBA", zx_get(api, "ColorLerpRGBA"));
  zx_set(api, "ColorBrightnessRGBA", zxv_callback(color_brightness));
  zxv_export("ColorBrightnessRGBA", zx_get(api, "ColorBrightnessRGBA"));
  zx_set(api, "ColorContrastRGBA", zxv_callback(color_contrast));
  zxv_export("ColorContrastRGBA", zx_get(api, "ColorContrastRGBA"));
  zxv_export("Raylib", api);
}
