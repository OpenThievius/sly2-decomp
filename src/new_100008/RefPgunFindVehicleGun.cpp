// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"

struct VEHICLE;
struct VEHICLEGUN;
extern "C" VEHICLEGUN *PgunFindVehicleGun(VEHICLE *pvehicle, int oid);

extern "C" CRef RefPgunFindVehicleGun(VEHICLE *object, int count, CRef *args)
{
    int aotyp[1] = {6};
    int id;
    CRef ref = RefSetArgsFromSplice(1, args, aotyp, &id);
    ref.SetBasic((BASIC *)PgunFindVehicleGun(object, id));
    return ref;
}
