#include "sly2.h"
#include "clock.h"
#include "hitfx.h"
// steer-ok: GMin keeps the constant as the first operand of the min, so its result shares the constant's register (matching.md "Register allocation"); same form as GMax in src/cm/RecalcCmFrustrum__FP2CM.cpp
#ifdef __mips__
static inline float GMin(float a, float b) { return a <? b; }
#else
static inline float GMin(float a, float b) { return a < b ? a : b; } /* host: GCC 2.95 has no <? on clang */
#endif
extern "C" {
extern float g_2bdce0;
extern float g_2bdcf0[3];
float HitFx_GIntensity(HITFX *phitfx)
{
    HITFXDEF *pdef = phitfx->pdef;
    float duration = pdef->duration;
    if (duration > 0.0f) {
        float dtMax = g_2bdce0;
        float dtFade = dtMax < duration ? dtMax : duration;
        float dtElapsed = g_2dded0.t - phitfx->tStart;
        float u = GMin(1.0f, dtElapsed / dtFade);
        return pdef->strength * (g_2bdcf0[0] + u * (g_2bdcf0[1] + u * g_2bdcf0[2]));
    }
    return pdef->strength;
}
}
