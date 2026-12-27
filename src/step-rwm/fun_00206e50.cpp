// SPDX-License-Identifier: GPL-3.0-or-later
#include "stepguard.h"
#include "goals.h"
extern "C" {
void RemoveGuardIgnoredClass(STEPGUARD *, s32);
extern s32 D_002C3D10[5];

void func_00206E50(STEPGUARD *pguard) {
    for (u32 icid = 0; icid < 5U; icid++)
        RemoveGuardIgnoredClass(pguard, D_002C3D10[icid]);
}

}
