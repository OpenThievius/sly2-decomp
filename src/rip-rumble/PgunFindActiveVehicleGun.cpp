#include "sly2.h"
#include "vehicle.h"
#include "vehiclegun.h"
extern "C" VEHICLEGUN *PgunFindActiveVehicleGun(VEHICLE *vehicle)
{
    for (int igun = 0; igun < vehicle->cgun; igun++) {
        VEHICLEGUN *gun = vehicle->apgun[igun];
        if (FVehicleGunHasAmmo(gun) && gun->mode != 4)
            return gun;
    }
    return 0;
}
