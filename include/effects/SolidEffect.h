#pragma once

#include "effects/Effect.h"

class SolidEffect : public Effect {
 public:
  const char* name() const override { return "solid"; }
  void update(EffectContext& ctx) override;
};
