// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "refsplice.h"
struct VEHICLE;
extern "C" s32 func_001D4D00(struct VEHICLE *vehicle, s32 index);

extern "C" CRef RefCAmmoVehicle(VEHICLE *vehicle, int count, CRef *args)
{
    int aotyp[1] = {0x1065};
    int gunIndex;
    CRef ref = RefSetArgsFromSplice(1, args, aotyp, &gunIndex);
    ref.SetS32(func_001D4D00(vehicle, gunIndex));
    return ref;
}
