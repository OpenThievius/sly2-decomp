// SPDX-License-Identifier: GPL-3.0-or-later
#include "pairhandle.h"
extern "C" void __builtin_delete(void *);

/* Drops the handle's reference and frees the pair, and the rest of its list, with the last one. */
void CPairPtr_Destructor(CPair **ppair, int flags)
{
    CPair *pair = *ppair;
    if (pair != 0) {
        if (--pair->cref == 0) {
            CPairPtr_Destructor(&pair->next, 2);
            pair->ref.Decref();
            UnlinkPairNode(pair);
            FreeSlotheapPv(&g_slotheapPair, pair);
        }
    }
    if (flags & 1)
        __builtin_delete(ppair);
}
