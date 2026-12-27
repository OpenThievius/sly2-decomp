#include "sly2.h"
#include "bytes8.h"
#include "vehiclegun.h"
extern "C" const BYTES8 D_002C2218;
extern "C" const BYTES8 D_002C2220;
extern "C" const VECTOR D_002C2230;
extern "C" const BYTES8 D_002C2240;

void InitVehicleGun(VEHICLEGUN *gun, VEHICLE *pvehicle)
{
    gun->pvehicle = pvehicle;
    gun->field_0x40 = D_002C2218;
    gun->field_0x48 = D_002C2220;
    gun->field_0x50 = D_002C2230;
    gun->field_0x60 = D_002C2240;
    gun->gravity = -1750.0f;
    gun->lmEngage.gMin = 200.0f;
    gun->lmEngage.gMax = 400.0f;
    gun->lmKeep.gMax = 500.0f;
    gun->lmReload.gMin = 1.0f;
    gun->lmKeep.gMin = 0.0f;
    gun->lmReload.gMax = 1.5f;
}
