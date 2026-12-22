// SPDX-License-Identifier: GPL-3.0-or-later
#include "clock.h"
#include "ps2inline.h"
#include "step.h"
#include "vu0inline.h"
#include "xp.h"

struct SMP;

extern "C" {
extern SMP D_002C3C98;
extern SMP D_002C3CA8;
void func_001F4FC0(SO *pso, XP *pxp, int ixpd);
float GSmooth__FfffP3SMPPf(float g, float gTarget, float dt, SMP *psmp, float *pdg);

void AdjustStepXpVelocity(STEP *pstep, XP *pxp, int ixpd)
{
    func_001F4FC0(pstep, pxp, ixpd);
    if (pxp->kind == 0xE) {
        float svCompress;
        float svExpand;
        float sv = LaneX(DotProduct(VectorSub(pxp->axpd[0].vel, pxp->axpd[1].vel), pxp->normal));
        GSmooth__FfffP3SMPPf(pxp->gScale, pstep->zHullLowest, g_2dded0.dt, &D_002C3C98, &svCompress);
        GSmooth__FfffP3SMPPf(pxp->gScale, 0.0f, g_2dded0.dt, &D_002C3CA8, &svExpand);
        sv = sv > svCompress ? sv : svCompress;
        if (sv < svExpand) {
            float dsvMax = g_2dded0.dt * 9000.0f;
            float dsvWanted = svExpand - sv;
            sv += dsvWanted < dsvMax ? dsvWanted : dsvMax;
        } else {
            float dsvMin = g_2dded0.dt * -4500.0f;
            float dsvWanted = svExpand - sv;
            sv += dsvWanted > dsvMin ? dsvWanted : dsvMin;
        }
        XPD *pxpd = &pxp->axpd[ixpd];
        /* retail reads the rows through the address of matHeading, kept in a register */
        const QW *prow = pstep->matHeading.row;
        QW normal = pxp->normal;
        QW velGoal = TransformVector(pstep->velGoal, prow[0], prow[1], prow[2]);
        QW velTangent = VectorSub(velGoal, VectorScaleX(normal, DotProduct(velGoal, normal)));
        QW scaleNormal = VectorHolderFromFloat(-sv).m_q;
        QW scaleTangent = VectorHolderFromValue(pstep->uTarget).m_q;
        pxpd->vel = ScaleAddTwoX(pxpd->vel, normal, scaleNormal, velTangent, scaleTangent);
        pxp->gScale += pstep->zHullLowest - pstep->vecLocal.z;
    }
}
}
