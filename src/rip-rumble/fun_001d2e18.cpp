// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "vehicle.h"
#include "clq.h"
#include "lm.h"
#include "clock.h"
#include "phys.h"
#include "rows3.h"
#include "xf.h"
#include "xp.h"
#include "matrix3q.h"
#include "ps2inline.h"
#include "vu0inline.h"

/* a quadword and the vector it holds */
union VU_SCALE { QW q; VECTOR v; };

extern "C" {
void AddSoGravityAcceleration(SO *);
QW *PmatLoWorld(LO *);
void TiltMatUpright__FP7MATRIX3N20(void *, void *, ROWS3 *);
void AccelSoTowardMatSpring__FP2SOP7MATRIX3P3CLQP6VECTORT2f(SO *, ROWS3 *, CLQ *, QW, CLQ *);
XP *func_001D2DD0(void *, VEHICLEWHEEL *);
QW VelocityXfAtPos(XF *, XF *, QW);
void AddSoImpulseAtPos(SO *, QW, QW);
QW ConvertXfVec(XF *, XF *, QW);
float GLimitAbs__Fff(float, float);
void AddSoAngularAcceleration(SO *, QW);
MATRIX3Q LoadRotateMatrixRad(QW axis, float rad);
QW LimitVectorLength__FP6VECTORfT0(QW, float);
void AddSoAcceleration(SO *, QW);
extern QW g_2a2dd0, g_2a2dc0;
extern CLQ D_002C2100, g_2c2120, g_2c2130;
extern float g_2c2110, g_2c2114, g_2c2140, g_2c2144, g_2c2148;
}

#ifdef __mips__
static inline float GMin(float a, float b) { return a <? b; }
#else
static inline float GMin(float a, float b) { return a < b ? a : b; } /* host: GCC 2.95 has no <? on clang */
#endif

static inline float GClamp(float g, float lo, float hi)
{
    if (g < lo)
        return lo;
    if (hi < g)
        return hi;
    return g;
}

static inline float GLimitLm(LM *plm, float g)
{
    return GClamp(g, plm->gMin, plm->gMax);
}

/* the quadratic at g */
static inline float GEvaluateClq(CLQ *pclq, float g)
{
    return pclq->g0 + g * (pclq->g1 + g * pclq->g2);
}

/* the frame's length in lane x */
// steer-ok: retail loads dt through the clock's address in a register, which the parameter gives; VectorHolderFromMemory(g_2dded0.dt) in place scores 15
static inline VectorHolder FrameTime(CLOCK *pclock)
{
    return VectorHolderFromMemory(pclock->dt); // retail: lw rX,off(rY); qmtc2.ni rX
}

/* the frame's length in lane x, no holder */
// steer-ok: the same address (addiu $s0, then lw 0x4($s0)); VectorFromMemory(g_2dded0.dt) in place scores 23
static inline QW FrameTimeQuad(CLOCK *pclock)
{
    return VectorFromMemory(pclock->dt);
}

/* a vector through the rows of a matrix, no translation */
static inline QW RotateVector(MATRIX4 *pmat, QW vector)
{
    return TransformVector(vector, pmat->row[0], pmat->row[1], pmat->row[2]);
}

/* a vector through the transpose of a matrix: into the frame whose axes are its rows */
static inline QW UnrotateVector(MATRIX4 *pmat, QW vector)
{
    return RowDots(pmat->row[0], pmat->row[1], pmat->row[2], vector);
}

/* the acceleration the engine gives at the fraction u of the top speed */
static inline float AccelVehicle(VEHICLE *vehicle, float u)
{
    return GLimitLm(&vehicle->lmAccel, GEvaluateClq(&vehicle->clqAccel, GClamp(u, 0.0f, 1.0f)));
}

void AddVehicleGravityAcceleration(VEHICLE *vehicle)
{
    AddSoGravityAcceleration(vehicle);
    if (3.0f < g_2dded0.t - vehicle->tUprightLast) {
        ROWS3 matUpright;
        TiltMatUpright__FP7MATRIX3N20(PmatLoWorld(vehicle), 0, &matUpright);
        AccelSoTowardMatSpring__FP2SOP7MATRIX3P3CLQP6VECTORT2f(vehicle, &matUpright, &D_002C2100, g_2a2dd0, 0);
    }

    float impulseTotal = 0.0f;
    for (int iwheel = 0; iwheel < vehicle->cwheel; iwheel++) {
        VEHICLEWHEEL *pwheel = &vehicle->awheel[iwheel];
        XP *pxp = func_001D2DD0(vehicle, pwheel);
        if (pxp == 0)
            continue;
        QW pos = pxp->axpd[0].pos;
        QW up = PmatLoWorld(vehicle)[2];
        QW velSelf = VelocityXfAtPos(vehicle->pxfRoot, 0, pos);
        QW velOther = VelocityXfAtPos(pxp->axpd[1].pxf, 0, pos);
        float uTravel = GClamp(pxp->gScale / (pwheel->lmTravel.gMax - pwheel->lmTravel.gMin), 0.0f, 1.0f);
        float force = LaneX(DotProduct(VectorSub(velOther, velSelf), up)) * GEvaluateClq(&g_2c2120, uTravel) * g_2c2110
                      + pxp->gScale * GEvaluateClq(&g_2c2130, uTravel) * g_2c2114;
        if (force < 0.0f)
            continue;
        QW impulse = VectorScaleX(up, VectorHolderFromFloat(force * vehicle->pphys->field_0xD0).m_q);
        AddSoImpulseAtPos(vehicle, pos, impulse);
        impulseTotal += LaneX(DotProduct(impulse, up));
    }

    float gripTotal = vehicle->gripLateral * impulseTotal;
    float gripMass;
    VU_SCALE velNext;
    {
        VU_SCALE frameTime; // retail stores it (0x10($sp)) and does not read it back
        QW dt = FrameTimeQuad(&g_2dded0);
        QW vel = vehicle->pxfLinear->vel;
        gripMass = gripTotal / vehicle->pphys->field_0xD0;
        velNext.q = ScaleAddX(vel, vehicle->pxfLinear->accelQ, frameTime.q = dt);
    }
    float grip = GMin(g_2c2140, gripMass);
    VU_SCALE velLocal;
    velLocal.q = ConvertXfVec(vehicle->pxfLinear->pxfParent, vehicle->pxfAngular, velNext.q);
    VU_SCALE omegaLocal;
    omegaLocal.q = UnrotateVector(&vehicle->pxfAngular->mat, vehicle->pxfAngular->vel);
    float yawLimit = g_2c2144 * vehicle->pphys->field_0xD0 * vehicle->sWheelbase / ((MATRIX4 *)vehicle->pphys)->mat[2][2];
    VU_SCALE accAngular;
    accAngular.v.x = accAngular.v.y = 0.0f;
    accAngular.v.z = GLimitAbs__Fff((vehicle->dradYawGoal - omegaLocal.v.z) / g_2dded0.dt, yawLimit * grip);
    grip -= __builtin_fabsf(g_2c2148 * accAngular.v.z / yawLimit);
    VU_SCALE accAngularWorld;
    accAngularWorld.q = RotateVector(&vehicle->pxfAngular->matWorld, accAngular.q);
    AddSoAngularAcceleration(vehicle, accAngularWorld.q);

    MATRIX3Q matYaw;
    VU_SCALE velWanted;
    float dtHalf = g_2dded0.dt * 0.5f;
    matYaw = LoadRotateMatrixRad(g_2a2dc0, (omegaLocal.v.z + accAngular.v.z * dtHalf) * g_2dded0.dt);
    velWanted.v.x = vehicle->uSpeedGoal * vehicle->speedGoal;
    velWanted.v.z = velWanted.v.y = 0.0f;
    velWanted.q = TransformVector(velWanted.q, matYaw.row[0], matYaw.row[1], matYaw.row[2]);

    float uSpeed = velLocal.v.x / vehicle->speedMax;
    float accelMin, accelMax;
    if (vehicle->speedGoal >= 0.0f) {
        accelMin = -vehicle->accelBrake;
        accelMax = AccelVehicle(vehicle, uSpeed);
    } else {
        accelMin = -AccelVehicle(vehicle, -uSpeed);
        accelMax = vehicle->accelBrake;
    }

    VU_SCALE acc, accWorld, accLimited;
    acc.q = ScaleByReciprocalX(VectorSub(velWanted.q, velLocal.q), FrameTime(&g_2dded0).m_q);
    acc.v.z = 0.0f;
    acc.v.x = GClamp(acc.v.x, accelMin, accelMax);
    accLimited.q = LimitVectorLength__FP6VECTORfT0(acc.q, grip);
    accWorld.q = ConvertXfVec(vehicle->pxfAngular, 0, accLimited.q);
    AddSoAcceleration(vehicle, accWorld.q);
}
