#include "types.h"
#include "ammopickup.h"
#include "vehicle.h"
// SPDX-License-Identifier: GPL-3.0-or-later
extern "C" void SetAmmopickupState(AMMOPICKUP *, int);
extern "C" void func_001D3FF0(VEHICLE *vehicle, AMMOPICKUP *pickup)
{
    if (pickup->state == 2) return;
    int amount = pickup->cammo;
    VEHICLEAMMO *slot = &vehicle->aammo[pickup->iammo];
    int sum = slot->cammo + amount;
    int maximum = slot->ammoType;
    slot->cammo = maximum < sum ? maximum : sum;
    SetAmmopickupState(pickup, 2);
}
