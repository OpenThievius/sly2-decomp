// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "clock.h"
#include "crv.h"
#include "ropesim.h"
#include "xf.h"
#include "ps2inline.h"
#include "vu0inline.h"

extern "C" {
QW VelocityXfAtPos(XF *pxf, XF *pxfBase, QW pos);
void SetRopeSimLength(ROPESIM *, float);
MATRIX4 InvertMatrix4Affine(const MATRIX4 *);
void InvalidateCrvCache(struct CRV *crv);
extern QW g_2a2da0;
}

/* a point through a matrix */
static inline QW TransformPointByMatrix(QW v, const MATRIX4 &matrix)
{
    return TransformPoint(v, matrix.row[0], matrix.row[1], matrix.row[2], matrix.row[3]);
}

/* start plus direction times scale */
static inline QW AddScaled(QW start, const QW &direction, float scale)
{
    QW holder = VectorHolderFromFloat(scale).m_q;
    return ScaleAddX(start, direction, holder);
}

/* start plus each direction times its own scale */
static inline QW AddTwoScaled(QW start, const QW &first, float scaleFirst, const QW &second, float scaleSecond)
{
    QW holderFirst = VectorHolderFromFloat(scaleFirst).m_q;
    QW valueFirst = first; /* first is read before the second scale is made */
    return ScaleAddTwoX(start, valueFirst, holderFirst, second, VectorHolderFromFloat(scaleSecond).m_q);
}

/* vector scaled to length 1, or fallback when it is too short to have a direction */
static inline QW NormalizeOrDefault(QW vector, QW fallback)
{
    QW length = SqrtX(SquaredLength(vector));
    if (LaneXMoved(length) < 0.0001f)
        return fallback;
    return ScaleByReciprocalX(vector, length);
}

/* one frame of the rope: the first node follows what it hangs on, every other one falls, then is pulled back to its distance from the node
   before it and loses the speed along the rope; the result goes into the curve's control points */
extern "C" void UpdateRopeSimChain(ROPESIM *prope)
{
    float dt = g_2dded0.dt;
    QW posPrior = TransformPointByMatrix(prope->posStart, prope->pxfStart->matWorld);
    int ccv = prope->pcrv->ccv;
    prope->apos[0] = posPrior;
    QW &velFirst = prope->avel[0];
    QW velPrior = VelocityXfAtPos(prope->pxfStart, 0, posPrior);
    velFirst = velPrior;
    int icv;
    for (icv = 1; icv < ccv; icv++) {
        /* the loop's work vector: the acceleration, the step from the node before, then the difference of the two velocities */
        QW vec = AddScaled(prope->accGravity, prope->avel[icv], -prope->rDamping);
        QW vel = AddScaled(prope->avel[icv], vec, dt);
        QW pos = AddTwoScaled(prope->apos[icv], prope->avel[icv], dt * 0.5f, vel, dt * 0.5f);
        vec = VectorSub(pos, posPrior);
        QW direction = NormalizeOrDefault(vec, g_2a2da0);
        vec = VectorSub(vel, velPrior);
        float sAlong = LaneXMoved(DotProduct(vec, direction));
        posPrior = AddScaled(posPrior, direction, __builtin_fabsf(prope->as[icv] - prope->as[icv - 1]));
        velPrior = AddScaled(vel, direction, -sAlong);
        prope->apos[icv] = posPrior;
        prope->avel[icv] = velPrior;
    }
    if (prope->mode == 2) {
        prope->apos[ccv - 1] = TransformPointByMatrix(prope->posEnd, prope->pxfEnd->matWorld);
        float sLast = LaneXInGeneralRegister(SqrtX(SquaredLength(VectorSubByReference(prope->apos[ccv - 2], prope->apos[ccv - 1]))));
        SetRopeSimLength(prope, prope->as[ccv - 2] + sLast);
        ccv = prope->pcrv->ccv;
    }
    MATRIX4 matInverse = InvertMatrix4Affine(prope->pcrv->PmatWorld());
    for (icv = 0; icv < ccv; icv++) {
        CRV *pcrv = prope->pcrv;
        pcrv->apos[icv] = TransformPointByMatrix(prope->apos[icv], matInverse);
    }
    InvalidateCrvCache(prope->pcrv);
}
