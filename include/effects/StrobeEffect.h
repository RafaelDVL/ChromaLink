#pragma once

#include "effects/Effect.h"

// Flashes the base color on and off.
class StrobeEffect : public Effect {
 public:
  const char* name() const override { return "strobe"; }
  void reset(EffectContext& ctx) override;
  void update(EffectContext& ctx) override;

 private:
  uint8_t tick_ = 0;
  bool on_ = false;
};
