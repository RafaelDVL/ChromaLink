#include "effects/RainbowEffect.h"

void RainbowEffect::reset(EffectContext& ctx) {
  hue_ = 0;
  fill_solid(ctx.leds, ctx.numLeds, CHSV(hue_, 255, 255));
}

void RainbowEffect::update(EffectContext& ctx) {
  hue_ += ctx.reversed ? -1 : 1;
  fill_solid(ctx.leds, ctx.numLeds, CHSV(hue_, 255, 255));
}
