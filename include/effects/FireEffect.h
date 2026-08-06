#pragma once

#include "config.h"
#include "effects/Effect.h"

// Fire2012-style flame simulation (classic FastLED heat-map algorithm).
class FireEffect : public Effect {
 public:
  const char* name() const override { return "fire"; }
  bool supportsDirection() const override { return true; }
  void reset(EffectContext& ctx) override;
  void update(EffectContext& ctx) override;

 private:
  uint8_t heat_[config::kLedCount] = {0};
};
