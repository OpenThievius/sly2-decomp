// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "stepguard.h"
extern "C" void AddGuardPriorityClass(STEPGUARD *guard, int cid)
{
    unsigned count = guard->cgroup;
    if (count < 3) {
        int *pcid = &guard->agroup[count];
        guard->cgroup = count + 1;
        *pcid = cid;
    }
}
