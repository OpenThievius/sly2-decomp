/* SPDX-License-Identifier: GPL-3.0-or-later */
/* A counted pointer to a CPair that is released by hand, for the built-ins that release their handles separately in each arm of their end, where
   PairHandle's destructor (pairhandle.h) does not fit. C++ only. */
#ifndef SLY2_MANUALPAIRHANDLE_H
#define SLY2_MANUALPAIRHANDLE_H
#include "pairhandle.h"

struct ManualPairHandle {
    CPair *p;
    ManualPairHandle() {}
    ManualPairHandle(const ManualPairHandle &); /* declared, never defined, as PairHandle's */
};

/* Drops one reference on a pair and frees it on the last. */
static inline void ReleasePair(CPair *held)
{
    if (held) {
        if (--held->cref == 0) {
            CPairPtr_Destructor(&held->next, 2);
            held->ref.Decref();
            UnlinkPairNode(held);
            FreeSlotheapPv(&g_slotheapPair, held);
        }
    }
}

#endif
