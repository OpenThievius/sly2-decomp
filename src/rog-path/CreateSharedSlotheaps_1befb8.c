/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "splicesizes.h"
#include "types.h"

typedef struct SLOTHEAP SLOTHEAP;

struct SLOTHEAP *CreateSlotheapSwAlign(struct SLOTHEAP *pslotheap, s32 cb, s32 cslot, s32 cbAlign);
extern s32 B_002DD2E0;
extern s32 B_002DD2E4;
extern s32 B_002DD2E8;
extern s32 B_002DD2EC;
extern s32 B_002DD2F0;
extern s32 B_002DD2F4;
extern SLOTHEAP B_004520A8;
extern SLOTHEAP B_004520D0;
extern SLOTHEAP B_004520F8;
extern SLOTHEAP B_00452120;
extern SLOTHEAP B_00452148;
extern SLOTHEAP B_00452170;

void CreateSharedSlotheaps_1befb8(s32 initializeP, s32 priority) {
    s32 count0;
    s32 count1;
    s32 count2;
    s32 count3;
    s32 count4;
    s32 count5;

    if ((priority == 0xFFFF) && (initializeP != 0)) {
        count0 = B_002DD2E0 + 1;
        B_002DD2E0 = count0;
        if (count0 == 1) {
            CreateSlotheapSwAlign(&B_004520A8, PAIR_SIZE, 0x2000, 0x10);
        }
        count1 = B_002DD2E4 + 1;
        B_002DD2E4 = count1;
        if (count1 == 1) {
            CreateSlotheapSwAlign(&B_004520D0, VARB_SIZE, 0x800, 0x10);
        }
        count2 = B_002DD2E8 + 1;
        B_002DD2E8 = count2;
        if (count2 == 1) {
            CreateSlotheapSwAlign(&B_004520F8, FRAME_SIZE, 0x200, 0x10);
        }
        count3 = B_002DD2EC + 1;
        B_002DD2EC = count3;
        if (count3 == 1) {
            CreateSlotheapSwAlign(&B_00452120, PROC_SIZE, 0x800, 0x10);
        }
        count4 = B_002DD2F0 + 1;
        B_002DD2F0 = count4;
        if (count4 == 1) {
            CreateSlotheapSwAlign(&B_00452148, SIDEBAG_SIZE, 0xC8, 0x10);
        }
        count5 = B_002DD2F4 + 1;
        B_002DD2F4 = count5;
        if (count5 == 1) {
            CreateSlotheapSwAlign(&B_00452170, METHOD_SIZE, 0x100, 0x10);
        }
    }
}
