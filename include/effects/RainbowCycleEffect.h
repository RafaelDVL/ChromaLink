#pragma once

#include "effects/Effect.h"

// Full rainbow gradient spread across the strip, gradient shifts over time.
class RainbowCycleEffect : public Effect {
 public:
  const char* name() const override { return "rainbow_cycle"; }
  bool supportsDirection() const override { return true; }
  void reset(EffectContext& ctx) override;
  void update(EffectContext& ctx) override;

 private:
  uint8_t startHue_ = 0;
};
