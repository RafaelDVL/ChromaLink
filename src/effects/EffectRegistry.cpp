#include "effects/EffectRegistry.h"

#include <string.h>

#include "effects/BreathingEffect.h"
#include "effects/ColorWipeEffect.h"
#include "effects/CometEffect.h"
#include "effects/FireEffect.h"
#include "effects/RainbowCycleEffect.h"
#include "effects/RainbowEffect.h"
#include "effects/SolidEffect.h"
#include "effects/SparkleEffect.h"
#include "effects/StrobeEffect.h"

namespace {
SolidEffect gSolid;
RainbowEffect gRainbow;
RainbowCycleEffect gRainbowCycle;
CometEffect gComet;
BreathingEffect gBreathing;
FireEffect gFire;
SparkleEffect gSparkle;
ColorWipeEffect gColorWipe;
StrobeEffect gStrobe;
}  // namespace

// Index 3 (comet) is config::kDefaultEffectIndex, matching the original
// single-effect behavior of this project.
Effect* const kEffects[] = {
    &gSolid, &gRainbow, &gRainbowCycle, &gComet, &gBreathing, &gFire, &gSparkle, &gColorWipe, &gStrobe,
};

const uint8_t kEffectCount = sizeof(kEffects) / sizeof(kEffects[0]);

Effect* getEffect(uint8_t index) {
  if (index >= kEffectCount) {
    index = 0;
  }
  return kEffects[index];
}

int findEffectIndexByName(const char* name) {
  for (uint8_t i = 0; i < kEffectCount; i++) {
    if (strcmp(kEffects[i]->name(), name) == 0) {
      return i;
    }
  }
  return -1;
}
