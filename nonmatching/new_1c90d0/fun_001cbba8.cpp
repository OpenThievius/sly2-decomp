// SPDX-License-Identifier: GPL-3.0-or-later
#include "crv.h"
#include "matrix3q.h"
#include "vu0inline.h"
#include "ps2inline.h"
extern "C" {
float SRandNearCrv(CRV *, float, float);
void GetPathPosFromS(CRV *, QW *, QW *, float);
float GRandInRange(float, float);
QW SetVectorCylind__FP6VECTORfff(void *, float, float, float);
extern float g_2c1ec4, g_2c1ec8, g_2c1ecc;
extern QW g_2a2dc0, g_2a2da0;
}
extern "C" void func_001CBBA8(CRV *curve, QW *position, QW *normal, float s)
{
    struct { QW origin; MATRIX3Q basis; } frame;
    s = SRandNearCrv(curve, s, g_2c1ec4);
    GetPathPosFromS(curve, &frame.origin, &frame.basis.row[2], s);
    frame.basis.row[0] = CrossProduct(frame.basis.row[2], g_2a2dc0);
    QW length = SqrtX(SquaredLength(frame.basis.row[0]));
    if (LaneX(length) < 0.0001f)
        frame.basis.row[0] = g_2a2da0;
    else
        frame.basis.row[0] = ScaleByReciprocalX(frame.basis.row[0], length);
    frame.basis.row[1] = CrossProduct(frame.basis.row[0], frame.basis.row[2]);
    float random = GRandInRange(-1.0f, 1.0f);
    QW cylinder = SetVectorCylind__FP6VECTORfff(&frame.origin, random * fabsf(random) * g_2c1ec8, 1.0f, 0.0f);
    QW direction = TransformVectorRowsFirst(cylinder, frame.basis.row[0], frame.basis.row[1], frame.basis.row[2]);
    if (position != 0) {
        VectorHolder distance = VectorHolderFromFloat(GRandInRange(0.0f, g_2c1ecc));
        *position = ScaleAddX(frame.origin, direction, distance.m_q);
    }
    if (normal != 0)
        *normal = direction;
}
