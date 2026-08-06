#pragma once

#include <Arduino.h>
#include <FastLED.h>

#include "config.h"

struct RuntimeState {
  uint8_t effectIndex = config::kDefaultEffectIndex;
  CRGB color = config::kDefaultColor;
  uint8_t brightness = config::kDefaultBrightness;
  uint8_t speed = config::kDefaultSpeed;
  bool reversed = false;
};

extern RuntimeState g_state;
