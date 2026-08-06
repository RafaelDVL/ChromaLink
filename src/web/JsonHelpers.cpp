#include "web/JsonHelpers.h"

#include "effects/EffectRegistry.h"

namespace json_helpers {

void writeEffects(JsonDocument& doc) {
  JsonArray arr = doc["effects"].to<JsonArray>();
  for (uint8_t i = 0; i < kEffectCount; i++) {
    JsonObject o = arr.add<JsonObject>();
    o["index"] = i;
    o["name"] = getEffect(i)->name();
    o["directional"] = getEffect(i)->supportsDirection();
  }
}

void writeEffect(JsonDocument& doc, uint8_t index) {
  doc["index"] = index;
  doc["name"] = getEffect(index)->name();
  doc["directional"] = getEffect(index)->supportsDirection();
}

void writeColor(JsonDocument& doc, const CRGB& color) {
  doc["r"] = color.r;
  doc["g"] = color.g;
  doc["b"] = color.b;
}

void writeState(JsonDocument& doc, const RuntimeState& state) {
  JsonObject effect = doc["effect"].to<JsonObject>();
  effect["index"] = state.effectIndex;
  effect["name"] = getEffect(state.effectIndex)->name();
  effect["directional"] = getEffect(state.effectIndex)->supportsDirection();

  JsonObject color = doc["color"].to<JsonObject>();
  color["r"] = state.color.r;
  color["g"] = state.color.g;
  color["b"] = state.color.b;

  doc["brightness"] = state.brightness;
  doc["speed"] = state.speed;
  doc["reversed"] = state.reversed;
}

bool parseEffectSelector(JsonDocument& doc, uint8_t& outIndex) {
  if (!doc["index"].isNull()) {
    int idx = doc["index"] | -1;
    if (idx < 0 || idx >= kEffectCount) {
      return false;
    }
    outIndex = static_cast<uint8_t>(idx);
    return true;
  }

  if (!doc["name"].isNull()) {
    const char* name = doc["name"] | "";
    int idx = findEffectIndexByName(name);
    if (idx < 0) {
      return false;
    }
    outIndex = static_cast<uint8_t>(idx);
    return true;
  }

  return false;
}

bool parseColor(JsonDocument& doc, CRGB& outColor) {
  if (doc["r"].isNull() || doc["g"].isNull() || doc["b"].isNull()) {
    return false;
  }

  int r = doc["r"] | -1;
  int g = doc["g"] | -1;
  int b = doc["b"] | -1;
  if (r < 0 || r > 255 || g < 0 || g > 255 || b < 0 || b > 255) {
    return false;
  }

  outColor = CRGB(r, g, b);
  return true;
}

bool parseByteField(JsonDocument& doc, const char* key, uint8_t& outValue) {
  if (doc[key].isNull()) {
    return false;
  }

  int v = doc[key] | -1;
  if (v < 0 || v > 255) {
    return false;
  }

  outValue = static_cast<uint8_t>(v);
  return true;
}

bool parseBoolField(JsonDocument& doc, const char* key, bool& outValue) {
  if (doc[key].isNull()) {
    return false;
  }

  outValue = doc[key].as<bool>();
  return true;
}

}  // namespace json_helpers
