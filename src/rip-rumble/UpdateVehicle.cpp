// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "po.h"
#include "xf.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "goals.h"
#include "lm.h"
#include "clock.h"
#include "amb.h"
#include "vehicle.h"
#include "vehiclegun.h"
#include "util_api.h"

struct SMP;

extern "C" {
void UpdateSo(SO *);
float atan2f(float, float);
void SetSmaGoal__FP3SMA3OID(SMA *, int);
void UpdateVehicleAi(VEHICLE *);
void UpdateVehicleInput(VEHICLE *);
float RadNormalize__Ff(float);
QW ComputePolarOffset(float, float, float);
QW ConvertXfVec(XF *, XF *, QW);
float GLimitLm__FP2LMf(LM *, float);
struct LOOKATGOAL;
void SetAct1Target(LOOKATGOAL *plookat, QW pos);
float GSmooth__FfffP3SMPPf(float, float, float, SMP *, float *);
struct LO;
s128 PosLoWorld(LO *plo);
int FFloatsNear__Ffff(float, float, float);
void SetAmbVolume(AMB *, float);
void SetAmbPitch(AMB *, float);
void ContinueAmb(AMB *);
struct SO;
void func_001F5078(SO *pso);
extern float D_FLT_002C2030;
extern float D_FLT_002C2040[3];
extern LM D_FLT_002C2050;
extern float D_FLT_002C2060[3];
extern LM D_FLT_002C2070;
extern float D_FLT_002C2080[3];
extern LM D_FLT_002C2090;
extern float D_FLT_002C20A4;
extern SMP D_002C2098;
extern SMP D_002C20A8;
extern CLOCK g_2dded0;
extern QW g_2a2dc0;
}

static inline float GPoly(const float *ag, float x) { return ag[0] + x * (ag[1] + x * ag[2]); }
static inline float GClamp(float g, float gMin, float gMax)
{
    if (g < gMin)
        return gMin;
    if (gMax < g)
        return gMax;
    return g;
}

extern "C" void UpdateVehicle(VEHICLE *pvehicle)
{
    int igun;
    UpdateSo(pvehicle);
    pvehicle->heading = atan2f(pvehicle->pxfRoot->matWorld.mat[0][1], pvehicle->pxfRoot->matWorld.mat[0][0]);
    for (igun = 0; igun < pvehicle->cgun; igun++) {
        VEHICLEGUN *pgun = pvehicle->apgun[igun];
        if (!FVehicleGunHasAmmo(pgun))
            SetSmaGoal__FP3SMA3OID(pgun->sma, 0x65);
    }
    switch (pvehicle->state) {
    case VEHICLESTATE_Parked:
    case VEHICLESTATE_Destroyed:
        pvehicle->speedGoal = pvehicle->dradYawGoal = 0.0f;
        pvehicle->headingGoal = pvehicle->heading;
        break;
    case VEHICLESTATE_Driven:
        UpdateVehicleInput(pvehicle);
        break;
    case VEHICLESTATE_Ai:
        UpdateVehicleAi(pvehicle);
        break;
    }
    pvehicle->uSteer = GClamp(GPoly(D_FLT_002C2040, RadNormalize__Ff(pvehicle->headingGoal - pvehicle->heading)), D_FLT_002C2050.gMin, D_FLT_002C2050.gMax);
    pvehicle->uSpeedGoal =
        GClamp(GPoly(D_FLT_002C2060, __builtin_fabsf(RadNormalize__Ff(pvehicle->headingGoal - pvehicle->heading))), D_FLT_002C2070.gMin, D_FLT_002C2070.gMax);
    float uSpeed = GClamp(GPoly(D_FLT_002C2080, __builtin_fabsf(RadNormalize__Ff(pvehicle->headingGoal - pvehicle->heading))), D_FLT_002C2090.gMin, D_FLT_002C2090.gMax);
    float speedGoal = pvehicle->speedGoal;
    float speedLimit = speedGoal < D_FLT_002C2030 ? speedGoal : D_FLT_002C2030;
    pvehicle->dradYawGoal = uSpeed * speedLimit * pvehicle->uSteer / pvehicle->sWheelbase;
    if (pvehicle->PmatWorld()->mat[2][2] > 0.5f)
        pvehicle->tUprightLast = g_2dded0.t;

    for (int iaxle = 0; iaxle < pvehicle->caxle; iaxle++) {
        VEHICLEAXLE *paxle = &pvehicle->aaxle[iaxle];
        QW vec = ComputePolarOffset(pvehicle->aim, 1.0f, 0.0f);
        QW dir = ConvertXfVec(0, paxle->pxf->pxfParent, vec);
        float rad = GLimitLm__FP2LMf(&paxle->lmTurn, atan2f(LaneYInGeneralRegister(dir), LaneX(dir)));
        VECTORQW angles;
        angles.q = VectorFromFloats3(0.0f, 0.0f, rad);
        SetAct1Target((LOOKATGOAL *)paxle->pact, angles.q);
    }

    for (int iwheel = 0; iwheel < pvehicle->cwheel; iwheel++) {
        VEHICLEWHEEL *pwheel = &pvehicle->awheel[iwheel];
        float radGoal;
        if (pvehicle->speedGoal != 0.0f)
            radGoal = pwheel->uX * pvehicle->uSteer;
        else
            radGoal = 0.0f;
        pwheel->radSteer = RadSmooth__FfffP3SMPPf(pwheel->radSteer, radGoal, g_2dded0.dt, &D_002C2098, 0);
    }

    QW posSelf = PosLoWorld(pvehicle);
    QW posTarget = PosLoWorld(pvehicle->ploTarget);
    VectorHolder velTarget;
    velTarget.m_q = pvehicle->ploTarget->GetVelocityVec();
    for (igun = 0; igun < pvehicle->cgun; igun++) {
        float sTarget = LaneX(SqrtX(SquaredLengthXy(VectorSub(posTarget, posSelf))));
        VEHICLEGUN *pgun = pvehicle->apgun[igun];
        if (pgun->pxf == 0)
            continue;
        if (pvehicle->speedGoal != 0.0f || !FVehicleGunHasAmmo(pgun)) {
            pgun->fOnTarget = 0;
            pgun->speed = pgun->lmSpeed.gMin;
            pgun->rad = 0.0f;
        } else {
            float t = GClamp(GPoly((float *)&pgun->clqFlight, sTarget), pgun->lmFlight.gMin, pgun->lmFlight.gMax);
            QW posGun;
            if (pgun->ploMuzzle != 0)
                posGun = PosLoWorld(pgun->ploMuzzle);
            else
                posGun = pgun->pxf->matWorld.row[3];
            int fOnTarget = 0;
            float tHalf = t * -0.5f;
            QW delta = VectorSub(posTarget, posGun);
            VectorHolder vel = velTarget;
            QW up = g_2a2dc0;
            float gDrop = pgun->gravity * tHalf;
            float rcp = 1.0f / t;
            QW velFlat = VectorSub(vel.m_q, VectorScaleX(up, DotProduct(vel.m_q, up)));
            VECTORQW scale;
            scale.q = VectorFromFloat(rcp);
            QW scaleRcp = scale.q;
            scale.q = VectorFromFloat(gDrop);
            QW aim = ScaleAddTwoX(velFlat, delta, scaleRcp, up, scale.q);
            float rad = atan2f(LaneZInGeneralRegister(aim), LaneX(SqrtX(SquaredLengthXy(aim))));
            float speed = LaneX(SqrtX(SquaredLength(aim)));
            pgun->rad = GLimitLm__FP2LMf(&pgun->lmRad, rad);
            pgun->speed = GLimitLm__FP2LMf(&pgun->lmSpeed, speed);
            if (FFloatsNear__Ffff(pgun->rad, rad, 0.01f))
                fOnTarget = FFloatsNear__Ffff(pgun->speed, speed, 0.01f) != 0;
            pgun->fOnTarget = fOnTarget;
            if (!fOnTarget) {
                pgun->rad = 0.0f;
                pgun->speed = pgun->lmSpeed.gMin;
            }
        }
        ACT *pact = (ACT *)pgun->pact;
        VectorHolder angles;
        angles = VectorHolderFromFloats3(0.0f, -pgun->rad, 0.0f);
        SetAct1Target((LOOKATGOAL *)pact, angles.m_q);
    }

    if (pvehicle->pamb != 0) {
        pvehicle->uVolume = GSmooth__FfffP3SMPPf(pvehicle->uVolume, pvehicle->speedGoal / D_FLT_002C20A4, g_2dded0.dt, &D_002C20A8, 0);
        float uVolume = GClamp(pvehicle->uVolume, 0.2f, 1.0f);
        SetAmbVolume(pvehicle->pamb, uVolume);
        SetAmbPitch(pvehicle->pamb, uVolume * 0.2f);
        if (pvehicle->pamb->cPause > 0)
            ContinueAmb(pvehicle->pamb);
    }
    if (pvehicle->speedGoal != 0.0f || pvehicle->dradYawGoal != 0.0f)
        func_001F5078(pvehicle);
}
