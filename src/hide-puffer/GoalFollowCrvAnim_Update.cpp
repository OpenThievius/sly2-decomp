/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "clock.h"
#include "goals.h"
#include "stepguard.h"
#include "clq.h"
#include "lm.h"
#include "rows3.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "vectorquad.h"
#include "diranim.h"
#include "vectorops.h"

extern "C" void GoalFollowCrv_Update(GOALFOLLOWCRV *goal);
struct LO;
extern "C" s128 PosLoWorld(LO *plo);
extern "C" ROWS3 *PmatLoWorld(STEPGUARD *);
extern "C" void SetAsegaSpeed(ASEGA *, float);
extern "C" void SetDirAnimDirection(DIRANIM *, QW);
extern "C" float atan2f(float, float);
struct GUARDHEADING;
extern "C" void SetGuardHeadingRad(struct GUARDHEADING *pheading, f32 radTarget);
extern CLQ D_FLT_002BE6A0;
extern float D_FLT_002BE6B0;
extern LM g_2bbb60;
extern QW g_2a2dc0;
extern QW g_2a2dd0;
extern float g_2be694;

/* That unit vector times lane x of `scale` */
static inline QW ScaledUnitOr(QW v, QW fallback, QW scale)
{
    return VectorScaleX(UnitVectorOr(v, fallback), scale);
}

/* A vector of length `length` along `v`, or along `fallback` when `v` is too short to have a direction */
static inline QW VectorOfLength(QW v, QW fallback, float length)
{
    VECTORQUAD scale;
    scale.q = VectorFromFloat(length);
    return ScaledUnitOr(v, fallback, scale.q);
}

extern "C" void GoalFollowCrvAnim_Update(GOALFOLLOWCRVANIM *pgoal)
{
    GoalFollowCrv_Update(pgoal);
    if ((u32)pgoal->state < 2) {
        QW posGuard = PosLoWorld((STEPGUARD *)pgoal->pstep);
        QW delta = VectorSub(pgoal->posGoal, posGuard);
        QW up = g_2a2dc0;
        QW flat = VectorSub(delta, VectorScaleX(up, DotProduct(delta, up)));
        float dist = LaneX(SqrtX(SquaredLengthXy(flat)));
        float svt = GLimitToLm(&g_2bbb60, GEvaluateClq(&D_FLT_002BE6A0, dist));
        ANIMREF *panimref = ((GOALANIM *)pgoal->pgoalChild)->panimref;
        switch (panimref->kind) {
        case 0:
            SetAsegaSpeed((ASEGA *)panimref->pinst, pgoal->field_0xC4 * svt);
            SetGuardHeadingRad(&((STEPGUARD *)pgoal->pstep)->heading, atan2f(LaneYInGeneralRegister(flat), LaneX(flat)));
            break;
        case 3: {
            ROWS3 *pmat = PmatLoWorld((STEPGUARD *)pgoal->pstep);
            QW *arow = (QW *)pmat;
            QW local = RowDots(arow[0], arow[1], arow[2], flat);
            float speed = LaneX(SqrtX(SquaredLengthXy(((DIRANIMS *)panimref->pdata)->achoice[0].direction)));
            QW velocity = VectorOfLength(local, g_2a2dd0, pgoal->field_0xC4 * svt * speed);
            SetDirAnimDirection((DIRANIM *)panimref->pinst, velocity);
            SetAsegaSpeed(((DIRANIM *)panimref->pinst)->pasega, svt);
            break;
        }
        }
        int fMoved = D_FLT_002BE6B0 < LaneX(SqrtX(SquaredLength(VectorSub(posGuard, pgoal->posLast))));
        if (fMoved) {
            pgoal->posLast = posGuard;
            pgoal->tStuck = g_2be694;
        } else {
            pgoal->tStuck -= g_2dded0.dt;
        }
    }
}
