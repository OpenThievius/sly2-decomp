// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "vu0inline.h"
#include "stepguard.h"
#include "guard.h"
#include "goal.h"
#include "goals.h"
#include "lsg.h"
#include "pathzone.h"
/* the act in STEPGUARD::field_0xFC4, of which this function reads only the float at 0x20 as a scale */
struct ACT_17BFF8 {
    u8 unknown_0x0[0x20];
    /* 0x20 */ f32 scale;
};
extern "C" {
struct LO;
s128 PosLoWorld(LO *plo);
void ConvertOffsetToCylindrical(QW, float *, float *, float *);
float RadNormalize__Ff(float);
float GLimitAbs__Fff(float, float);
float GLimitLm__FP2LMf(LM *, float);
int FCheckLm__FP2LMf(LM *, float);
QW ComputePolarOffset(float, float, float);
int ClsgClipEdgeToPathzoneObstacles(PATHZONE *ppathzone, QW pos1, QW pos2, int clsgMax, LSG *alsg);
void FindClosestPointOnSegment(QW, QW, QW, QW *, float *, float *);
}
extern "C" QW GoalAlertStand_PosFindStand(GOAL *pgoal, PATHZONE *ppathzone, QW posTarget, float radHeading)
{
    VECTORQW posResult;
    LM lmTurn;
    LM lmTilt;
    LM lmPick;
    float radYaw, radPitch;
    float radYaw2, radPitch2;
    float dist;
    // Bug: posRef is never set, so the point kept from the clipped segments is the one closest to a leftover value.
    QW posRef;
    QW posBest;

    STEPGUARD *pguard = (STEPGUARD *)pgoal->pstep;
    lmTurn = pguard->lmHorizontalDistance;
    lmTilt = pguard->lm;
    if (pguard->mode == 8 || pguard->mode == 0xD) {
        ACT_17BFF8 *pact = (ACT_17BFF8 *)pguard->field_0xFC4;
        if (pact != 0) {
            float scale = pact->scale;
            lmTurn.gMin *= scale;
            lmTurn.gMax *= scale;
            lmTilt.gMin *= scale;
            lmTilt.gMax *= scale;
        }
    }
    STEPGUARD *pguardNow = (STEPGUARD *)pgoal->pstep;
    ALERT *palert = pguardNow->palert;
    ConvertOffsetToCylindrical(VectorSub(PosLoWorld(pguardNow), posTarget), &radYaw, &radPitch, 0);
    float radAim = radHeading + GLimitAbs__Fff(RadNormalize__Ff(radYaw - radHeading), palert->field_0x14);
    QW dir = ComputePolarOffset(radAim, GLimitLm__FP2LMf(&lmTurn, radPitch), 0.0f);
    if (FSnapPosToPathzone(ppathzone, VectorAdd(posTarget, dir), &posResult.q) != 0) {
        ConvertOffsetToCylindrical(VectorSub(posResult.q, posTarget), &radYaw2, &radPitch2, 0);
        if (__builtin_fabsf(RadNormalize__Ff(radYaw2 - radHeading)) < palert->radCone && FCheckLm__FP2LMf(&lmTilt, radPitch2))
            return posResult.q;
    }
    for (int phase = 0; phase < 3; phase++) {
        int count;
        float radSpread;
        switch (phase) {
        case 0:
            lmPick = lmTurn;
            count = 10;
            radSpread = palert->field_0x14;
            break;
        case 1:
            lmPick = lmTilt;
            count = 10;
            radSpread = palert->radCone;
            break;
        case 2:
            count = 15;
            lmPick.gMin = 0.0f;
            lmPick.gMax = lmTilt.gMax;
            radSpread = 3.1415927f;
            break;
        }
        if (palert->field_0x10 == -1)
            radSpread = 3.1415927f;
        float distBest = 3.4028235e38f;
        for (int index = 0; index < count; index++) {
            QW dirProbe = ComputePolarOffset(radHeading + ((float)index / ((float)(count - 1) * 0.5f) + -1.0f) * radSpread, 1.0f, 0.0f);
            VectorHolder scaleMin = VectorHolderFromMemory(lmPick.gMin);
            VectorHolder scaleMax = VectorHolderFromMemory(lmPick.gMax);
            LSG alsg[8];
            int clsg = ClsgClipEdgeToPathzoneObstacles(ppathzone, ScaleAddX(posTarget, dirProbe, scaleMin.m_q),
                                                      ScaleAddX(posTarget, dirProbe, scaleMax.m_q), 8, alsg);
            for (int ilsg = 0; ilsg < clsg; ilsg++) {
                LSG *plsg = &alsg[ilsg];
                VECTORQW posClosest;
                FindClosestPointOnSegment(posRef, plsg->apos[0], plsg->apos[1], &posClosest.q, 0, &dist);
                if (dist < distBest) {
                    posBest = posClosest.q;
                    distBest = dist;
                }
            }
        }
        if (distBest != 3.4028235e38f)
            return posBest;
    }
    if (FSnapPosToPathzone(ppathzone, posTarget, &posResult.q))
        return posResult.q;
    return posTarget;
}
