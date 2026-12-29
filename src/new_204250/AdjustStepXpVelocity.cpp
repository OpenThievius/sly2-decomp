// SPDX-License-Identifier: GPL-3.0-or-later
#include "clock.h"
#include "ps2inline.h"
#include "step.h"
#include "vu0inline.h"
#include "xp.h"

struct SMP;

/* the most the ground contact changes the speed along its normal, away from the ground and into it */
#define STEP_GROUND_PUSH_ACCELERATION 9000.0f
#define STEP_GROUND_PULL_ACCELERATION -4500.0f

extern "C" {
extern SMP g_smpStepHullCompress;
extern SMP g_smpStepHullExpand;
struct SO;
void func_001F4FC0(struct SO *pso, struct XP *pxp, int ixpd);
float GSmooth__FfffP3SMPPf(float g, float gTarget, float dt, SMP *psmp, float *pdg);

void AdjustStepXpVelocity(STEP *pstep, XP *pxp, int ixpd)
{
    func_001F4FC0(pstep, pxp, ixpd);
    if (pxp->kind == 0xE) {
        float svCompress;
        float svExpand;
        float svNormal = LaneX(DotProduct(VectorSub(pxp->axpd[0].vel, pxp->axpd[1].vel), pxp->normal));
        GSmooth__FfffP3SMPPf(pxp->gScale, pstep->zHullLowest, g_2dded0.dt, &g_smpStepHullCompress, &svCompress);
        GSmooth__FfffP3SMPPf(pxp->gScale, 0.0f, g_2dded0.dt, &g_smpStepHullExpand, &svExpand);
        svNormal = svNormal > svCompress ? svNormal : svCompress;
        if (svNormal < svExpand) {
            float dsvMax = g_2dded0.dt * STEP_GROUND_PUSH_ACCELERATION;
            float dsvWanted = svExpand - svNormal;
            svNormal += dsvWanted < dsvMax ? dsvWanted : dsvMax;
        } else {
            float dsvMin = g_2dded0.dt * STEP_GROUND_PULL_ACCELERATION;
            float dsvWanted = svExpand - svNormal;
            svNormal += dsvWanted > dsvMin ? dsvWanted : dsvMin;
        }
        XPD *pxpd = &pxp->axpd[ixpd];
        const QW *prow = pstep->matHeading.row;
        QW normal = pxp->normal;
        QW velGoal = TransformVector(pstep->velGoal, prow[0], prow[1], prow[2]);
        QW velTangent = VectorSub(velGoal, VectorScaleX(normal, DotProduct(velGoal, normal)));
        QW scaleNormal = VectorHolderFromFloat(-svNormal).m_q;
        QW scaleTangent = VectorHolderFromValue(pstep->uTarget).m_q;
        pxpd->vel = ScaleAddTwoX(pxpd->vel, normal, scaleNormal, velTangent, scaleTangent);
        pxp->gScale += pstep->zHullLowest - pstep->vecLocal.z;
    }
}
}
