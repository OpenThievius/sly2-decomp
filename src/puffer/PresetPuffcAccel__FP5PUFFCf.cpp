// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "stepguard.h"
#include "goals.h"
#include "asega.h"
#include "ps2inline.h"
#include "vu0inline.h"

extern "C" {
struct LO;
s128 PosLoWorld(LO *plo);
float SWrapCrv(void *pcrv, float s);
void FindCrvClosestPointFromS(void *pcrv, QW pos, float s, QW *, void *, VECTORQW *pdir, float *, float *ps);
int GoalB8_FAtTarget(GOALB8 *);
void GoalCrvRun_SetState(GOALB8 *, int);
float atan2f(float, float);
struct GUARDHEADING;
void SetGuardHeadingRad(struct GUARDHEADING *pheading, f32 radTarget);
void SetAsegaSpeed(ASEGA *, float);
extern float D_FLT_002BE74C; /* how far ahead along the curve the search starts */
}

/* v times a float, every lane */
static inline QW ScaleVector(QW v, float scale)
{
    return VectorScaleX(v, VectorHolderFromFloat(scale).m_q);
}

extern "C" void PresetPuffcAccel__FP5PUFFCf(GOALB8 *pgoal)
{
    Goal_Update(pgoal);
    int state;
    do {
        state = pgoal->state;
        if (state == 0) {
            void *pcrv = GOAL_GUARD(pgoal)->ptargetPath;
            float s = GOAL_GUARD(pgoal)->sPath;
            GOAL_GUARD(pgoal)->nPath = s < pgoal->sTarget;
            QW pos = PosLoWorld(pgoal->pstep);
            VECTORQW dir;
            FindCrvClosestPointFromS(pcrv, pos, SWrapCrv(pcrv, GOAL_GUARD(pgoal)->nPath ? s + D_FLT_002BE74C : s - D_FLT_002BE74C), 0, 0, &dir, 0, &s);
            GOAL_GUARD(pgoal)->sPath = s;
            if (GoalB8_FAtTarget(pgoal)) {
                GoalCrvRun_SetState(pgoal, 1);
            } else {
                if (!GOAL_GUARD(pgoal)->nPath)
                    dir.q = ScaleVector(dir.q, -1.0f);
                SetGuardHeadingRad(&GOAL_GUARD(pgoal)->heading, atan2f(dir.f[1], dir.f[0]));
                SetAsegaSpeed((ASEGA *)((GOALANIM *)pgoal->pgoalChild)->panimref->pinst, pgoal->field_0x38);
            }
        }
    } while (pgoal->state != state);
}
