/* SPDX-License-Identifier: GPL-3.0-or-later */
/* The part of a static initialiser that sets up the heaps of Splice's nodes: every file that uses them counts itself in, and the
   first one creates each heap. C and C++. */
#ifndef SLY2_NODEHEAPS_H
#define SLY2_NODEHEAPS_H
#include "slotheaps.h"
#include "splicesizes.h"

#ifdef __cplusplus
extern "C" {
#endif
/* how many files use each heap */
extern s32 g_cinitSlotheapPair, g_cinitSlotheapVarb, g_cinitSlotheapFrame, g_cinitSlotheapProc, g_cinitSlotheapSidebag, g_cinitSlotheapMethod;
#ifdef __cplusplus
}
#endif

static inline void UseNodeSlotheaps(void)
{
    if (++g_cinitSlotheapPair == 1)
        CreateSlotheapSwAlign(&g_slotheapPair, PAIR_SIZE, 0x2000, 0x10);
    if (++g_cinitSlotheapVarb == 1)
        CreateSlotheapSwAlign(&g_slotheapVarb, VARB_SIZE, 0x800, 0x10);
    if (++g_cinitSlotheapFrame == 1)
        CreateSlotheapSwAlign(&g_slotheapFrame, FRAME_SIZE, 0x200, 0x10);
    if (++g_cinitSlotheapProc == 1)
        CreateSlotheapSwAlign(&g_slotheapProc, PROC_SIZE, 0x800, 0x10);
    if (++g_cinitSlotheapSidebag == 1)
        CreateSlotheapSwAlign(&g_slotheapSidebag, SIDEBAG_SIZE, 0xC8, 0x10);
    if (++g_cinitSlotheapMethod == 1)
        CreateSlotheapSwAlign(&g_slotheapMethod, METHOD_SIZE, 0x100, 0x10);
}
#endif
