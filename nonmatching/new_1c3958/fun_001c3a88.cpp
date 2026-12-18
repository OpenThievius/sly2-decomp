/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "sly2.h"
#include "pipe.h"
#include "matrix3q.h"
#include "vu0inline.h"
#include "ps2inline.h"
extern "C" {
float SRandNearCrv(CRV *, float, float);
void GetJtPipeGoalMat__FP2JTP4PIPEfP7MATRIX3(PIPE *, int, float, MATRIX3Q *);
void GetPathPosFromS(CRV *, QW *, QW *, float);
float GRandInRange(float, float);
QW SetVectorCylind__FP6VECTORfff(void *, float, float, float);
extern float g_2c0d08, g_2c0d0c, g_2c0d10;
void func_001C3A88(PIPE *pipe, float s, QW *position, QW *normal)
{
    QW origin;
    MATRIX3Q rotation;
    float arc = SRandNearCrv(pipe, s, g_2c0d10);
    GetJtPipeGoalMat__FP2JTP4PIPEfP7MATRIX3(pipe, 1, arc, &rotation);
    GetPathPosFromS(pipe, &origin, 0, arc);
    float random = GRandInRange(-1.0f, 1.0f);
    QW cylinder = SetVectorCylind__FP6VECTORfff(&origin, random * fabsf(random) * g_2c0d08, -1.0f, 0.0f);
    QW direction = TransformVector(cylinder, rotation.row[0], rotation.row[1], rotation.row[2]);
    VectorHolder radius = VectorHolderFromFloat(fabsf(random) * GRandInRange(0.0f, g_2c0d0c));
    *position = ScaleAddX(origin, direction, radius.m_q);
    *normal = direction;
}
}
