// SPDX-License-Identifier: GPL-3.0-or-later
#include "crv.h"
#include "matrix3q.h"
#include "vu0inline.h"
#include "ps2inline.h"
#include "goals.h"
extern "C" {
float SRandNearCrv(CRV *, float, float);
void GetPathPosFromS(CRV *, QW *, QW *, float);
float GRandInRange(float, float);
QW SetVectorCylind__FP6VECTORfff(float, float, float);
extern float g_2c1ec4, g_2c1ec8, g_2c1ecc;
extern QW g_2a2dc0, g_2a2da0;
}
/* `v` at unit length, or `fallback` when it is too short to have a direction */
static inline QW NormalizeOr(QW v, QW fallback)
{
    QW length = SqrtX(SquaredLength(v));
    if (LaneX(length) < 0.0001f)
        return fallback;
    return ScaleByReciprocalX(v, length);
}

extern "C" void func_001CBBA8(CRV *curve, QW *position, QW *normal, float s)
{
    struct { QW origin; MATRIX3Q basis; } frame;
    VECTORQW scale;
    VECTORQW offset;
    s = SRandNearCrv(curve, s, g_2c1ec4);
    GetPathPosFromS(curve, &frame.origin, &frame.basis.row[2], s);
    QW fallback = g_2a2da0;
    QW side = CrossProduct(frame.basis.row[2], g_2a2dc0);
    QW unit = NormalizeOr(side, fallback);
    frame.basis.row[0] = CrossProduct(unit, frame.basis.row[2]);
    frame.basis.row[1] = unit;
    float random = GRandInRange(-1.0f, 1.0f);
    float magnitude = fabsf(random);
    QW cylinder = SetVectorCylind__FP6VECTORfff(random * magnitude * g_2c1ec8, 1.0f, 0.0f);
    QW direction = TransformVector(cylinder, frame.basis.row[0], frame.basis.row[1], frame.basis.row[2]);
    offset.q = direction;
    if (position != 0) {
        QW origin = frame.origin;
        QW along = offset.q;
        scale.q = VectorFromFloat(magnitude * GRandInRange(0.0f, g_2c1ecc));
        *position = ScaleAddX(origin, along, scale.q);
    }
    if (normal != 0)
        *normal = direction;
}
