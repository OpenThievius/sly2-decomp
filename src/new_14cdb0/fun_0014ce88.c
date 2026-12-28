#include "slotheaps.h"
#include "splicesizes.h"
#include "types.h"

extern s32 g_cinitSlotheapPair;
extern s32 g_cinitSlotheapVarb;
extern s32 g_cinitSlotheapFrame;
extern s32 g_cinitSlotheapProc;
extern s32 g_cinitSlotheapSidebag;
extern s32 g_cinitSlotheapMethod;

void func_0014CE88(s32 arg0, s32 arg1) {
    s32 count;

    if ((arg1 == 0xFFFF) && (arg0 != 0)) {
        count = g_cinitSlotheapPair + 1;
        g_cinitSlotheapPair = count;
        if (count == 1) {
            CreateSlotheapSwAlign(&g_slotheapPair, PAIR_SIZE, 0x2000, 0x10);
        }
        count = g_cinitSlotheapVarb + 1;
        g_cinitSlotheapVarb = count;
        if (count == 1) {
            CreateSlotheapSwAlign(&g_slotheapVarb, VARB_SIZE, 0x800, 0x10);
        }
        count = g_cinitSlotheapFrame + 1;
        g_cinitSlotheapFrame = count;
        if (count == 1) {
            CreateSlotheapSwAlign(&g_slotheapFrame, FRAME_SIZE, 0x200, 0x10);
        }
        count = g_cinitSlotheapProc + 1;
        g_cinitSlotheapProc = count;
        if (count == 1) {
            CreateSlotheapSwAlign(&g_slotheapProc, PROC_SIZE, 0x800, 0x10);
        }
        count = g_cinitSlotheapSidebag + 1;
        g_cinitSlotheapSidebag = count;
        if (count == 1) {
            CreateSlotheapSwAlign(&g_slotheapSidebag, SIDEBAG_SIZE, 0xC8, 0x10);
        }
        count = g_cinitSlotheapMethod + 1;
        g_cinitSlotheapMethod = count;
        if (count == 1) {
            CreateSlotheapSwAlign(&g_slotheapMethod, METHOD_SIZE, 0x100, 0x10);
        }
    }
}
