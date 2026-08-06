#pragma once

#include "effects/Effect.h"

// Whole strip lit as a single color, hue rotating through the color wheel.
class RainbowEffect : public Effect {
 public:
  const char* name() const override { return "rainbow"; }
  bool supportsDirection() const override { return true; }
  void reset(EffectContext& ctx) override;
  void update(EffectContext& ctx) override;

 private:
  uint8_t hue_ = 0;
};
