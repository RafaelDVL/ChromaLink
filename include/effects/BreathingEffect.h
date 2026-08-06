#pragma once

#include "effects/Effect.h"

// The base color pulses smoothly between dim and full brightness.
class BreathingEffect : public Effect {
 public:
  const char* name() const override { return "breathing"; }
  void reset(EffectContext& ctx) override;
  void update(EffectContext& ctx) override;

 private:
  uint8_t phase_ = 0;
};
