#include <Arduino.h>
#include <FastLED.h>

#include "config.h"
#include "effects/EffectRegistry.h"
#include "state/Persistence.h"
#include "state/RuntimeState.h"
#include "web/ApiServer.h"
#include "wifi/WifiSetup.h"

namespace {
CRGB leds[config::kLedCount];
EffectContext ctx;
uint32_t lastFrameMs = 0;
uint8_t lastEffectIndex = 255;  // sentinel, out of range, forces reset on first call

int frameIntervalFor(uint8_t speed) {
  return map(speed, 0, 255, config::kMaxFrameIntervalMs, config::kMinFrameIntervalMs);
}

// Resets the active effect's scratch state whenever effectIndex changes.
void applyEffectIfChanged() {
  if (g_state.effectIndex == lastEffectIndex) {
    return;
  }

  lastEffectIndex = g_state.effectIndex;
  getEffect(lastEffectIndex)->reset(ctx);
  Serial.printf("Effect -> %u (%s)\n", lastEffectIndex, getEffect(lastEffectIndex)->name());
}
}  // namespace

void setup() {
  Serial.begin(115200);
  delay(250);

  FastLED.addLeds<WS2812B, config::kLedPin, config::kColorOrder>(leds, config::kLedCount);
  FastLED.clear(true);

  g_persistence.begin();
  g_persistence.load(g_state);
  FastLED.setBrightness(g_state.brightness);

  ctx.leds = leds;
  ctx.numLeds = config::kLedCount;
  ctx.color = g_state.color;
  ctx.speed = g_state.speed;
  ctx.reversed = g_state.reversed;
  ctx.nowMs = millis();
  ctx.frame = 0;

  applyEffectIfChanged();
  FastLED.show();

  startWifiAccessPoint();
  g_apiServer.begin();

  Serial.println("ARGB controller ready");
}

void loop() {
  g_apiServer.handleClient();
  g_persistence.tick();
  applyEffectIfChanged();

  uint32_t now = millis();
  uint16_t interval = frameIntervalFor(g_state.speed);

  if (now - lastFrameMs >= interval) {
    lastFrameMs = now;

    ctx.color = g_state.color;
    ctx.speed = g_state.speed;
    ctx.reversed = g_state.reversed;
    ctx.nowMs = now;
    ctx.frame++;

    FastLED.setBrightness(g_state.brightness);
    getEffect(g_state.effectIndex)->update(ctx);
    FastLED.show();
  }
}
