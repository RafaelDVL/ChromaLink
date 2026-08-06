#include "state/Persistence.h"

#include <Arduino.h>

namespace {
constexpr const char* kNamespace = "ledcfg";
constexpr uint32_t kCommitDelayMs = 2000;
}  // namespace

Persistence g_persistence;

void Persistence::begin() { prefs_.begin(kNamespace, /*readOnly=*/false); }

void Persistence::load(RuntimeState& state) {
  state.effectIndex = prefs_.getUChar("effect", state.effectIndex);
  state.color.r = prefs_.getUChar("colorR", state.color.r);
  state.color.g = prefs_.getUChar("colorG", state.color.g);
  state.color.b = prefs_.getUChar("colorB", state.color.b);
  state.brightness = prefs_.getUChar("brightness", state.brightness);
  state.speed = prefs_.getUChar("speed", state.speed);
  state.reversed = prefs_.getBool("reversed", state.reversed);
}

void Persistence::markDirty() {
  dirty_ = true;
  dirtySinceMs_ = millis();
}

void Persistence::tick() {
  if (dirty_ && millis() - dirtySinceMs_ >= kCommitDelayMs) {
    commit();
  }
}

void Persistence::commit() {
  prefs_.putUChar("effect", g_state.effectIndex);
  prefs_.putUChar("colorR", g_state.color.r);
  prefs_.putUChar("colorG", g_state.color.g);
  prefs_.putUChar("colorB", g_state.color.b);
  prefs_.putUChar("brightness", g_state.brightness);
  prefs_.putUChar("speed", g_state.speed);
  prefs_.putBool("reversed", g_state.reversed);
  dirty_ = false;
}
