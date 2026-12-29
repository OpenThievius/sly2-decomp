#include "sly2.h"
#include "vehicle.h"

/* the type InitVehicle's symbol names */
struct VEH : VEHICLE {};

struct PO;
extern "C" void InitPo(PO *ppo);
extern "C" void InitVehicle(VEH *vehicle)
{
    InitPo(vehicle);
    CLQ *pclqAccel = &vehicle->clqAccel;
    vehicle->speedMax = 500.0f;
    vehicle->state = VEHICLESTATE_None;
    pclqAccel->g0 = 1500.0f;
    pclqAccel->g1 = -1000.0f;
    pclqAccel->g2 = 0.0f;
    vehicle->sfxid = -1;
    vehicle->lmAccel.gMax = 1500.0f;
    vehicle->accelBrake = 2500.0f;
    vehicle->gripLateral = 1.0f;
    vehicle->hpMax = 100;
    vehicle->aammo[2].cammoMax = 30;
    vehicle->aammo[1].cammoMax = 30;
    vehicle->aammo[0].cammoMax = 30;
    vehicle->lmAccel.gMin = 0.0f;
}
