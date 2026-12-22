/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "clock.h"
#include "goals.h"
#include "stepguard.h"
#include "clq.h"
#include "lm.h"
#include "rows3.h"
#include "ps2inline.h"
#include "vu0inline.h"

struct ASEGA;
/* what a kind-3 ANIMREF's pinst and pdata point at (src/steprun-stream has the rest of both): the playing direction animation and its set */
struct DIRANIM { u8 unknown_0x0[0x24]; ASEGA *pasega; };
struct DIRANIMS { u8 unknown_0x0[0x10]; QW velocity; };

extern "C" void GoalFollowCrv_Update(GOALFOLLOWCRVANIM *);
extern "C" QW PosLoWorld(STEPGUARD *);
extern "C" ROWS3 *PmatLoWorld(STEPGUARD *);
extern "C" void SetAsegaSpeed(ASEGA *, float);
extern "C" void SetDirAnimDirection(DIRANIM *, QW);
extern "C" float atan2f(float, float);
extern "C" void func_00209818(void *, float);
extern CLQ D_FLT_002BE6A0;
extern float D_FLT_002BE6B0;
extern LM g_2bbb60;
extern QW g_2a2dc0;
extern QW g_2a2dd0;
extern float g_2be694;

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

static inline float GEvaluateClq(CLQ *pclq, float u)
{
    return pclq->g0 + u * (pclq->g1 + u * pclq->g2);
}

/* The unit vector along `v`, or `fallback` when `v` is too short to have a direction */
static inline QW NormalizeOr(QW v, QW fallback)
{
    QW magnitude = SqrtX(SquaredLength(v));
    if (LaneX(magnitude) < 0.0001f)
        return fallback;
    return ScaleByReciprocalX(v, magnitude);
}

/* That unit vector times lane x of `scale` */
static inline QW ScaledUnitOr(QW v, QW fallback, QW scale)
{
    return VectorScaleX(NormalizeOr(v, fallback), scale);
}

/* A vector of length `length` along `v`, or along `fallback` when `v` is too short to have a direction */
static inline QW VectorOfLength(QW v, QW fallback, float length)
{
    union VU_SCALE { QW q; VECTOR v; } scale;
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
        float svt = GLimitLm(&g_2bbb60, GEvaluateClq(&D_FLT_002BE6A0, dist));
        ANIMREF *panimref = ((GOALANIM *)pgoal->pgoalChild)->panimref;
        switch (panimref->kind) {
        case 0:
            SetAsegaSpeed((ASEGA *)panimref->pinst, pgoal->field_0xC4 * svt);
            func_00209818(&((STEPGUARD *)pgoal->pstep)->heading, atan2f(LaneYInGeneralRegister(flat), LaneX(flat)));
            break;
        case 3: {
            ROWS3 *pmat = PmatLoWorld((STEPGUARD *)pgoal->pstep);
            QW *arow = (QW *)pmat;
            QW local = RowDots(arow[0], arow[1], arow[2], flat);
            float speed = LaneX(SqrtX(SquaredLengthXy(((DIRANIMS *)panimref->pdata)->velocity)));
            QW velocity = VectorOfLength(local, g_2a2dd0, pgoal->field_0xC4 * svt * speed);
            SetDirAnimDirection((DIRANIM *)panimref->pinst, velocity);
            SetAsegaSpeed(((DIRANIM *)panimref->pinst)->pasega, svt);
            break;
        }
        }
        /* retail materialises the comparison, then branches on it */
        int fMoved = D_FLT_002BE6B0 < LaneX(SqrtX(SquaredLength(VectorSub(posGuard, pgoal->posLast))));
        if (fMoved) {
            pgoal->posLast = posGuard;
            pgoal->tStuck = g_2be694;
        } else {
            pgoal->tStuck -= g_2dded0.dt;
        }
    }
}
