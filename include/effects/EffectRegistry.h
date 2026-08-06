#pragma once

#include "effects/Effect.h"

extern Effect* const kEffects[];
extern const uint8_t kEffectCount;

// Returns the effect at index, clamped into [0, kEffectCount).
Effect* getEffect(uint8_t index);

// Returns the index of the effect with this name, or -1 if not found.
int findEffectIndexByName(const char* name);
