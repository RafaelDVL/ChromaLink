#include "effects/BreathingEffect.h"

namespace {
constexpr uint8_t kMinLevel = 40;
constexpr uint8_t kPhaseStep = 2;
}  // namespace

void BreathingEffect::reset(EffectContext& ctx) {
  phase_ = 0;
  fill_solid(ctx.leds, ctx.numLeds, ctx.color);
}

void BreathingEffect::update(EffectContext& ctx) {
  phase_ += kPhaseStep;

  uint8_t level = scale8(sin8(phase_), 255 - kMinLevel) + kMinLevel;
  CRGB c = ctx.color;
  c.nscale8_video(level);
  fill_solid(ctx.leds, ctx.numLeds, c);
}
