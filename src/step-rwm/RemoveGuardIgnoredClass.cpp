// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "stepguard.h"
void *memmove(void *, const void *, unsigned int);
extern "C" void RemoveGuardIgnoredClass(STEPGUARD *guard, int cid)
{
    for (int index = 0; index < guard->cignoredClass; index++) {
        int *list = guard->aignoredClass;
        if (list[index] == cid) {
            memmove(&list[index], &list[index + 1], (guard->cignoredClass - index) * sizeof(int) - sizeof(int));
            guard->cignoredClass -= 1;
        }
    }
}
