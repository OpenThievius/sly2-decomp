// SPDX-License-Identifier: GPL-3.0-or-later
#include "stepguard.h"
#include "goals.h"
extern "C" {
void RemoveGuardIgnoredClass(STEPGUARD *, s32);
extern s32 g_acidGuardSpecial[5];

void RemoveGuardIgnoredSpecialClasses(STEPGUARD *pguard) {
    for (u32 icid = 0; icid < 5U; icid++)
        RemoveGuardIgnoredClass(pguard, g_acidGuardSpecial[icid]);
}

}
