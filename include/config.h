#pragma once

#include <Arduino.h>
#include <FastLED.h>

namespace config {

constexpr uint8_t kLedPin = 18;
constexpr uint16_t kLedCount = 20;
constexpr EOrder kColorOrder = GRB;

constexpr uint8_t kDefaultBrightness = 96;
constexpr uint8_t kDefaultSpeed = 128;
constexpr uint8_t kDefaultEffectIndex = 3;  // comet, matches the original behavior
const CRGB kDefaultColor = CRGB(255, 85, 0);

// speed (0-255) maps to a frame interval between these bounds
constexpr uint16_t kMinFrameIntervalMs = 8;
constexpr uint16_t kMaxFrameIntervalMs = 120;

}  // namespace config
