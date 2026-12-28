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
#include "vectorquad.h"
#include "act.h"

struct VOLUME;
extern "C" {
struct LO;
s128 PosLoWorld(LO *plo);
MATRIX4 *PmatLoWorld(LO *plo);
VEHICLEGUN *PgunFindActiveVehicleGun(VEHICLE *);
LO *PloFindVehicleAmmoPickup(VEHICLE *);
int FCheckLm__FP2LMf(LM *, float);
void SetVehicleAiState(struct VEHICLE *vehicle, s32 aiState);
float acosf(float);
float atan2f(float, float);
MATRIX3Q LoadRotateMatrixRad(QW axis, float rad);
s32 ClsgClipEdgeToPathzone(struct PATHZONE *pzone, QW posStart, QW posEnd, s32 mode, void *plsg, s32 clsgMax);
void MeasureCrv(CRV *);
void SetVehiclePathCrvHeight(VEHICLE *);
void SteerVehicleAlongPath(VEHICLE *);
int FFindPathzoneCrv(PATHZONE *, QW, QW, CRV *);
int FVolumeContainsPoint(VOLUME *, QW);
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

/* `vector` made `sLength` long; `fallback` stands for its direction when it is shorter than 0.0001 */
static inline QW ScaleToLength(const float &sLength, QW vector, const QW &fallback)
{
    VECTORQUAD stored;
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
    CRV *pcrv = vehicle->pcrv;
    if (pcrv->ccv < 2 || 50.0f < LaneX(SqrtX(SquaredLengthXy(VectorSub(pcrv->apos[pcrv->ccv - 1], posEnd))))) {
        FFindPathzoneCrv(vehicle->ppathzone, posStart, posEnd, pcrv);
        SetVehiclePathCrvHeight(vehicle);
    }
}

extern "C" void UpdateVehicleAi(VEHICLE *vehicle)
{
    QW posSelf = PosLoWorld(vehicle);
    QW posTarget = PosLoWorld(vehicle->ploTarget);
    QW toTarget = VectorSub(posTarget, posSelf);
    float sTarget = LaneX(SqrtX(SquaredLengthXy(toTarget)));

    vehicle->pgunActive = PgunFindActiveVehicleGun(vehicle);
    if (vehicle->pgunActive == 0)
        vehicle->ploChase = PloFindVehicleAmmoPickup(vehicle);
    else
        vehicle->ploChase = 0;

    int aiState;
    do {
        aiState = vehicle->aiState;
        switch (aiState) {
        case VEHICLEAI_Decide:
            if (vehicle->pgunActive != 0) {
                if (FCheckLm__FP2LMf(&vehicle->pgunActive->lmEngage, sTarget))
                    SetVehicleAiState(vehicle, VEHICLEAI_Attack);
            } else if (vehicle->ploChase != 0) {
                SetVehicleAiState(vehicle, VEHICLEAI_Collect);
            } else {
                SetVehicleAiState(vehicle, VEHICLEAI_Flee);
            }
            break;
        case VEHICLEAI_Attack:
            if (vehicle->pgunActive == 0 || !FCheckLm__FP2LMf(&vehicle->pgunActive->lmKeep, sTarget))
                SetVehicleAiState(vehicle, VEHICLEAI_Decide);
            break;
        case VEHICLEAI_Collect:
            if (vehicle->ploChase == 0)
                SetVehicleAiState(vehicle, VEHICLEAI_Decide);
            break;
        case VEHICLEAI_Flee:
            if (vehicle->pgunActive != 0 || vehicle->ploChase != 0)
                SetVehicleAiState(vehicle, VEHICLEAI_Decide);
            break;
        }
    } while (aiState != vehicle->aiState);

    switch (vehicle->aiState) {
    case VEHICLEAI_Decide: {
        float sStandoff = vehicle->pgunActive->sStandoff;
        float radOffset = acosf(sStandoff / GMax(sStandoff * g_2c20e8, sTarget));
        QW posGoal;
        QW offset = ScaleToLength(vehicle->pgunActive->sStandoff, VectorSub(posSelf, posTarget), g_2a2da0);
        switch (vehicle->pgunActive->mode) {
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
        if (ClsgClipEdgeToPathzone(vehicle->ppathzone, posSelf, posGoal, 4, alsg, 2) == 1 && alsg[0].as[0] == 0.0f && alsg[0].as[1] == 1.0f) {
            vehicle->pcrv->apos[0] = posSelf;
            vehicle->pcrv->apos[1] = posGoal;
            vehicle->pcrv->ccv = 2;
            MeasureCrv(vehicle->pcrv);
            SetVehiclePathCrvHeight(vehicle);
        } else {
            RefreshVehiclePath(vehicle, posSelf, posTarget);
        }
        SteerVehicleAlongPath(vehicle);
        vehicle->aim = vehicle->heading;
        break;
    }
    case VEHICLEAI_Attack: {
        vehicle->headingGoal = vehicle->heading;
        vehicle->speedGoal = 0.0f;
        vehicle->aim = RadHeading(toTarget);
        if (vehicle->tFireNext < g_2dded0.t) {
            VEHICLEGUN *gun = PgunFindActiveVehicleGun(vehicle);
            if (gun != 0) {
                if (gun->pxf != 0) {
                    MATRIX3Q mat = *(MATRIX3Q *)PmatLoWorld(gun->ploMuzzle);
                    float radMuzzle = atan2f(((VECTOR *)&mat.row[0])->y, ((VECTOR *)&mat.row[0])->x);
                    QW dof = GetXfDofValue(gun->pxf, &gun->pxf->mat);
                    float radError = __builtin_fabsf(RadNormalize__Ff(radMuzzle - vehicle->aim));
                    float radElevation = LaneZInGeneralRegister(dof) - ((VECTOR *)&((ACTVAL *)gun->pact)->posGoal)->z;
                    if (radError < g_2c20ec && __builtin_fabsf(radElevation) < g_2c20f0)
                        ;
                    else
                        break;
                }
                SetSmaGoal__FP3SMA3OID(gun->sma, 0x68);
                float tNow = g_2dded0.t;
                vehicle->tFireNext = tNow + GRandInRange(1.0f, 1.5f);
            }
        }
        break;
    }
    case VEHICLEAI_Collect:
        RefreshVehiclePath(vehicle, posSelf, PosLoWorld(vehicle->ploChase));
        SteerVehicleAlongPath(vehicle);
        vehicle->aim = vehicle->heading;
        break;
    case VEHICLEAI_Flee:
        vehicle->headingGoal = atan2f(-LaneYInGeneralRegister(toTarget), -LaneXMoved(toTarget));
        vehicle->speedGoal = vehicle->speedMax * 0.85f;
        vehicle->aim = vehicle->heading;
        break;
    }

    if (g_2dded0.t > vehicle->tFireNext) {
        for (int igun = 0; igun < vehicle->cgun; igun++) {
            VEHICLEGUN *gun = vehicle->apgun[igun];
            if (!FVehicleGunHasAmmo(gun))
                continue;
            if (gun->ploZone != 0 && !FVolumeContainsPoint((VOLUME *)gun->ploZone, posTarget))
                continue;
            if (gun->lmEngage.gMax > 0.0f && vehicle->aiState != VEHICLEAI_Attack)
                continue;
            if (gun->pxf != 0) {
                MATRIX3Q mat = *(MATRIX3Q *)PmatLoWorld(gun->ploMuzzle);
                float radMuzzle = atan2f(((VECTOR *)&mat.row[0])->y, ((VECTOR *)&mat.row[0])->x);
                QW dof = GetXfDofValue(gun->pxf, &gun->pxf->mat);
                float radError = __builtin_fabsf(RadNormalize__Ff(radMuzzle - vehicle->aim));
                float radElevation = LaneZInGeneralRegister(dof) - ((VECTOR *)&((ACTVAL *)gun->pact)->posGoal)->z;
                if (g_2c20f4 < radError || g_2c20f8 < __builtin_fabsf(radElevation))
                    continue;
            }
            SetSmaGoal__FP3SMA3OID(gun->sma, 0x68);
            float tNow = g_2dded0.t;
            vehicle->tFireNext = tNow + GRandInRange(gun->lmReload.gMin, gun->lmReload.gMax);
        }
    }
}
