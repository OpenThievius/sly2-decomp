/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "sw.h"
#include "crefboxes.h"
#include "lo.h"
extern SW B_003DD490;
extern "C" {

void func_001A53A0(LO *plo) {
    LO **pproot;

    if (plo->prootEntry == 0) {
        pproot = (LO **)PvAllocSlotheapImpl(&B_003DD490.slotheapRoot);
        plo->prootEntry = pproot;
        *pproot = plo;
    }
}
}
