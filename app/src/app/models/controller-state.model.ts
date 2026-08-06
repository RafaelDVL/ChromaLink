export interface EffectInfo {
  index: number;
  name: string;
  directional: boolean;
}

export interface RgbColor {
  r: number;
  g: number;
  b: number;
}

export interface ControllerState {
  effect: EffectInfo;
  color: RgbColor;
  brightness: number;
  speed: number;
  reversed: boolean;
}
