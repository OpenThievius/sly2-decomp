#include "splicesizes.h"
#include "types.h"

struct SLOTHEAP;
struct SLOTHEAP *CreateSlotheapSwAlign(struct SLOTHEAP *, s32, s32, s32);
extern s32 B_002DD2E0;
extern s32 B_002DD2E4;
extern s32 B_002DD2E8;
extern s32 B_002DD2EC;
extern s32 B_002DD2F0;
extern s32 B_002DD2F4;
extern struct SLOTHEAP B_004520A8;
extern struct SLOTHEAP B_004520D0;
extern struct SLOTHEAP B_004520F8;
extern struct SLOTHEAP B_00452120;
extern struct SLOTHEAP B_00452148;
extern struct SLOTHEAP B_00452170;

void __static_initialization_and_destruction_0(s32 arg0, s32 arg1) {
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 temp_v0_5;
    s32 temp_v0_6;

    if ((arg1 == 0xFFFF) && (arg0 != 0)) {
        temp_v0 = B_002DD2E0 + 1;
        B_002DD2E0 = temp_v0;
        if (temp_v0 == 1) {
            CreateSlotheapSwAlign(&B_004520A8, PAIR_SIZE, 0x2000, 0x10);
        }
        temp_v0_2 = B_002DD2E4 + 1;
        B_002DD2E4 = temp_v0_2;
        if (temp_v0_2 == 1) {
            CreateSlotheapSwAlign(&B_004520D0, VARB_SIZE, 0x800, 0x10);
        }
        temp_v0_3 = B_002DD2E8 + 1;
        B_002DD2E8 = temp_v0_3;
        if (temp_v0_3 == 1) {
            CreateSlotheapSwAlign(&B_004520F8, FRAME_SIZE, 0x200, 0x10);
        }
        temp_v0_4 = B_002DD2EC + 1;
        B_002DD2EC = temp_v0_4;
        if (temp_v0_4 == 1) {
            CreateSlotheapSwAlign(&B_00452120, PROC_SIZE, 0x800, 0x10);
        }
        temp_v0_5 = B_002DD2F0 + 1;
        B_002DD2F0 = temp_v0_5;
        if (temp_v0_5 == 1) {
            CreateSlotheapSwAlign(&B_00452148, SIDEBAG_SIZE, 0xC8, 0x10);
        }
        temp_v0_6 = B_002DD2F4 + 1;
        B_002DD2F4 = temp_v0_6;
        if (temp_v0_6 == 1) {
            CreateSlotheapSwAlign(&B_00452170, METHOD_SIZE, 0x100, 0x10);
        }
    }
}
