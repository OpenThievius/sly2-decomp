// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "stepguard.h"
void *memmove(void *, const void *, unsigned int);
extern "C" void RemoveGuardClassFilter(STEPGUARD *guard, int cid)
{
    for (int index = 0; index < guard->cclassFilter; index++) {
        int *list = guard->aclassFilter;
        if (list[index] == cid) {
            memmove(&list[index], &list[index + 1], (guard->cclassFilter - index) * sizeof(int) - sizeof(int));
            guard->cclassFilter -= 1;
        }
    }
}
