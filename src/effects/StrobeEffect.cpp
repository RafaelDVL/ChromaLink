#include "effects/StrobeEffect.h"

namespace {
constexpr uint8_t kTicksPerFlash = 4;
}  // namespace

void StrobeEffect::reset(EffectContext& ctx) {
  tick_ = 0;
  on_ = false;
  fill_solid(ctx.leds, ctx.numLeds, CRGB::Black);
}

void StrobeEffect::update(EffectContext& ctx) {
  tick_++;
  if (tick_ >= kTicksPerFlash) {
    tick_ = 0;
    on_ = !on_;
  }

  fill_solid(ctx.leds, ctx.numLeds, on_ ? ctx.color : CRGB::Black);
}
