/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "sw.h"
#include "crefboxes.h"
#include "lo.h"
extern SW B_003DD490;
extern "C" {

/* gives an object that has none a root slot */
void func_001A53A0(LO *plo) {
    if (plo->prootEntry == 0) {
        LO **pproot = (LO **)PvAllocSlotheapImpl(&B_003DD490.slotheapRoot);
        plo->prootEntry = pproot;
        *pproot = plo;
    }
}
}
