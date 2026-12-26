#include "sly2.h"
#include "vehicle.h"
#include "vehiclegun.h"
extern "C" int FVehicleGunHasAmmo(VEHICLEGUN *);
VEHICLEGUN *func_001D2240(VEHICLE *vehicle)
{
    for (int igun = 0; igun < vehicle->cgun; igun++) {
        VEHICLEGUN *gun = vehicle->apgun[igun];
        if (FVehicleGunHasAmmo(gun) && gun->mode != 4)
            return gun;
    }
    return 0;
}
