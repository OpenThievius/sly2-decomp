/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "slotheaps.h"
#include "splicesizes.h"
#include "types.h"


extern s32 g_cinitSlotheapPair;
extern s32 g_cinitSlotheapVarb;
extern s32 g_cinitSlotheapFrame;
extern s32 g_cinitSlotheapProc;
extern s32 g_cinitSlotheapSidebag;
extern s32 g_cinitSlotheapMethod;

/* each slot heap is created by the first translation unit's initialiser that counts it */
void aseg__static_initialization_and_destruction_0(s32 fInit, s32 priority) {
    if ((priority == 0xFFFF) && (fInit != 0)) {
        if (++g_cinitSlotheapPair == 1) {
            CreateSlotheapSwAlign(&g_slotheapPair, PAIR_SIZE, 0x2000, 0x10);
        }
        if (++g_cinitSlotheapVarb == 1) {
            CreateSlotheapSwAlign(&g_slotheapVarb, VARB_SIZE, 0x800, 0x10);
        }
        if (++g_cinitSlotheapFrame == 1) {
            CreateSlotheapSwAlign(&g_slotheapFrame, FRAME_SIZE, 0x200, 0x10);
        }
        if (++g_cinitSlotheapProc == 1) {
            CreateSlotheapSwAlign(&g_slotheapProc, PROC_SIZE, 0x800, 0x10);
        }
        if (++g_cinitSlotheapSidebag == 1) {
            CreateSlotheapSwAlign(&g_slotheapSidebag, SIDEBAG_SIZE, 0xC8, 0x10);
        }
        if (++g_cinitSlotheapMethod == 1) {
            CreateSlotheapSwAlign(&g_slotheapMethod, METHOD_SIZE, 0x100, 0x10);
        }
    }
}
