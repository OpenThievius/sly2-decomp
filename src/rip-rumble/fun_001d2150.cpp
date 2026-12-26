#include "sly2.h"
#include "joy.h"
#include "vehicle.h"
#include "vehiclegun.h"
enum OID { OID_NONE };
extern "C" int FVehicleGunHasAmmo(VEHICLEGUN *);
extern "C" int FButtonPressedWithin(JOY *, int, float);
void SetSmaGoal(SMA *, OID);

void func_001D2150(VEHICLE *vehicle)
{
    JOY *joy = vehicle->pjoy;
    float stick = joy->radStick;
    vehicle->headingGoal = stick;
    if ((joy->grfbtn & 0x40) != 0) {
        vehicle->speedGoal = vehicle->speedMax;
        vehicle->aim = vehicle->heading;
    } else {
        vehicle->aim = stick;
        vehicle->speedGoal = 0.0f;
    }
    for (int index = 0; index < vehicle->cgun; index++) {
        VEHICLEGUN *gun = vehicle->apgun[index];
        if (!FVehicleGunHasAmmo(gun))
            continue;
        if ((vehicle->pjoy->grfbtn & gun->heldMask) != 0)
            SetSmaGoal(gun->sma, (OID)0x67);
        else if (FButtonPressedWithin(vehicle->pjoy, gun->pressedMask, 0.0f))
            SetSmaGoal(gun->sma, (OID)0x68);
    }
}
