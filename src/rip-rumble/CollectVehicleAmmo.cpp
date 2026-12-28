// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "ammopickup.h"
#include "vehicle.h"
extern "C" void SetAmmopickupState(AMMOPICKUP *, int);
extern "C" void CollectVehicleAmmo(VEHICLE *vehicle, AMMOPICKUP *pickup)
{
    if (pickup->state == 2) return;
    int amount = pickup->cammo;
    VEHICLEAMMO *slot = &vehicle->aammo[pickup->iammo];
    int sum = slot->cammo + amount;
    int maximum = slot->cammoMax;
    slot->cammo = maximum < sum ? maximum : sum;
    SetAmmopickupState(pickup, 2);
}
