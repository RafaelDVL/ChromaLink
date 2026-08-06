#pragma once

#include "effects/Effect.h"

// Random pixels of the base color flash and fade out (twinkle).
class SparkleEffect : public Effect {
 public:
  const char* name() const override { return "sparkle"; }
  void update(EffectContext& ctx) override;
};
