#pragma once

#include <ArduinoJson.h>
#include <FastLED.h>

#include "state/RuntimeState.h"

// Shared (de)serialization between RuntimeState/effects and the wire JSON
// shapes used by ApiServer. Parse functions validate ranges and return
// false (leaving outputs untouched) on anything malformed.
namespace json_helpers {

void writeEffects(JsonDocument& doc);
void writeEffect(JsonDocument& doc, uint8_t index);
void writeColor(JsonDocument& doc, const CRGB& color);
void writeState(JsonDocument& doc, const RuntimeState& state);

bool parseEffectSelector(JsonDocument& doc, uint8_t& outIndex);
bool parseColor(JsonDocument& doc, CRGB& outColor);
bool parseByteField(JsonDocument& doc, const char* key, uint8_t& outValue);
bool parseBoolField(JsonDocument& doc, const char* key, bool& outValue);

}  // namespace json_helpers
