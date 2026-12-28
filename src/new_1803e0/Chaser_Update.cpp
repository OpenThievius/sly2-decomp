// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "pzo_hide.h"
#include "xf.h"
#include "crv.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "goals.h"
#include "util_splice_bif_api.h"
struct DIFFICULTY;
struct CONSTR;
#define CID_CHASER 0x49
#define CHASERS_MAX 64

extern "C" {
struct SO;
void UpdateSo(SO *pso);
struct SOHIT;
s32 SoHit_FAnimDone(SOHIT *psohit);
void Chaser_SetState(CHASER *, int);
struct LO;
s128 PosLoWorld(LO *plo);
struct LO;
QW bevy_camera_follow_track_heading_weight(LO *from, LO *to, QW vector);
QW ConvertXfVec(XF *, XF *, QW);
int FCheckLm__FP2LMf(LM *, float);
int FFindPathzoneCrv(PATHZONE *, QW, QW, CRV *);
void FindCrvClosestPointFromS(CRV *, QW, float, CONSTR *, QW *, QW *, float *, float *);
f32 SMaxCrv(struct CRV *crv);
float GetSuck(DIFFICULTY *);
int CploFindSwObjectsByClass(SW *psw, int grffso, int cid, LO *ploContext, int cploMax, LO **aplo);
float atan2f(float, float);
float RadNormalize__Ff(float);
extern DIFFICULTY g_difficulty;
extern SW g_sw;
extern float D_FLT_002BE820;
extern float D_FLT_002BE824;
extern float D_002BE828;
extern CLQ D_FLT_002BE830;
extern CLQ D_FLT_002BE840;
extern LM D_FLT_002BE850;
extern CLQ D_FLT_002BE860;
extern LM g_2bbb60;
extern QW g_2a2da0;
extern QW g_2a2dd0;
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

static inline float GEvaluateClq(CLQ *pclq, float u)
{
    return pclq->g0 + u * (pclq->g1 + u * pclq->g2);
}

/* the heading of `vec` in the xy plane */
static inline float RadHeading(QW vec)
{
    return atan2f(LaneYInGeneralRegister(vec), LaneX(vec));
}

/* The unit vector along `v`, or `fallback` when `v` is too short to have a direction */
static inline QW NormalizeOr(QW v, QW fallback)
{
    QW magnitude = SqrtX(SquaredLength(v));
    if (LaneX(magnitude) < 0.0001f)
        magnitude = fallback;
    else
        magnitude = ScaleByReciprocalX(v, magnitude);
    return magnitude;
}

/* Scales `*pvec` to unit length in place, or sets it to `fallback` when it is too short to have a direction; returns the length it had */
static inline float NormalizeInPlace(QW *pvec, const QW &fallback)
{
    QW v = VectorFromQuad(*pvec);
    QW magnitude = SqrtX(SquaredLength(v));
    if (LaneXMoved(magnitude) < 0.0001f)
        *pvec = fallback;
    else
        *pvec = ScaleByReciprocalX(v, magnitude);
    return LaneXMoved(magnitude);
}

extern "C" void Chaser_Update(CHASER *pchaser)
{
    UpdateSo(pchaser);
    if (pchaser->state == 2 || pchaser->state == 4) {
        if (SoHit_FAnimDone(pchaser)) {
            Chaser_SetState(pchaser, 0);
        }
    }
    if (pchaser->state != 0 && pchaser->state != 4) {
        if (pchaser->psoTarget == 0 || ((pchaser->psoTarget->grfo >> 60) & 1) == 0) {
            Chaser_SetState(pchaser, 0);
        }
    }
    if (pchaser->field_0x1CC == 0 && pchaser->psoTarget != 0 && ((int)(pchaser->psoTarget->grfo >> 60) & 1)) {
        CHASERRANGE *prange = &pchaser->arange[pchaser->state];
        QW delta = VectorSub(PosLoWorld(pchaser->psoTarget), PosLoWorld(pchaser));
        float distance = LaneX(SqrtX(SquaredLength(delta)));
        float angle = RadNormalize__Ff(RadHeading(bevy_camera_follow_track_heading_weight(0, pchaser, delta)));
        int fStay = prange->fDistance == 0 ? prange->fAngle : FCheckLm__FP2LMf(&prange->lmDistanceStay, distance);
        if (!fStay || (prange->fAngle != 0 && !FCheckLm__FP2LMf(&prange->lmAngleStay, angle))) {
            int state;
            for (state = 4; state > 0; state--) {
                CHASERRANGE *prangeNew = &pchaser->arange[state];
                int fEnter = prangeNew->fDistance == 0 ? prangeNew->fAngle : FCheckLm__FP2LMf(&prangeNew->lmDistanceEnter, distance);
                if (fEnter && (prangeNew->fAngle == 0 || FCheckLm__FP2LMf(&prangeNew->lmAngleEnter, angle))) {
                    break;
                }
            }
            Chaser_SetState(pchaser, state);
        }
    }
    switch (pchaser->state) {
    case 0:
        break;
    case 1:
    case 2:
        if (pchaser->field_0x1C8 == 0) {
            XF *pxf = pchaser->pxfAngular;
            QW posTarget = PosLoWorld(pchaser->psoTarget);
            float angle = RadNormalize__Ff(RadHeading(ConvertXfVec(0, pxf->pxfParent, VectorSub(posTarget, PosLoWorld(pchaser)))));
            pchaser->radYaw = GLimitLm(&pchaser->lmYaw, GEvaluateClq(&pchaser->clqYaw, angle));
        }
        break;
    case 3: {
        VECTORQW posClosest;
        VECTORQW tangent;
        VECTORQW direction;
        QW posTarget = PosLoWorld(pchaser->psoTarget);
        QW pos = PosLoWorld(pchaser);
        pchaser->GetVelocityVec(); /* the result is not used */
        int fFind = D_FLT_002BE820 < LaneX(SqrtX(SquaredLength(VectorSub(posTarget, pchaser->posPathTarget))))
            || D_FLT_002BE820 < LaneX(SqrtX(SquaredLength(VectorSub(pos, pchaser->posPath))))
            || D_FLT_002BE824 < g_2dded0.t - pchaser->tPath;
        if (fFind) {
            FFindPathzoneCrv(pchaser->ppathzone, pos, posTarget, pchaser->pcrv);
            pchaser->sCrv = 0.0f;
            pchaser->posPathTarget = posTarget;
            pchaser->posPath = pos;
            pchaser->tPath = g_2dded0.t;
        }
        FindCrvClosestPointFromS(pchaser->pcrv, pos, pchaser->sCrv, 0, &posClosest.q, &tangent.q, 0, &pchaser->sCrv);
        direction.q = NormalizeOr(VectorSub(ScaleAddX(posClosest.q, tangent.q, VectorHolderFromValue(D_002BE828).m_q), pos), g_2a2dd0);
        float sRemaining = SMaxCrv(pchaser->pcrv) - pchaser->sCrv;
        float angle = RadHeading(bevy_camera_follow_track_heading_weight(0, pchaser, direction.q));
        float suck = GetSuck(&g_difficulty);
        float speed = GLimitLm(&g_2bbb60, GEvaluateClq(&pchaser->clqRemaining, sRemaining))
            * GLimitLm(&g_2bbb60, GEvaluateClq(&pchaser->clqTurn, angle))
            * GLimitLm(&g_2bbb60, GEvaluateClq(&D_FLT_002BE830, suck)) * pchaser->field_0x338;
        QW velocity = VectorScaleX(direction.q, VectorHolderFromFloat(speed).m_q);
        SO *apso[CHASERS_MAX];
        int cpso = CploFindSwObjectsByClass(&g_sw, 0x105, CID_CHASER, 0, CHASERS_MAX, (LO **)apso);
        for (int ipso = 0; ipso < cpso; ipso++) {
            SO *pso = apso[ipso];
            if (pso != pchaser && pso->poxa != pchaser->poxa) {
                VECTORQW away;
                away.q = VectorSub(pos, PosLoWorld(pso));
                away.f[2] = 0.0f;
                float distance = NormalizeInPlace(&away.q, g_2a2da0);
                float weight = GLimitLm(&D_FLT_002BE850, GEvaluateClq(&D_FLT_002BE840, distance))
                    * GLimitLm(&g_2bbb60, GEvaluateClq(&D_FLT_002BE860, LaneX(DotProduct(away.q, direction.q))));
                velocity = ScaleAddX(velocity, away.q, VectorHolderFromFloat(weight).m_q);
            }
        }
        pchaser->vecVelocity = ClampVectorLength(velocity, speed);
        pchaser->radYaw = atan2f(direction.f[1], direction.f[0]);
        break;
    }
    case 4:
        break;
    }
}
