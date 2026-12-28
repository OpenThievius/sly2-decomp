// SPDX-License-Identifier: GPL-3.0-or-later
#include "vehicle.h"

extern "C" void func_001D4CE0(VEHICLE *vehicle, int iammo, int cammoMax, float bias)
{
    VEHICLEAMMO *ammo = vehicle->aammo + iammo;
    ammo->cammoMax = cammoMax;
    ammo->bias = bias;
}
