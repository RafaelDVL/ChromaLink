#include "effects/CometEffect.h"

namespace {
constexpr uint8_t kBaseLevel = 153;
constexpr uint8_t kHighlightLevel = 255;

void render(EffectContext& ctx, uint16_t position) {
  fill_solid(ctx.leds, ctx.numLeds, ctx.color);
  nscale8(ctx.leds, ctx.numLeds, kBaseLevel);

  ctx.leds[position] = ctx.color;
  ctx.leds[position].nscale8_video(kHighlightLevel);
}
}  // namespace

void CometEffect::reset(EffectContext& ctx) {
  position_ = 0;
  render(ctx, position_);
}

void CometEffect::update(EffectContext& ctx) {
  render(ctx, position_);

  if (ctx.reversed) {
    position_ = (position_ == 0) ? ctx.numLeds - 1 : position_ - 1;
  } else {
    position_ = (position_ + 1) % ctx.numLeds;
  }
}
