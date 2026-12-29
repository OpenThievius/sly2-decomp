// SPDX-License-Identifier: GPL-3.0-or-later
#include "vehicle.h"

extern "C" void SetVehicleAmmoType(VEHICLE *vehicle, int iammo, int cammoMax, float bias)
{
    VEHICLEAMMO *ammo = vehicle->aammo + iammo;
    ammo->cammoMax = cammoMax;
    ammo->bias = bias;
}
