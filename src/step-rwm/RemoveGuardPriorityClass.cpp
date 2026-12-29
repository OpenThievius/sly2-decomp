// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "stepguard.h"
void *memmove(void *, const void *, unsigned int);
extern "C" void RemoveGuardPriorityClass(STEPGUARD *guard, int cid)
{
    for (int index = 0; index < guard->cgroup; index++) {
        int *list = guard->agroup;
        if (list[index] == cid) {
            memmove(&list[index], &list[index + 1], (guard->cgroup - index) * sizeof(int) - sizeof(int));
            guard->cgroup -= 1;
        }
    }
}
