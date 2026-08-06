#include "effects/RainbowCycleEffect.h"

namespace {
constexpr uint8_t kDeltaHue = 12;
}

void RainbowCycleEffect::reset(EffectContext& ctx) {
  startHue_ = 0;
  fill_rainbow(ctx.leds, ctx.numLeds, startHue_, kDeltaHue);
}

void RainbowCycleEffect::update(EffectContext& ctx) {
  startHue_ += ctx.reversed ? -1 : 1;
  fill_rainbow(ctx.leds, ctx.numLeds, startHue_, kDeltaHue);
}
