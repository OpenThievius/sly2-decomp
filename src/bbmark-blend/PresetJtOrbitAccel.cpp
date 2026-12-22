// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "jt.h"
#include "stepguard.h"
#include "matrix3q.h"
#include "clock.h"

/* the part at SLY + 0x1FF0 (PresetSlyAccel): the player it moves around the focused guard */
struct ORBIT { JT *pjt; };

struct SMP;

extern "C" {
QW PosLoWorld(LO *);
MATRIX3Q LoadRotateMatrixRad(QW axis, float rad);
QW LimitVectorLength__FP6VECTORfT0(QW vector, float maximum);
void AddSoAcceleration(SO *, QW);
extern float D_FLT_002BC998;
extern float D_FLT_002BC99C;
extern float D_FLT_002BC9A0;
extern SMP D_002BC9A8;
extern QW g_2a2dc0;
extern VECTOR g_2a2da0;
float GSmooth__FfffP3SMPPf(float, float, float, SMP *, float *);
float GLimitAbs__Fff(float, float);
}

/* v without its part along the up axis */
static inline QW Flatten(QW v)
{
    return VectorSub(v, VectorScaleX(g_2a2dc0, DotProduct(v, g_2a2dc0)));
}

/* makes `vector` unit length, or `fallback` when it is shorter than 0.0001; returns the length it had, in lane x */
static inline QW NormalizeVectorOr(VECTOR *vector, const VECTOR &fallback)
{
    QW length = SqrtX(SquaredLength(*(QW *)vector));
    if (LaneX(length) < 0.0001f)
        *vector = fallback;
    else
        *(QW *)vector = ScaleByReciprocalX(*(QW *)vector, length);
    return length;
}

/* moves the player around the focused guard: the velocity relative to the guard gets the radial speed GSmooth gives for the distance
   D_FLT_002BC998 and turns with the orbit; the acceleration that needs is limited to D_FLT_002BC99C squared over that distance plus
   D_FLT_002BC9A0 */
extern "C" void PresetJtOrbitAccel(ORBIT *porbit)
{
    STEPGUARD *pguard = porbit->pjt->field_0x10DC;
    if (pguard) {
        float accelMax = D_FLT_002BC99C * D_FLT_002BC99C / D_FLT_002BC998 + D_FLT_002BC9A0;
        VECTOR direction;
        float radialSpeedGoal;
        QW velocity = VectorSub(porbit->pjt->GetVelocityVec(), pguard->GetVelocityVec());
        *(QW *)&direction = Flatten(VectorSub(PosLoWorld(porbit->pjt), PosLoWorld(pguard)));
        QW length = NormalizeVectorOr(&direction, g_2a2da0);
        float radius = LaneXMoved(length);
        float angularRate = LaneZInGeneralRegister(CrossProduct(*(QW *)&direction, velocity)) / radius;
        float radialSpeed = LaneX(DotProduct(velocity, *(QW *)&direction));
        GSmooth__FfffP3SMPPf(radius, D_FLT_002BC998, g_2dded0.dt, &D_002BC9A8, &radialSpeedGoal);
        float change = GLimitAbs__Fff(radialSpeedGoal - radialSpeed, D_FLT_002BC9A0 * g_2dded0.dt);
        QW velocityGoal = ScaleAddX(velocity, *(QW *)&direction, VectorHolderFromFloat(change).m_q);
        MATRIX3Q turn;
        turn = LoadRotateMatrixRad(g_2a2dc0, angularRate * g_2dded0.dt);
        velocityGoal = TransformVector(velocityGoal, turn.row[0], turn.row[1], turn.row[2]);
        QW accel = ScaleByReciprocalX(VectorSub(velocityGoal, velocity), VectorHolderFromMemory(g_2dded0.dt).m_q); // retail: lw rX,off(rY); qmtc2.ni rX
        AddSoAcceleration(porbit->pjt, LimitVectorLength__FP6VECTORfT0(accel, accelMax));
    }
}
