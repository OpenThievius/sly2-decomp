/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "sw.h"
#include "crefboxes.h"
extern SW B_003DD490;
extern "C" {

/* The part of an LO this reads: its root link (lo.h's `proot`, C++ only), a slot that holds the root object. */
struct LOROOTVIEW {
    u8 unknown_0x0[0x14];
    /* 0x14 */ struct LOROOTVIEW **proot;
};


void func_001A53A0(struct LOROOTVIEW *plo) {
    struct LOROOTVIEW **pproot;

    if (plo->proot == 0) {
        pproot = (struct LOROOTVIEW **)PvAllocSlotheapImpl(&B_003DD490.slotheapRoot);
        plo->proot = pproot;
        *pproot = plo;
    }
}
}
