// SPDX-License-Identifier: GPL-3.0-or-later
// Eases Sly onto the object he rides, reads the stick in the object's space and blends the ride's four segments from it.
#include "sly2.h"
#include "sly.h"
#include "joy.h"
#include "clock.h"
#include "matrix3q.h"
#include "ps2inline.h"
#include "vu.h"
#include "vu0inline.h"
#include "vectorquad.h"

struct SMP;

extern "C" {
extern SMP D_002BF3F8;
extern SMP D_002BF408;
extern MATRIX3Q g_2ddfa0;
extern QW g_2a2dc0;
void SmoothMatrix(MATRIX3Q *pmat, MATRIX3Q *pmatGoal, SMP *psmp, MATRIX3Q *pmatOut, QW *pangular, float dt);
MATRIX4 *PmatLoWorld(LO *plo);
struct LO;
s128 PosLoWorld(LO *plo);
QW ApproachPointWithRamp(QW pos, QW posGoal, SMP *psmp, QW *pvelocity, float dt);
struct LO;
QW bevy_camera_follow_track_heading_weight(LO *from, LO *to, QW vector);
struct ASEGBL;
void ReblendAsegbl(ASEGBL *pasegbl);
}

static inline QW Scale(QW v, VU_VALUE scale)
{
    return VectorScaleX(v, scale.m_q);
}

static inline QW Rotate(VU_VALUE v, const MATRIX3Q &mat)
{
    return TransformVector(v.m_q, mat.row[0], mat.row[1], mat.row[2]);
}

/* the direction of v, or vecDefault when v is too short to have one */
static inline QW NormalizeOr(QW v, QW vecDefault)
{
    QW length = SqrtX(SquaredLength(v));
    if (LaneX(length) < 0.0001f)
        return vecDefault;
    return ScaleByReciprocalX(v, length);
}

extern "C" void UpdateJtRide(SLY *psly)
{
    MATRIX4 mat = *psly->ploJtcs->PmatWorld();
    psly->matHeading.row[0] = mat.row[0];
    psly->matHeading.row[1] = mat.row[1];
    psly->matHeading.row[2] = mat.row[2];
    VECTORQUAD angular;
    SmoothMatrix((MATRIX3Q *)PmatLoWorld(psly), &psly->matHeading, &D_002BF3F8, 0, &angular.q, g_2dded0.dt * 0.5f);
    psly->Slot36(angular.q);
    VECTORQUAD velocity;
    QW minusOne = VectorHolderMoveFloat(-1.0f).m_q;
    QW posGoal = TransformPoint(Scale(psly->rideOffset, VU_VALUE(minusOne)), mat.row[0], mat.row[1], mat.row[2], mat.row[3]);
    ApproachPointWithRamp(PosLoWorld(psly), posGoal, &D_002BF408, &velocity.q, g_2dded0.dt * 0.5f);
    psly->Slot35(velocity.q);
    QW dirStick = Rotate(VU_VALUE(VectorFromFloats3(0.0f, -psly->pjoy->xLeft, psly->pjoy->yLeft)), g_2ddfa0);
    QW dirRide = bevy_camera_follow_track_heading_weight(0, psly->ploJtcs, dirStick);
    QW dir = NormalizeOr(dirRide, Scale(g_2a2dc0, VU_VALUE(minusOne)));
    float uRide = LaneYInGeneralRegister(dir);
    float uRight = (uRide > 0.0f ? uRide : 0.0f);
    float uLeft = (-uRide > 0.0f ? -uRide : 0.0f);
    float uMiddle = 1.0f - uRight - uLeft;
    psly->uRide = uRide;
    float uStick = psly->pjoy->uStick;
    psly->uLaunch = uStick;
    psly->field_0x1F60[0] = 1.0f - uStick;
    psly->field_0x1F60[9] = uRight * uStick;
    psly->field_0x1F60[6] = uMiddle * uStick;
    psly->field_0x1F60[3] = uLeft * uStick;
    ReblendAsegbl(psly->field_0x1F90);
}
