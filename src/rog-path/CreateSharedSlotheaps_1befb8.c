/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "slotheaps.h"
#include "splicesizes.h"
#include "types.h"

typedef struct SLOTHEAP SLOTHEAP;

extern s32 g_cinitSlotheapPair;
extern s32 g_cinitSlotheapVarb;
extern s32 g_cinitSlotheapFrame;
extern s32 g_cinitSlotheapProc;
extern s32 g_cinitSlotheapSidebag;
extern s32 g_cinitSlotheapMethod;

void CreateSharedSlotheaps_1befb8(s32 initializeP, s32 priority) {
    s32 count0;
    s32 count1;
    s32 count2;
    s32 count3;
    s32 count4;
    s32 count5;

    if ((priority == 0xFFFF) && (initializeP != 0)) {
        count0 = g_cinitSlotheapPair + 1;
        g_cinitSlotheapPair = count0;
        if (count0 == 1) {
            CreateSlotheapSwAlign(&g_slotheapPair, PAIR_SIZE, 0x2000, 0x10);
        }
        count1 = g_cinitSlotheapVarb + 1;
        g_cinitSlotheapVarb = count1;
        if (count1 == 1) {
            CreateSlotheapSwAlign(&g_slotheapVarb, VARB_SIZE, 0x800, 0x10);
        }
        count2 = g_cinitSlotheapFrame + 1;
        g_cinitSlotheapFrame = count2;
        if (count2 == 1) {
            CreateSlotheapSwAlign(&g_slotheapFrame, FRAME_SIZE, 0x200, 0x10);
        }
        count3 = g_cinitSlotheapProc + 1;
        g_cinitSlotheapProc = count3;
        if (count3 == 1) {
            CreateSlotheapSwAlign(&g_slotheapProc, PROC_SIZE, 0x800, 0x10);
        }
        count4 = g_cinitSlotheapSidebag + 1;
        g_cinitSlotheapSidebag = count4;
        if (count4 == 1) {
            CreateSlotheapSwAlign(&g_slotheapSidebag, SIDEBAG_SIZE, 0xC8, 0x10);
        }
        count5 = g_cinitSlotheapMethod + 1;
        g_cinitSlotheapMethod = count5;
        if (count5 == 1) {
            CreateSlotheapSwAlign(&g_slotheapMethod, METHOD_SIZE, 0x100, 0x10);
        }
    }
}
