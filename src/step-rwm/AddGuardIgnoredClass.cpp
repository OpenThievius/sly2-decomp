// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "stepguard.h"
extern "C" void AddGuardIgnoredClass(STEPGUARD *guard, int cid)
{
    unsigned count = guard->cignoredClass;
    if (count < 5) {
        guard->aignoredClass[count] = cid;
        guard->cignoredClass = count + 1;
    }
}
