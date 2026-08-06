#pragma once

#include "effects/Effect.h"

// Fills the strip one LED at a time with the base color, then wipes it back
// to black the same way, repeating.
class ColorWipeEffect : public Effect {
 public:
  const char* name() const override { return "color_wipe"; }
  bool supportsDirection() const override { return true; }
  void reset(EffectContext& ctx) override;
  void update(EffectContext& ctx) override;

 private:
  uint16_t position_ = 0;
  bool erasing_ = false;
};
