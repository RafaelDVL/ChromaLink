#include "effects/SolidEffect.h"

void SolidEffect::update(EffectContext& ctx) { fill_solid(ctx.leds, ctx.numLeds, ctx.color); }
