// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "clock.h"
#include "crv.h"
#include "ropesim.h"
#include "xf.h"
#include "ps2inline.h"
#include "vu0inline.h"

extern "C" {
QW VelocityXfAtPos(XF *, int, QW);
void SetRopeSimLength(ROPESIM *, float);
MATRIX4 InvertMatrix4Affine(const MATRIX4 *);
void InvalidateCrvCache(CRV *);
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
    QW valueFirst = first; /* retail loads it before it builds the second scale */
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
extern "C" void UpdateRopeSimChain(ROPESIM *psim)
{
    float dt = g_2dded0.dt;
    QW posPrior = TransformPointByMatrix(psim->posStart, psim->pxfStart->matWorld);
    int ccv = psim->pcrv->ccv;
    psim->apos[0] = posPrior;
    QW &velFirst = psim->avel[0]; /* retail loads avel before the call and keeps it in a saved register across it */
    QW velPrior = VelocityXfAtPos(psim->pxfStart, 0, posPrior);
    velFirst = velPrior;
    int i;
    for (i = 1; i < ccv; i++) {
        /* the loop's work vector: the acceleration, the step from the node before, then the difference of the two velocities */
        QW vec = AddScaled(psim->accGravity, psim->avel[i], -psim->rDamping);
        QW vel = AddScaled(psim->avel[i], vec, dt);
        QW pos = AddTwoScaled(psim->apos[i], psim->avel[i], dt * 0.5f, vel, dt * 0.5f);
        vec = VectorSub(pos, posPrior);
        QW direction = NormalizeOrDefault(vec, g_2a2da0);
        vec = VectorSub(vel, velPrior);
        float sAlong = LaneXMoved(DotProduct(vec, direction));
        posPrior = AddScaled(posPrior, direction, __builtin_fabsf(psim->as[i] - psim->as[i - 1]));
        velPrior = AddScaled(vel, direction, -sAlong);
        psim->apos[i] = posPrior;
        psim->avel[i] = velPrior;
    }
    if (psim->mode == 2) {
        psim->apos[ccv - 1] = TransformPointByMatrix(psim->posEnd, psim->pxfEnd->matWorld);
        float sLast = LaneXInGeneralRegister(SqrtX(SquaredLength(VectorSubByReference(psim->apos[ccv - 2], psim->apos[ccv - 1]))));
        SetRopeSimLength(psim, psim->as[ccv - 2] + sLast);
        ccv = psim->pcrv->ccv;
    }
    MATRIX4 matInverse = InvertMatrix4Affine(psim->pcrv->PmatWorld());
    for (i = 0; i < ccv; i++) {
        CRV *pcrv = psim->pcrv;
        pcrv->apos[i] = TransformPointByMatrix(psim->apos[i], matInverse);
    }
    InvalidateCrvCache(psim->pcrv);
}
