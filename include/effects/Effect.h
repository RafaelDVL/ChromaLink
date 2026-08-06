#pragma once

#include <Arduino.h>
#include <FastLED.h>

struct EffectContext {
  CRGB* leds;
  uint16_t numLeds;
  CRGB color;
  uint8_t speed;
  bool reversed;
  uint32_t nowMs;
  uint32_t frame;
};

class Effect {
 public:
  virtual ~Effect() = default;

  virtual const char* name() const = 0;

  // Whether this effect has a meaningful spatial direction that ctx.reversed
  // can flip (e.g. a chase or a wipe). Effects that animate the whole strip
  // in unison (solid, breathing, strobe, sparkle) leave this false.
  virtual bool supportsDirection() const { return false; }

  // Called once when this effect becomes active. Default: clear the strip
  // and any per-effect scratch state.
  virtual void reset(EffectContext& ctx) { fill_solid(ctx.leds, ctx.numLeds, CRGB::Black); }

  // Called every frame to render the effect into ctx.leds.
  virtual void update(EffectContext& ctx) = 0;
};
