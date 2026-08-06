#include "effects/SparkleEffect.h"

namespace {
constexpr uint8_t kFadeAmount = 20;
constexpr uint8_t kSpawnChance = 80;
}  // namespace

void SparkleEffect::update(EffectContext& ctx) {
  fadeToBlackBy(ctx.leds, ctx.numLeds, kFadeAmount);

  if (random8() < kSpawnChance) {
    ctx.leds[random16(ctx.numLeds)] = ctx.color;
  }
}
