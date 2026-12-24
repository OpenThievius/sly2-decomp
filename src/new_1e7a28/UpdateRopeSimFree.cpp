// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "clock.h"
#include "crv.h"
#include "lsg.h"
#include "xf.h"
#include "vu0inline.h"
#include "vectorops.h"
#include "ps2inline.h"

struct ROPESIM {
    /* 0x00 */ QW gravity;
    u8 unknown_0x10[0x10];
    /* 0x20 */ QW anchor0;          /* the ends, in the frames of pxf0 and pxf1 */
    /* 0x30 */ QW anchor1;
    /* 0x40 */ XF *pxf0;
    /* 0x44 */ XF *pxf1;
    /* 0x48 */ CRV *pcrv;
    /* 0x4C */ s32 mode;
    u8 unknown_0x50[0x4];
    /* 0x54 */ QW *apos;
    /* 0x58 */ QW *avel;
    /* 0x5C */ f32 *as;
    /* 0x60 */ f32 drag;
    /* 0x64 */ f32 stretchSpring;   /* towards the rest distance to each neighbour */
    /* 0x68 */ f32 stretchDamping;
    /* 0x6C */ f32 bendSpring;      /* towards the point between the neighbours */
    /* 0x70 */ f32 bendDamping;
    /* 0x74 */ f32 shapeSpring;     /* towards the hanging arc between the ends */
    /* 0x78 */ f32 shapeDamping;
};

union VU_VECTOR { QW q; VECTOR v; };

static inline VectorHolder PlusTwoScaled(const QW &base, const QW &first, const QW &scaleFirst, const QW &second, const QW &scaleSecond)
{
    return HolderOf(ScaleAddTwoX(base, first, scaleFirst, second, scaleSecond));
}

static inline VectorHolder PlusScaled(const QW &base, const QW &first, const QW &scale)
{
    return HolderOf(ScaleAddX(base, first, scale));
}

static inline VectorHolder Blended(const QW &scaleFirst, const QW &first, const QW &scaleSecond, const QW &second)
{
    return HolderOf(BlendX(scaleFirst, first, scaleSecond, second));
}

static inline VectorHolder Dotted(const QW &first, const QW &second)
{
    return HolderOf(DotProduct(first, second));
}

static inline VectorHolder Multiplied(const QW &vector, const QW &scale)
{
    return HolderOf(VectorScaleX(vector, scale));
}

static inline VectorHolder Squared(const QW &vector)
{
    return HolderOf(SquaredLength(vector));
}

static inline VectorHolder Rooted(const QW &value)
{
    return HolderOf(SqrtX(value));
}


static inline float Share(float share) { return share * g_2dded0.dt; }

static inline float GMax(float a, float b) { return a >? b; }

static inline void SetVector(QW *presult, const QW &source)
{
    *presult = source;
}

/* first * (1 - u) + second * u */
static inline VectorHolder Interpolate(const QW &first, const QW &second, float u)
{
    VectorHolder scaleFirst = VectorHolderFromFloat(1.0f - u);
    VectorHolder from;
    from.m_q = first;
    VectorHolder scaleSecond = VectorHolderFromFloat(u);
    return Blended(scaleFirst.m_q, from.m_q, scaleSecond.m_q, second);
}

static inline void SetInterpolated(QW *presult, const QW &first, QW second, float u)
{
    *presult = Interpolate(first, second, u).m_q;
}

/* base + direction * scale */
static inline VectorHolder AddScaled(const QW &base, const QW &direction, float scale)
{
    VectorHolder from = HolderOf(base);
    VectorHolder scaleQuad = VectorHolderFromFloat(scale);
    return HolderOf(PlusScaled(from.m_q, direction, scaleQuad.m_q).m_q);
}

/* a position after dt, its velocity going from velFirst to velSecond */
static inline VectorHolder Advance(const QW &pos, const QW &velFirst, const QW &velSecond, float dt)
{
    VectorHolder from = HolderOf(pos);
    VectorHolder scaleFirst = VectorHolderFromFloat(dt * 0.5f);
    QW valueFirst = velFirst; /* read before the second scale is built */
    VectorHolder scaleSecond = VectorHolderFromFloat(dt * 0.5f);
    return PlusTwoScaled(from.m_q, valueFirst, scaleFirst.m_q, velSecond, scaleSecond.m_q);
}

/* adds one stage to the frame's result and keeps its acceleration for the next stage */
static inline void AddStage(QW *pposNext, QW *pvelNext, QW *paccelStage, const QW &velStart, const QW &vel, const QW &accel, float dt)
{
    *pvelNext = AddScaled(*pvelNext, accel, dt).m_q;
    *pposNext = Advance(*pposNext, velStart, vel, dt).m_q;
    *paccelStage = accel;
}

static inline VectorHolder Difference(const QW &first, const QW &second)
{
    return HolderOf(VectorSub(first, second));
}

/* the part of the difference first - second along a direction of length 1 */
static inline VectorHolder DifferenceAlong(const QW &first, const QW &second, const QW &direction)
{
    VectorHolder difference = Difference(first, second);
    VectorHolder along = HolderOf(Dotted(difference.m_q, direction).m_q);
    return HolderOf(Multiplied(direction, along.m_q).m_q);
}

static inline VectorHolder LengthX(const QW &vector)
{
    VectorHolder squared, result;
    squared.m_q = Squared(vector).m_q;
    result.m_q = Rooted(squared.m_q).m_q;
    return result;
}

static inline VectorHolder Scaled(const QW &vector, const QW &length)
{
    return HolderOf(ScaleByReciprocalX(vector, length));
}

static inline float Normalize(QW *presult, const QW *pfallback)
{
    VectorHolder source;
    source.m_q = *presult;
    VectorHolder holder = source;
    QW vector = holder.m_q;
    VectorHolder lengthHolder = LengthX(vector);
    QW length = lengthHolder.m_q;
    if (LaneXMoved(length) < 0.0001f)
        *presult = *pfallback;
    else
        *presult = Scaled(vector, length).m_q;
    return LaneXMoved(length);
}

static inline QW TransformByMatrix(QW point, const MATRIX4 *pmat)
{
    return TransformPoint(point, pmat->row[0], pmat->row[1], pmat->row[2], pmat->row[3]);
}

static inline float SquaredDistance(const QW &first, const QW &second)
{
    VectorHolder difference = Difference(first, second);
    return LaneXMoved(Dotted(difference.m_q, difference.m_q).m_q);
}

static inline float Distance(const QW &first, const QW &second)
{
    return LaneXMoved(Rooted(Squared(VectorSub(first, second)).m_q).m_q);
}

extern "C" {
QW VelocityXfAtPos(XF *pxf, void *, QW pos);
void CopyAb__FPvT0Ui(void *, void *, unsigned);
MATRIX4 InvertMatrix4Affine(const MATRIX4 *);
void InvalidateCrvCache(CRV *pcrv);
int ClsgClipEdgeToSphere__FP6VECTORfT0T0iP3LSG(QW posCenter, float radius, QW posFirst, QW posSecond, int, LSG *plsg);
extern QW g_2a2da0, g_2a2dc0;
extern float D_002C3658[4]; /* 0, 0.5, 0.5, 1: how far into the frame each stage is */
extern float D_002C3668[4]; /* 1/6, 1/3, 1/3, 1/6: each stage's weight */

/* clips the edge from first to second to the sphere: the number of segments inside */
static inline int ClipEdge(const QW &center, float radius, const QW &first, const QW &second, LSG *plsg)
{
    return ClsgClipEdgeToSphere__FP6VECTORfT0T0iP3LSG(center, radius, first, second, 1, plsg);
}

/* one frame of the free rope: a four stage Runge-Kutta step of the points between the two anchored ends */
void UpdateRopeSimFree(ROPESIM *prope)
{
    QW aposStage[64];
    QW avelStage[64];
    QW aposNext[64];
    QW avelNext[64];
    QW aaccel[64];
    int ccv = prope->pcrv->ccv;
    QW posFirst = TransformByMatrix(prope->anchor0, &prope->pxf0->matWorld);
    QW velFirst = VelocityXfAtPos(prope->pxf0, 0, posFirst);
    QW posLast = TransformByMatrix(prope->anchor1, &prope->pxf1->matWorld);
    QW velLast = VelocityXfAtPos(prope->pxf1, 0, posLast);
    int icv;
    if ((u32)ccv > 64)
        return;
    CopyAb__FPvT0Ui(aposNext, prope->apos, ccv * sizeof(QW));
    CopyAb__FPvT0Ui(avelNext, prope->avel, ccv * sizeof(QW));
    for (int istage = 0; istage < 4; istage++) {
        float u = D_002C3658[istage];
        float dt = Share(u);
        SetInterpolated(&aposStage[0], prope->apos[0], posFirst, u);
        SetInterpolated(&avelStage[0], prope->avel[0], velFirst, u);
        SetInterpolated(&aposStage[ccv - 1], prope->apos[ccv - 1], posLast, u);
        SetInterpolated(&avelStage[ccv - 1], prope->avel[ccv - 1], velLast, u);
        for (icv = 1; icv < ccv - 1; icv++) {
            VectorHolder vel;
            vel.m_q = AddScaled(prope->avel[icv], aaccel[icv], dt).m_q;
            avelStage[icv] = vel.m_q;
            aposStage[icv] = Advance(prope->apos[icv], prope->avel[icv], vel.m_q, dt).m_q;
        }
        float slackFraction = 0.75f - 0.25f / (ccv - 2);
        float length = prope->as[ccv - 1];
        float sag = slackFraction * Sqrt(GMax(length * length - SquaredDistance(aposStage[0], aposStage[ccv - 1]), 0.0f));
        for (icv = 1; icv < ccv - 1; icv++) {
            VectorHolder accelFree;
            accelFree.m_q = AddScaled(prope->gravity, avelStage[icv], -prope->drag).m_q;
            VectorHolder accel;
            accel.m_q = accelFree.m_q;
            if (prope->stretchSpring != 0.0f || prope->stretchDamping != 0.0f) {
                VU_VECTOR dirPrev, dirNext, velPrev, velNext;
                dirPrev.q = Difference(aposStage[icv - 1], aposStage[icv]).m_q;
                dirNext.q = Difference(aposStage[icv + 1], aposStage[icv]).m_q;
                float lengthPrev = Normalize(&dirPrev.q, &g_2a2da0);
                float lengthNext = Normalize(&dirNext.q, &g_2a2da0);
                float restPrev = prope->as[icv] - prope->as[icv - 1];
                float restNext = prope->as[icv + 1] - prope->as[icv];
                velPrev.q = DifferenceAlong(avelStage[icv - 1], avelStage[icv], dirPrev.q).m_q;
                velNext.q = DifferenceAlong(avelStage[icv + 1], avelStage[icv], dirNext.q).m_q;
                VectorHolder scaleSpring = VectorHolderFromFloat(prope->stretchSpring * (lengthPrev - restPrev));
                VectorHolder scaleDamping = VectorHolderFromValue(prope->stretchDamping);
                accel.m_q = PlusTwoScaled(accelFree.m_q, dirPrev.q, scaleSpring.m_q, velPrev.q, scaleDamping.m_q).m_q;
                VectorHolder scaleSpringNext = VectorHolderFromFloat(prope->stretchSpring * (lengthNext - restNext));
                VectorHolder scaleDampingNext = VectorHolderFromValue(prope->stretchDamping);
                accel.m_q = PlusTwoScaled(accel.m_q, dirNext.q, scaleSpringNext.m_q, velNext.q, scaleDampingNext.m_q).m_q;
            }
            if (prope->bendSpring != 0.0f || prope->bendDamping != 0.0f) {
                VU_VECTOR posGoal, velGoal, dir, velAlong;
                float uBetween = (prope->as[icv] - prope->as[icv - 1]) / (prope->as[icv + 1] - prope->as[icv - 1]);
                posGoal.q = Interpolate(aposStage[icv - 1], aposStage[icv + 1], uBetween).m_q;
                velGoal.q = Interpolate(avelStage[icv - 1], avelStage[icv + 1], uBetween).m_q;
                dir.q = Difference(posGoal.q, aposStage[icv]).m_q;
                float distance = Normalize(&dir.q, &g_2a2dc0);
                velAlong.q = DifferenceAlong(velGoal.q, avelStage[icv], dir.q).m_q;
                VectorHolder scaleSpring = VectorHolderFromFloat(prope->bendSpring * distance);
                VectorHolder scaleDamping = VectorHolderFromMemory(prope->bendDamping);
                accel.m_q = PlusTwoScaled(accel.m_q, dir.q, scaleSpring.m_q, velAlong.q, scaleDamping.m_q).m_q;
            }
            if (prope->shapeSpring != 0.0f || prope->shapeDamping != 0.0f) {
                VU_VECTOR posGoal, velGoal, dir, velAlong;
                float uRope = prope->as[icv] / prope->as[ccv - 1];
                posGoal.q = Interpolate(aposStage[0], aposStage[ccv - 1], uRope).m_q;
                velGoal.q = Interpolate(avelStage[0], avelStage[ccv - 1], uRope).m_q;
                dir.q = Difference(posGoal.q, aposStage[icv]).m_q;
                float distance = Normalize(&dir.q, &g_2a2dc0);
                velAlong.q = DifferenceAlong(velGoal.q, avelStage[icv], dir.q).m_q;
                float uRopeFour = uRope * 4.0f;
                VectorHolder scaleSpring = VectorHolderFromFloat(prope->shapeSpring * (distance - sag * uRopeFour * (1.0f - uRope)));
                VectorHolder scaleDamping = VectorHolderFromMemory(prope->shapeDamping);
                accel.m_q = PlusTwoScaled(accel.m_q, dir.q, scaleSpring.m_q, velAlong.q, scaleDamping.m_q).m_q;
            }
            float dtStage = Share(D_002C3668[istage]);
            AddStage(&aposNext[icv], &avelNext[icv], &aaccel[icv], prope->avel[icv], avelStage[icv], accel.m_q, dtStage);
        }
    }
    if (prope->mode == 3) {
        prope->apos[0] = posFirst;
        prope->avel[0] = velFirst;
        int icvNext = 1;
        for (icv = 1; icv < ccv - 1; icv++) {
            float ds = prope->as[icv] - prope->as[icv - 1];
            int fReached = Distance(posLast, prope->apos[icv - 1]) < ds;
            if (fReached)
                break;
            for (int icvEdge = icvNext; icvEdge < ccv; icvEdge++) {
                LSG lsg;
                float uEdge;
                if (ClipEdge(prope->apos[icv - 1], ds, aposNext[icvEdge - 1], aposNext[icvEdge], &lsg) == 0) {
                    prope->apos[icv] = *(&aposNext[icvEdge] - 1);
                    uEdge = 0.0f;
                } else if (lsg.as[1] < 1.0f) {
                    uEdge = lsg.as[1];
                    prope->apos[icv] = lsg.apos[1];
                } else {
                    continue;
                }
                prope->pcrv->as[icv] = ds;
                prope->avel[icv] = Interpolate(avelNext[icvEdge - 1], avelNext[icvEdge], uEdge).m_q;
                icvNext = icvEdge;
                break;
            }
        }
        prope->apos[icv] = posLast;
        prope->avel[icv] = velLast;
        prope->as[icv] = prope->as[icv - 1] + Distance(prope->apos[icv], prope->apos[icv - 1]);
        prope->pcrv->as[icv] = prope->as[icv];
        ccv = icv + 1;
        prope->pcrv->ccv = ccv;
    } else {
        prope->apos[0] = posFirst;
        prope->avel[0] = velFirst;
        prope->apos[ccv - 1] = posLast;
        prope->avel[ccv - 1] = velLast;
        CopyAb__FPvT0Ui(&prope->apos[1], &aposNext[1], (ccv - 2) * sizeof(QW));
        CopyAb__FPvT0Ui(&prope->avel[1], &avelNext[1], (ccv - 2) * sizeof(QW));
    }
    {
        MATRIX4 matInverse = InvertMatrix4Affine((const MATRIX4 *)prope->pcrv->PmatWorld());
        for (icv = 0; icv < ccv; icv++) {
            CRV *pcrv = prope->pcrv;
            pcrv->apos[icv] = TransformByMatrix(prope->apos[icv], &matInverse);
        }
    }
    if (prope->mode != 3) {
        prope->pcrv->as[0] = 0.0f;
        for (icv = 1; icv < ccv; icv++)
            prope->pcrv->as[icv] = prope->pcrv->as[icv - 1] + Distance(prope->pcrv->apos[icv - 1], prope->pcrv->apos[icv]);
    }
    InvalidateCrvCache(prope->pcrv);
}
}
