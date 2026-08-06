#include "effects/ColorWipeEffect.h"

void ColorWipeEffect::reset(EffectContext& ctx) {
  position_ = 0;
  erasing_ = false;
  fill_solid(ctx.leds, ctx.numLeds, CRGB::Black);
}

void ColorWipeEffect::update(EffectContext& ctx) {
  uint16_t idx = ctx.reversed ? (ctx.numLeds - 1 - position_) : position_;
  ctx.leds[idx] = erasing_ ? CRGB::Black : ctx.color;

  position_++;
  if (position_ >= ctx.numLeds) {
    position_ = 0;
    erasing_ = !erasing_;
  }
}
