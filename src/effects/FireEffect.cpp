#include "effects/FireEffect.h"

namespace {
constexpr uint8_t kCooling = 55;
constexpr uint8_t kSparking = 120;
}  // namespace

void FireEffect::reset(EffectContext& ctx) {
  (void)ctx;
  memset(heat_, 0, sizeof(heat_));
}

void FireEffect::update(EffectContext& ctx) {
  uint16_t numLeds = ctx.numLeds;

  for (uint16_t i = 0; i < numLeds; i++) {
    heat_[i] = qsub8(heat_[i], random8(0, ((kCooling * 10) / numLeds) + 2));
  }

  for (uint16_t k = numLeds - 1; k >= 2; k--) {
    heat_[k] = (heat_[k - 1] + heat_[k - 2] + heat_[k - 2]) / 3;
  }

  if (random8() < kSparking) {
    uint8_t y = random8(7);
    if (y < numLeds) {
      heat_[y] = qadd8(heat_[y], random8(160, 255));
    }
  }

  for (uint16_t j = 0; j < numLeds; j++) {
    uint16_t idx = ctx.reversed ? (numLeds - 1 - j) : j;
    ctx.leds[idx] = HeatColor(heat_[j]);
  }
}
