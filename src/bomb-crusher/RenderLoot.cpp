// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "clock.h"
#include "loot.h"
#include "rows3.h"
#include "clq.h"
/* the scale, the matrix handed to ApplyLoWorldMatrix and the one LoadMatrixFromPosRotScale builds */
struct LOOTRENDERFRAME {
    QW scale;
    MATRIX4 matRender;
    MATRIX4 matBuilt;
};
extern "C" LM g_2bbb60;
extern const CLQ RO_002A4B30;
struct SO;
extern "C" void RenderSoSelf(SO *pso);
struct LO;
extern "C" void ApplyLoWorldMatrix(LO *lo, MATRIX4 *world, float uAlpha, float uAlphaOther);
extern "C" MATRIX4 *LoadMatrixFromPosRotScale(MATRIX4 *out, QW pos, QW *rot, float *scale);
struct LO;
extern "C" s128 PosLoWorld(LO *plo);
extern "C" MATRIX4 *PmatLoWorld(LO *plo);
static inline float GEvaluateClq(const CLQ *pclq, float g)
{
    return pclq->g0 + g * (pclq->g1 + g * pclq->g2);
}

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
/* Draws a loot: while Jt holds it, with a scale that goes from 1 to scaleHeld over dtBlend; not at all while an effect flies it. */
extern "C" void RenderLoot(LOOT *ploot)
{
    LOOTRENDERFRAME frame;
    switch (ploot->state) {
    case LOOTS_HELD: {
        float dtBlend = ploot->dtBlend;
        float elapsed = g_2dded0.t - ploot->tState;
        if (dtBlend <= elapsed) {
            frame.scale = ploot->scaleHeld;
        } else {
            float u = elapsed / dtBlend;
            float gBlend = GLimitLm(&g_2bbb60, GEvaluateClq(&RO_002A4B30, u));
            for (int iaxis = 0; iaxis < 3; iaxis++)
                ((float *)&frame.scale)[iaxis] = (1.0f - gBlend) + gBlend * ((float *)&ploot->scaleHeld)[iaxis];
        }
        LoadMatrixFromPosRotScale(&frame.matBuilt, PosLoWorld(ploot), PmatLoWorld(ploot)->row, (float *)&frame.scale);
        frame.matRender = frame.matBuilt;
        ApplyLoWorldMatrix(ploot, &frame.matRender, 1.0f, 1.0f);
        break;
    }
    case LOOTS_CARRIED:
    case LOOTS_DROPPED:
        RenderSoSelf(ploot);
        break;
    case LOOTS_TO_JT:
    case LOOTS_TO_GUARD:
        break;
    }
}
