// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "jtzap.h"
#include "clock.h"
#include "lm.h"
#include "clq.h"

struct SMP;
// the zap code reads and writes SO's word at 0xD0 as a float alpha (so.h has it as the low half of a 64-bit flag word)
struct JTALPHA { u8 unknown_0x0[0xD0]; float alpha; };
extern "C" {
extern LM g_2bbb60;
extern const CLQ D_002BFAA0; /* the alpha over the fade */
extern const CLQ D_002BFAB0; /* the alpha over the pulse */
extern SMP D_002BFAC0;
float cosf(float);
float atan2f(float, float);
struct SO;
void MarkSoOxaDirty(SO *pso);
struct STEP;
void SetStepRadTarget(STEP *pstep, float rad);
struct JT;
int FJtStuck(JT *pjt, float *ptStuck, float tState);
void ZapContinue(JTZAP *);
}
float RadSmooth(float, float, float, SMP *, float *);

static const float PI = 3.1415927f;
static const float PULSE_RATE = 10.0f;    /* radians per second */
static const float DT_LAND_MIN = 0.25f;   /* a surface ends the knockback only after this long */

static inline float GLimitLm(LM *plm, float g)
{
    float lo = plm->gMin;
    float hi = plm->gMax;
    if (g < lo)
        return lo;
    if (hi < g)
        return hi;
    return g;
}

/* fades and pulses the player's alpha while a flash is on */
static inline void UpdateZapFlash(JTZAP *pzap)
{
    float uFade;
    if (pzap->state == -1) {
        float dtElapsed = g_2dded0.t - pzap->tFlash;
        float dtFlash = pzap->dtFlash;
        if (dtFlash < dtElapsed) {
            pzap->flash = -1;
            ((JTALPHA *)pzap->pjt)->alpha = 0.0f;
            MarkSoOxaDirty(pzap->pjt);
            return;
        }
        uFade = dtElapsed / dtFlash;
    } else {
        uFade = 0.0f;
    }
    float cosine = cosf((g_2dded0.t - pzap->tPulseStart) * PULSE_RATE);
    float alpha = GLimitLm(&g_2bbb60, D_002BFAA0.g0 + uFade * (D_002BFAA0.g1 + uFade * D_002BFAA0.g2));
    float pulse = GLimitLm(&g_2bbb60, D_002BFAB0.g0 + cosine * (D_002BFAB0.g1 + cosine * D_002BFAB0.g2));
    ((JTALPHA *)pzap->pjt)->alpha = alpha * pulse;
}

extern "C" void UpdateZapPost(JTZAP *pzap)
{
    if (pzap->flash != -1)
        UpdateZapFlash(pzap);
    if (pzap->state == -1)
        return;
    if (pzap->state != 7)
        return;
    JT *pjt = pzap->pjt;
    QW velocity = pjt->GetVelocityVec();
    float *pvelocity = (float *)&velocity;
    float radHeading = atan2f(pvelocity[1], pvelocity[0]);
    float radTarget = RadSmooth(pzap->pjt->radHeading, radHeading + PI, g_2dded0.dt, &D_002BFAC0, 0);
    SetStepRadTarget(pzap->pjt, radTarget);
    if (DT_LAND_MIN < g_2dded0.t - pzap->tState) {
        if (pzap->pjt->psoSurface != 0) {
            ZapContinue(pzap);
            return;
        }
    }
    if (FJtStuck(pzap->pjt, 0, pzap->tState) != 0)
        ZapContinue(pzap);
}
