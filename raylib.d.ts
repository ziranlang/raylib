// Generated from the ZX01 image descriptor table.
export declare const Raylib: {
  CheckCollisionRecs: (
    arg0: { x: number; y: number; width: number; height: number },
    arg1: { x: number; y: number; width: number; height: number }
  ) => boolean;
  ColorLerpRGBA: (arg0: number, arg1: number, arg2: number) => number;
  ColorBrightnessRGBA: (arg0: number, arg1: number) => number;
  ColorContrastRGBA: (arg0: number, arg1: number) => number;
};

export declare function ColorContrastRGBA(arg0: number, arg1: number): number;

export declare function ColorBrightnessRGBA(arg0: number, arg1: number): number;

export declare function ColorLerpRGBA(arg0: number, arg1: number, arg2: number): number;

export declare function CheckCollisionRecs(
  arg0: { x: number; y: number; width: number; height: number },
  arg1: { x: number; y: number; width: number; height: number }
): boolean;
