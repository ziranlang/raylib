// Generated from the ZX01 image descriptor table.
export declare const Raygui: {
  GuiSetStyle: (arg0: number, arg1: number, arg2: number) => void;
  GuiGetStyle: (arg0: number, arg1: number) => number;
  GuiEnable: () => void;
  GuiDisable: () => void;
  GuiLock: () => void;
  GuiUnlock: () => void;
  GuiLoadStyleDefault: () => void;
  GuiGetState: () => number;
  GuiIsLocked: () => boolean;
  GuiSetState: (arg0: number) => void;
  GuiSetAlpha: (arg0: number) => void;
  GuiSetIconScale: (arg0: number) => void;
};

export declare function GuiSetIconScale(arg0: number): void;

export declare function GuiSetAlpha(arg0: number): void;

export declare function GuiSetState(arg0: number): void;

export declare function GuiIsLocked(): boolean;

export declare function GuiGetState(): number;

export declare function GuiLoadStyleDefault(): void;

export declare function GuiUnlock(): void;

export declare function GuiLock(): void;

export declare function GuiDisable(): void;

export declare function GuiEnable(): void;

export declare function GuiGetStyle(arg0: number, arg1: number): number;

export declare function GuiSetStyle(arg0: number, arg1: number, arg2: number): void;
