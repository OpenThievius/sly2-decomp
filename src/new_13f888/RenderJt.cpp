// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "sly.h"
#include "smp.h"
#include "clock.h"

extern "C" {
extern unsigned int g_2ddf54;
extern const float D_FLT_002BD268;
extern const float D_FLT_002BD26C;
extern SMP g_smpJtFadeScale;
extern SLY *g_2e1e40;
struct SO;
void RefreshSoRenderOptions(SO *pso);
float GSmooth__FfffP3SMPPf(float, float, float, SMP *, float *);
struct GLOBSETEXT;
void RenderGlobset(GLOBSETEXT *pglobset, MATRIX4 *pmatDraw, float uAlpha, float uAlphaOther, RO *pro);
}

extern "C" void RenderJt(JT *pjt)
{
    if ((pjt->grfoBytes.grfzon & g_2ddf54) == 0) return;
    RefreshSoRenderOptions(pjt);
    if (pjt->binocState == 1 && pjt->binocPhase != 2) return;
    float uGoal;
    float uGoalOther;
    if (pjt->attachKind == 2) {
        uGoal = D_FLT_002BD268;
        uGoalOther = D_FLT_002BD26C;
    } else {
        uGoal = uGoalOther = 1.0f;
    }
    pjt->uFadeScale = GSmooth__FfffP3SMPPf(pjt->uFadeScale, uGoal, g_2dded0.dt, &g_smpJtFadeScale, 0);
    pjt->uFadeScaleOther = GSmooth__FfffP3SMPPf(pjt->uFadeScaleOther, uGoalOther, g_2dded0.dt, &g_smpJtFadeScale, 0);
    if (pjt == g_2e1e40) {
        ((SO *)g_2e1e40->apartHide[0])->uFade = pjt->uFadeScale;
        ((SO *)g_2e1e40->apartHide[1])->uFade = pjt->uFadeScale;
    }
    RenderGlobset((GLOBSETEXT *)&pjt->globset, 0, pjt->uFade * pjt->uFadeScale, pjt->uFade * pjt->uFadeScaleOther, pjt->field_0x134);
}
