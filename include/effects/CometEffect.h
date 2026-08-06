#pragma once

#include "effects/Effect.h"

// Dim base color across the strip with one brighter LED chasing around it.
// Migrated from the original single-effect main.cpp.
class CometEffect : public Effect {
 public:
  const char* name() const override { return "comet"; }
  bool supportsDirection() const override { return true; }
  void reset(EffectContext& ctx) override;
  void update(EffectContext& ctx) override;

 private:
  uint16_t position_ = 0;
};
