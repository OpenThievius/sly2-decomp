// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "quadword.h"
#include "goals.h"
#include "stepguard.h"
#include "crv.h"
#include "phys.h"
#include "link.h"
#include "pathzone.h"
#include "clock.h"
#include "clq.h"
#include "vectorops.h"

/* GoalFollowCrv with the state GoalFollowCrv_Steer keeps between frames (goals.h leaves these bytes unnamed) */
struct GOALFOLLOWCRVSTEER : GOAL {
    /* 0x30 */ CRV *pcrv;
    /* 0x34 */ f32 s;
    /* 0x38 */ s32 reverse;
    /* 0x3C */ s32 open;
    /* 0x40 */ s32 field_0x40;      /* while set, neither the neighbours nor the pathzone bend the path */
    /* 0x44 */ f32 sEnd;
    /* 0x48 */ f32 sHint;
    /* 0x4C */ u32 state;
    /* 0x50 */ f32 tState;
    /* 0x54 */ CRV *pcrvLast;
    /* 0x58 */ u32 result;
    /* 0x5C */ f32 hint;
    /* 0x60 */ f32 diff;
    /* 0x64 */ f32 field_0x64;
    /* 0x68 */ f32 nearDist;
    /* 0x6C */ f32 farDist;
    /* 0x70 */ f32 distCurve;       /* the actor's distance from the curve in the xy plane */
    u8 unknown_0x74[0xC];
    /* 0x80 */ QW posGoal;          /* the point the actor steers at */
    /* 0x90 */ QW velGoal;          /* its velocity */
    /* 0xA0 */ s32 fSnap;           /* start the point on the curve instead of easing it there */
};

/* a pathzone's LINK in its list (PATHZONE::dlItem links them at 0x60) */
struct LINKENTRY : LINK {
    LINKENTRY *Next() { return *(LINKENTRY **)&unknown_0x14[0x4C]; }
};

extern "C" {
VectorHolder PosLoWorld(void *);
float SWrapCrv(CRV *, float);
float SMaxCrv(CRV *);
void FindCrvClosestPointFromS(CRV *pcrv, QW pos, float s, void *pconstr, QW *pposClosest, QW *pnormTangentClosest, float *pu, float *ps);
void GetPathPosFromS(CRV *, QW *, QW *, float);
int GoalFollowCrv_FAtEnd(GOALFOLLOWCRVSTEER *);
void ClosestPointOnSegment(QW, QW, QW, QW *, float *, float *);
int func_001C0B50(PATHZONE *, QW, QW *);
extern char B_003DD020[];
extern float D_002BE630;
extern float D_FLT_002BE634;
extern CLQ D_FLT_002BE640;
extern LM D_FLT_002BE650;
extern float D_002BE658;
extern float D_002BE65C;
extern float D_FLT_002BE660;
extern float D_002BE664;
extern float D_FLT_002BE668;
extern float D_002BE66C;
extern float D_FLT_002BE670;
extern float D_002BE674;
extern CLQ D_FLT_002BE680;
extern float D_FLT_002BE690;
extern LM g_2bbb60;
extern VectorHolder g_2a2da0;
extern QW g_2a2dc0;
extern QW g_2a2dd0;
}

static inline float GEvaluateClq(CLQ *pclq, float g)
{
    return pclq->g0 + g * (pclq->g1 + g * pclq->g2);
}

static inline float GLimit(float g, float gMin, float gMax)
{
    if (g < gMin)
        return gMin;
    if (gMax < g)
        return gMax;
    return g;
}

static inline float GLimitLm(LM *plm, float g)
{
    float gMin = plm->gMin;
    float gMax = plm->gMax;
    if (g < gMin)
        return gMin;
    if (gMax < g)
        return gMax;
    return g;
}

static inline float GMax(float a, float b)
{
    return a >? b;
}

/* v without its part along the up axis */
static inline QW Flatten(QW v)
{
    return VectorSub(v, VectorScaleX(g_2a2dc0, DotProduct(v, g_2a2dc0)));
}

/* 1 at 0, falling to 0 at `range` */
static inline float Fade(float g, float range)
{
    float weight = 1.0f;
    weight -= g / range;
    return weight;
}

/* v over its length, or `fallback` when it is shorter than 0.0001 */
static inline VectorHolder NormalizeOr(QW v, VectorHolder fallback)
{
    QW length = SqrtX(DotProduct(v, v));
    if (LaneX(length) < 0.0001f)
        return fallback;
    VectorHolder unit;
    unit.m_q = ScaleByReciprocalX(v, length);
    return unit;
}

/* Scales `*pvec` to unit length in place, or sets it to `fallback` when it is too short to have a direction; returns the length it had */
static inline float NormalizeInPlace(QW *pvec, const QW &fallback)
{
    QW v = QuadOf(*pvec);
    QW magnitude = SqrtX(SquaredLength(v));
    if (LaneXMoved(magnitude) < 0.0001f)
        *pvec = fallback;
    else
        *pvec = ScaleByReciprocalX(v, magnitude);
    return LaneXMoved(magnitude);
}

/* the same with the vector read straight into a VU register, as retail does for the push out of the pathzone's walls */
static inline float NormalizeOrFallback(QW *pvec, const QW &fallback)
{
    QW v = *pvec;
    QW magnitude = SqrtX(SquaredLength(v));
    if (LaneXMoved(magnitude) < 0.0001f)
        *pvec = fallback;
    else
        *pvec = ScaleByReciprocalX(v, magnitude);
    return LaneXMoved(magnitude);
}

extern "C" void GoalFollowCrv_Steer(GOALFOLLOWCRVSTEER *self)
{
    VECTORQW posClosest;
    VECTORQW tangent;
    VECTORQW posGoal;
    VECTORQW velGoal;

    VectorHolder pos;
    pos = PosLoWorld(self->pstep);
    LINK *plink = 0;
    if (self->pstep->pphys)
        plink = self->pstep->pphys->plink;
    PATHZONE *ppathzone = 0;
    if (plink)
        ppathzone = plink->zone;

    int fReverse = self->reverse;
    FindCrvClosestPointFromS(self->pcrv, pos.m_q, SWrapCrv(self->pcrv, fReverse ? self->s - D_FLT_002BE634 : self->s + D_FLT_002BE634),
                             B_003DD020, &posClosest.q, &tangent.q, 0, &self->s);
    if (self->state == 1 || self->state == 4) {
        fReverse = self->result != 2;
        FindCrvClosestPointFromS(self->pcrvLast, pos.m_q, SWrapCrv(self->pcrvLast, fReverse ? self->hint - D_FLT_002BE634 : self->hint + D_FLT_002BE634),
                                 B_003DD020, &posClosest.q, &tangent.q, 0, &self->hint);
    }
    tangent.q = NormalizeOr(Flatten(tangent.q), g_2a2da0).m_q;
    self->distCurve = LaneX(SqrtX(SquaredLengthXy(VectorSub(posClosest.q, pos.m_q))));
    float dsForward = GLimitLm(&D_FLT_002BE650, GEvaluateClq(&D_FLT_002BE640, self->distCurve));
    float ds = fReverse ? -dsForward : dsForward;

    float speed;
    if (GoalFollowCrv_FAtEnd(self)) {
        speed = 0.0f;
        velGoal.q = g_2a2da0.m_q;
        posGoal.q = pos.m_q;
    } else {
        speed = D_002BE630;
        switch (self->state) {
        case 0:
        case 2:
        case 3:
            if (self->pcrv == self->pstep->pcrv) {
                float dsLimited = GLimit(ds, -self->s, SMaxCrv(self->pcrv) - self->s);
                if (ds != dsLimited)
                    speed = 0.0f;
                posGoal.q = ScaleAddX(posClosest.q, tangent.q, VectorHolderFromFloat(dsLimited).m_q);
                velGoal.q = tangent.q;
            } else {
                float sGoal;
                if (self->pcrv->closed) {
                    sGoal = SWrapCrv(self->pcrv, self->s + ds);
                } else {
                    float dsLimited = GLimit(ds, -self->s, SMaxCrv(self->pcrv) - self->s);
                    if (ds != dsLimited)
                        speed = 0.0f;
                    sGoal = self->s + dsLimited;
                }
                GetPathPosFromS(self->pcrv, &posGoal.q, &velGoal.q, sGoal);
            }
            break;
        case 1:
        case 4:
            posGoal.q = ScaleAddX(posClosest.q, tangent.q, VectorHolderFromFloat(ds).m_q);
            velGoal.q = tangent.q;
            break;
        }
    }
    if (fReverse)
        velGoal.q = VectorScaleX(velGoal.q, VectorHolderFromFloat(-1.0f).m_q);
    VectorHolder velTarget;
    velTarget = ScaleHolder(velGoal.q, VectorHolderFromFloat(speed).m_q);
    if (self->fSnap) {
        self->posGoal = posGoal.q;
        self->velGoal = velTarget.m_q;
        self->fSnap = 0;
    }
    QW accel = BlendX(VectorHolderFromMemory(D_002BE658).m_q, VectorSub(velTarget.m_q, self->velGoal), VectorHolderFromMemory(D_002BE65C).m_q, VectorSub(posGoal.q, self->posGoal));

    if (self->field_0x40 == 0) {
        LINKENTRY *pentry = (LINKENTRY *)ppathzone->dlItem.head;
        LINK *plinkSelf = self->pstep->pphys->plink;
        for (; pentry; pentry = pentry->Next()) {
            if (pentry->field_0x8 == 0.0f || pentry->field_0xC == 0.0f)
                continue;
            SO *pso = pentry->pso;
            if (pso == self->pstep)
                continue;
            VECTORQW posOther;
            VECTORQW dpos;
            posOther.q = PosLoWorld(pso).m_q;
            posOther.f[2] += pentry->field_0x4;
            QW delta = VectorSub(pos.m_q, posOther.q);
            if (__builtin_fabsf(LaneZInGeneralRegister(delta)) > D_FLT_002BE660)
                continue;
            QW posAhead = ScaleAddX(posOther.q, pso->GetVelocityVec(), VectorHolderFromValue(D_002BE664).m_q);
            QW deltaFlat = Flatten(delta);
            QW deltaAhead = Flatten(VectorSub(self->posGoal, posAhead));
            VECTORQW away;
            ClosestPointOnSegment(g_2a2dd0, deltaFlat, deltaAhead, &away.q, 0, 0);
            float gap = NormalizeInPlace(&away.q, g_2a2da0.m_q);
            gap = GMax(0.0f, gap - pentry->field_0x8 - plinkSelf->field_0x8);
            float share = pentry->field_0xC / (pentry->field_0xC + plinkSelf->field_0xC);
            float turn;
            if (gap < D_FLT_002BE668) {
                turn = Fade(gap, D_FLT_002BE668);
                accel = ScaleAddX(accel, away.q, VectorHolderFromFloat(share * turn * D_002BE66C).m_q);
            }
            if (gap < D_FLT_002BE670) {
                turn = Fade(gap, D_FLT_002BE670);
                QW direction = NormalizeOr(deltaFlat, g_2a2da0).m_q;
                turn *= GLimitLm(&g_2bbb60, GEvaluateClq(&D_FLT_002BE680, LaneX(DotProductSharingOnes(direction, self->pstep->matHeading.row[0]))));
                if (turn != 0.0f) {
                    VECTORQW side;
                    side.q = CrossProduct(g_2a2dc0, velGoal.q);
                    if (self->pcrv != self->pstep->pcrv && LaneX(DotProductSharingOnes(away.q, side.q)) < 0.0f)
                        turn = -turn;
                    accel = ScaleAddX(accel, CrossProduct(away.q, g_2a2dc0), VectorHolderFromFloat(share * turn * D_002BE674).m_q);
                }
            }
        }
    }

    float dt = g_2dded0.dt;
    VectorHolder scaleDt = VectorHolderFromFloat(dt);
    VectorHolder scaleDdt = VectorHolderFromFloat(0.5f * dt * dt);
    accel = Flatten(accel);
    QW vel = ScaleAddX(self->velGoal, accel, VectorHolderFromFloat(dt).m_q);
    QW posNew = ScaleAddTwoX(self->posGoal, self->velGoal, scaleDt.m_q, accel, scaleDdt.m_q);
    QW velNew = vel;
    if (self->field_0x40 == 0) {
        VECTORQW posInside;
        if (func_001C0B50(ppathzone, posNew, &posInside.q)) {
            VECTORQW dpos;
            VECTORQW push;
            push.q = Flatten(VectorSub(posInside.q, posNew));
            float distance = NormalizeOrFallback(&push.q, g_2a2da0.m_q);
            if (D_FLT_002BE690 < distance) {
                posNew = posInside.q;
                float along = LaneXMoved(DotProduct(vel, push.q));
                if (along < 0.0f)
                    velNew = ScaleAddX(vel, push.q, VectorHolderFromFloat(-along).m_q);
            }
        }
    }
    self->posGoal = posNew;
    self->velGoal = velNew;
}
