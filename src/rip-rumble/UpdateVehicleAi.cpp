// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "vehicle.h"
#include "vehiclegun.h"
#include "crv.h"
#include "lm.h"
#include "lsg.h"
#include "clock.h"
#include "xf.h"
#include "matrix3q.h"
#include "pathzone.h"
#include "ps2inline.h"
#include "vu0inline.h"

/* the driving words of a VEHICLE past the shared type's fields (vehicle.h): a local view */
struct VEHICLEPILOT {
    u8 unknown_0x0[0x540];
    /* 0x540 */ f32 heading;
    /* 0x544 */ f32 headingGoal;
    u8 unknown_0x548[0x4];
    /* 0x54C */ f32 aim;
    /* 0x550 */ f32 speedGoal;
    u8 unknown_0x554[0x50];
    /* 0x5A4 */ LO *ploTarget;
    /* 0x5A8 */ PATHZONE *ppathzone;
    /* 0x5AC */ CRV *pcrv;
    /* 0x5B0 */ f32 sPath;
    /* 0x5B4 */ f32 tFireNext;
    /* 0x5B8 */ LO *ploChase;
    /* 0x5BC */ VEHICLEGUN *pgunActive;
};
#define PILOT(vehicle) ((VEHICLEPILOT *)(vehicle))

/* what the gun's elevation is measured against */
struct GUNELEVATION {
    u8 unknown_0x0[0x28];
    /* 0x28 */ f32 rad;
};

/* the aiming words of a VEHICLEGUN (vehiclegun.h): a local view */
struct VEHICLEGUNAIM {
    u8 unknown_0x0[0x30];
    /* 0x30 */ XF *pxf;
    /* 0x34 */ GUNELEVATION *pelevation;
    u8 unknown_0x38[0x4];
    /* 0x3C */ LO *ploMuzzle;
    u8 unknown_0x40[0x3C];
    /* 0x7C */ f32 sStandoff;
    /* 0x80 */ s32 approach;
    /* 0x84 */ LO *ploZone;
    /* 0x88 */ LM lmEngage;
    /* 0x90 */ LM lmKeep;
    /* 0x98 */ LM lmReload;
};
#define AIM(gun) ((VEHICLEGUNAIM *)(gun))

extern "C" {
QW PosLoWorld(LO *);
MATRIX3Q *PmatLoWorld(LO *);
VEHICLEGUN *func_001D2240(VEHICLE *);
LO *func_001D22D0(VEHICLE *);
int FCheckLm__FP2LMf(LM *, float);
void SetVehicleAiState(VEHICLE *, s32);
float acosf(float);
float atan2f(float, float);
MATRIX3Q LoadRotateMatrixRad(QW axis, float rad);
int ClsgClipEdgeToPathzone(PATHZONE *, QW, QW, int, LSG *, int);
void MeasureCrv(CRV *);
void func_001D2420(VEHICLE *);
void func_001D2490(VEHICLE *);
int FFindPathzoneCrv(PATHZONE *, QW, QW, CRV *);
int FVehicleGunHasAmmo(VEHICLEGUN *);
int func_00227C90(LO *, QW);
QW GetXfDofValue(XF *, MATRIX4 *);
float RadNormalize__Ff(float);
void SetSmaGoal__FP3SMA3OID(SMA *, int);
float GRandInRange(float, float);
extern QW g_2a2dc0, g_2a2da0;
extern float g_2c20e8, g_2c20ec, g_2c20f0, g_2c20f4, g_2c20f8;
}

#ifdef __mips__
static inline float GMax(float a, float b) { return a >? b; }
#else
static inline float GMax(float a, float b) { return a > b ? a : b; } /* host: GCC 2.95 has no >? on clang */
#endif

/* a quadword and the vector it holds */
union VU_SCALE { QW q; VECTOR v; };

/* `vector` made `sLength` long; `fallback` stands for its direction when it is shorter than 0.0001 */
static inline QW ScaleToLength(const float &sLength, QW vector, const QW &fallback)
{
    VU_SCALE stored;
    QW scale = stored.q = VectorFromMemory(sLength);
    QW length = SqrtX(SquaredLength(vector));
    QW substitute = fallback;
    if (LaneX(length) < 0.0001f)
        length = substitute;
    else
        length = ScaleByReciprocalX(vector, length);
    return VectorScaleX(length, scale);
}

/* the heading of a vector in the xy plane */
static inline float RadHeading(QW vector)
{
    float x = LaneXMoved(vector);
    float y = LaneYInGeneralRegister(vector);
    return atan2f(y, x);
}

/* a new path from posStart to posEnd when the current one is empty or ends more than 50 from posEnd */
static inline void RefreshVehiclePath(VEHICLE *vehicle, QW posStart, QW posEnd)
{
    CRV *pcrv = PILOT(vehicle)->pcrv;
    if (pcrv->ccv < 2 || 50.0f < LaneX(SqrtX(SquaredLengthXy(VectorSub(pcrv->apos[pcrv->ccv - 1], posEnd))))) {
        FFindPathzoneCrv(PILOT(vehicle)->ppathzone, posStart, posEnd, pcrv);
        func_001D2420(vehicle);
    }
}

extern "C" void UpdateVehicleAi(VEHICLE *vehicle)
{
    QW posSelf = PosLoWorld(vehicle);
    QW posTarget = PosLoWorld(PILOT(vehicle)->ploTarget);
    QW toTarget = VectorSub(posTarget, posSelf);
    float sTarget = LaneX(SqrtX(SquaredLengthXy(toTarget)));

    PILOT(vehicle)->pgunActive = func_001D2240(vehicle);
    if (PILOT(vehicle)->pgunActive == 0)
        PILOT(vehicle)->ploChase = func_001D22D0(vehicle);
    else
        PILOT(vehicle)->ploChase = 0;

    int aiState;
    do {
        aiState = vehicle->aiState;
        switch (aiState) {
        case 0:
            if (PILOT(vehicle)->pgunActive != 0) {
                if (FCheckLm__FP2LMf(&AIM(PILOT(vehicle)->pgunActive)->lmEngage, sTarget))
                    SetVehicleAiState(vehicle, 1);
            } else if (PILOT(vehicle)->ploChase != 0) {
                SetVehicleAiState(vehicle, 2);
            } else {
                SetVehicleAiState(vehicle, 3);
            }
            break;
        case 1:
            if (PILOT(vehicle)->pgunActive == 0 || !FCheckLm__FP2LMf(&AIM(PILOT(vehicle)->pgunActive)->lmKeep, sTarget))
                SetVehicleAiState(vehicle, 0);
            break;
        case 2:
            if (PILOT(vehicle)->ploChase == 0)
                SetVehicleAiState(vehicle, 0);
            break;
        case 3:
            if (PILOT(vehicle)->pgunActive != 0 || PILOT(vehicle)->ploChase != 0)
                SetVehicleAiState(vehicle, 0);
            break;
        }
    } while (aiState != vehicle->aiState);

    switch (vehicle->aiState) {
    case 0: {
        float sStandoff = AIM(PILOT(vehicle)->pgunActive)->sStandoff;
        float radOffset = acosf(sStandoff / GMax(sStandoff * g_2c20e8, sTarget));
        QW posGoal;
        QW offset = ScaleToLength(AIM(PILOT(vehicle)->pgunActive)->sStandoff, VectorSub(posSelf, posTarget), g_2a2da0);
        switch (AIM(PILOT(vehicle)->pgunActive)->approach) {
        case 0:
        case 1:
            posGoal = posTarget;
            break;
        case 2: {
            MATRIX3Q mat = LoadRotateMatrixRad(g_2a2dc0, radOffset);
            posGoal = VectorAdd(posTarget, TransformVectorRowsFirst(offset, mat.row[0], mat.row[1], mat.row[2]));
            break;
        }
        case 3: {
            MATRIX3Q mat = LoadRotateMatrixRad(g_2a2dc0, -radOffset);
            posGoal = VectorAdd(posTarget, TransformVectorRowsFirst(offset, mat.row[0], mat.row[1], mat.row[2]));
            break;
        }
        case 4:
            break;
        }
        LSG alsg[4];
        if (ClsgClipEdgeToPathzone(PILOT(vehicle)->ppathzone, posSelf, posGoal, 4, alsg, 2) == 1 && alsg[0].as[0] == 0.0f && alsg[0].as[1] == 1.0f) {
            PILOT(vehicle)->pcrv->apos[0] = posSelf;
            PILOT(vehicle)->pcrv->apos[1] = posGoal;
            PILOT(vehicle)->pcrv->ccv = 2;
            MeasureCrv(PILOT(vehicle)->pcrv);
            func_001D2420(vehicle);
        } else {
            RefreshVehiclePath(vehicle, posSelf, posTarget);
        }
        func_001D2490(vehicle);
        PILOT(vehicle)->aim = PILOT(vehicle)->heading;
        break;
    }
    case 1: {
        PILOT(vehicle)->headingGoal = PILOT(vehicle)->heading;
        PILOT(vehicle)->speedGoal = 0.0f;
        PILOT(vehicle)->aim = RadHeading(toTarget);
        if (PILOT(vehicle)->tFireNext < g_2dded0.t) {
            VEHICLEGUN *gun = func_001D2240(vehicle);
            if (gun != 0) {
                if (AIM(gun)->pxf != 0) {
                    MATRIX3Q mat = *PmatLoWorld(AIM(gun)->ploMuzzle);
                    float radMuzzle = atan2f(((VECTOR *)&mat.row[0])->y, ((VECTOR *)&mat.row[0])->x);
                    QW dof = GetXfDofValue(AIM(gun)->pxf, &AIM(gun)->pxf->mat);
                    float radError = __builtin_fabsf(RadNormalize__Ff(radMuzzle - PILOT(vehicle)->aim));
                    float radElevation = LaneZInGeneralRegister(dof) - AIM(gun)->pelevation->rad;
                    if (radError < g_2c20ec && __builtin_fabsf(radElevation) < g_2c20f0)
                        ;
                    else
                        break;
                }
                SetSmaGoal__FP3SMA3OID(gun->sma, 0x68);
                float tNow = g_2dded0.t;
                PILOT(vehicle)->tFireNext = tNow + GRandInRange(1.0f, 1.5f);
            }
        }
        break;
    }
    case 2:
        RefreshVehiclePath(vehicle, posSelf, PosLoWorld(PILOT(vehicle)->ploChase));
        func_001D2490(vehicle);
        PILOT(vehicle)->aim = PILOT(vehicle)->heading;
        break;
    case 3:
        PILOT(vehicle)->headingGoal = atan2f(-LaneYInGeneralRegister(toTarget), -LaneXMoved(toTarget));
        PILOT(vehicle)->speedGoal = vehicle->speedMax * 0.85f;
        PILOT(vehicle)->aim = PILOT(vehicle)->heading;
        break;
    }

    if (g_2dded0.t > PILOT(vehicle)->tFireNext) {
        for (int igun = 0; igun < vehicle->cgun; igun++) {
            VEHICLEGUN *gun = vehicle->apgun[igun];
            if (!FVehicleGunHasAmmo(gun))
                continue;
            if (AIM(gun)->ploZone != 0 && !func_00227C90(AIM(gun)->ploZone, posTarget))
                continue;
            if (0.0f < AIM(gun)->lmEngage.gMax && vehicle->aiState != 1)
                continue;
            if (AIM(gun)->pxf != 0) {
                MATRIX3Q mat = *PmatLoWorld(AIM(gun)->ploMuzzle);
                float radMuzzle = atan2f(((VECTOR *)&mat.row[0])->y, ((VECTOR *)&mat.row[0])->x);
                QW dof = GetXfDofValue(AIM(gun)->pxf, &AIM(gun)->pxf->mat);
                float radError = __builtin_fabsf(RadNormalize__Ff(radMuzzle - PILOT(vehicle)->aim));
                float radElevation = LaneZInGeneralRegister(dof) - AIM(gun)->pelevation->rad;
                if (g_2c20f4 < radError || g_2c20f8 < __builtin_fabsf(radElevation))
                    continue;
            }
            SetSmaGoal__FP3SMA3OID(gun->sma, 0x68);
            float tNow = g_2dded0.t;
            PILOT(vehicle)->tFireNext = tNow + GRandInRange(AIM(gun)->lmReload.gMin, AIM(gun)->lmReload.gMax);
        }
    }
}
