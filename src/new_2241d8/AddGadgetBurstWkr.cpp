// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "so.h"
#include "oxa.h"
#include "xf.h"
#include "wkr.h"
#include "lsg.h"
#include "ps2inline.h"
#include "vu0inline.h"

struct LINEHIT { u8 unknown_0x0[0x4]; LO *plo; };
union VU_SCALE { QW q; VECTOR v; };
struct GRANGE { f32 gMin, gMax; };
extern "C" {
LINEHIT *PsoHitTestLineObjects__FiP6VECTORT1iPP2SOP3LSG(int, QW, QW, int, SO **, LSG *);
LO *PaloFindWkrAbsorber(LO *, int);
QW VelocityXfAtPos(XF *, int, QW);
QW DvFromImpulse(SO *, QW);
QW DwFromImpulseAtPos(SO *, QW, QW);
extern f32 D_002C4320[4];
extern f32 D_002C4330;
extern f32 D_002C4334;
extern GRANGE g_2bbb60;
}

static inline float EvaluateQuadratic(const float *coefficients, float x)
{
    return coefficients[0] + x * (coefficients[1] + x * coefficients[2]);
}

static inline float Limit(float g, float gMin, float gMax)
{
    if (g < gMin)
        return gMin;
    if (gMax < g)
        return gMax;
    return g;
}

void AddGadgetBurstWkr(SO *psoSource, int grftak, int damage, QW posStart, QW posEnd, int cpso, SO **apso, int cwkrMax, int *pcwkr, WKR *awkr)
{
    LSG lsg;
    LINEHIT *phit = PsoHitTestLineObjects__FiP6VECTORT1iPP2SOP3LSG(0, posStart, posEnd, cpso, apso, &lsg);
    if (!phit)
        return;
    QW dpos = VectorSub(posEnd, posStart);
    QW normal = ScaleByReciprocalX(dpos, SqrtX(SquaredLength(dpos)));
    SO *pso = (SO *)PaloFindWkrAbsorber(phit->plo, grftak);
    if (!pso)
        return;
    SO *psoRoot = pso->poxa->owner;
    int iwkr;
    for (iwkr = 0; iwkr < *pcwkr; iwkr++) {
        if (awkr[iwkr].ploTarget == pso)
            break;
    }
    if (iwkr >= *pcwkr && *pcwkr < cwkrMax) {
        WKR *pwkr = &awkr[(*pcwkr)++];
        memset(pwkr, 0, sizeof(WKR));
        pwkr->psoSource = psoSource;
        pwkr->ploTarget = pso;
        pwkr->grftak = grftak;
        pwkr->damage = damage;
        pwkr->pos = lsg.apos[0];
        pwkr->vel = VectorScaleX(normal, VectorHolderFromValue(D_002C4334).m_q);
    }
    if (!psoRoot->pphys)
        return;
    float sAlong = LaneXMoved(DotProduct(VelocityXfAtPos(psoRoot->pxfRoot, 0, lsg.apos[0]), normal));
    float gScale = Limit(EvaluateQuadratic(D_002C4320, sAlong / D_002C4334), g_2bbb60.gMin, g_2bbb60.gMax);
    float uFactor = 0.0f;
    if (0.0f < gScale) {
        QW impulse = VectorScaleX(normal, VectorHolderFromFloat(gScale * D_002C4330).m_q);
        QW dv = DvFromImpulse(psoRoot, impulse);
        QW dw = DwFromImpulseAtPos(psoRoot, lsg.apos[0], impulse);
        QW dposHit = VectorSub(lsg.apos[0], *(QW *)&psoRoot->pxfAngular->matWorld.row[3]);
        float sRate = LaneX(DotProduct(VectorAdd(dv, CrossProduct(dw, dposHit)), normal));
        if (0.0f < sRate) {
            uFactor = Limit((D_002C4334 - sAlong) / sRate, 0.0f, 1.0f);
            QW velNew = ScaleAddXScaleFirst(psoRoot->GetVelocityVec(), dv, VectorHolderMoveFloat(uFactor).m_q);
            QW angNew = ScaleAddXScaleFirst(psoRoot->Slot34(), dw, VectorHolderMoveFloat(uFactor).m_q);
            psoRoot->Slot35(velNew);
            psoRoot->Slot36(angNew);
        }
    }
}
