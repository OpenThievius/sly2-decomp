// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "stepguard.h"
extern "C" void AddGuardClassFilter(STEPGUARD *guard, int cid)
{
    unsigned count = guard->cclassFilter;
    if (count < 2) {
        guard->aclassFilter[count] = cid;
        guard->cclassFilter = count + 1;
    }
}
