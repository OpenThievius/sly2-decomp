#include "splicesizes.h"
#include "types.h"

struct SLOTHEAP *CreateSlotheapSwAlign(struct SLOTHEAP *pslotheap, s32 cb, s32 cslot, s32 cbAlign);
extern s32 B_002DD2E0;
extern s32 B_002DD2E4;
extern s32 B_002DD2E8;
extern s32 B_002DD2EC;
extern s32 B_002DD2F0;
extern s32 B_002DD2F4;
extern s32 B_004520A8;
extern s32 B_004520D0;
extern s32 B_004520F8;
extern s32 B_00452120;
extern s32 B_00452148;
extern s32 B_00452170;

void func_0014CE88(s32 arg0, s32 arg1) {
    s32 count;

    if ((arg1 == 0xFFFF) && (arg0 != 0)) {
        count = B_002DD2E0 + 1;
        B_002DD2E0 = count;
        if (count == 1) {
            CreateSlotheapSwAlign((struct SLOTHEAP *)&B_004520A8, PAIR_SIZE, 0x2000, 0x10);
        }
        count = B_002DD2E4 + 1;
        B_002DD2E4 = count;
        if (count == 1) {
            CreateSlotheapSwAlign((struct SLOTHEAP *)&B_004520D0, VARB_SIZE, 0x800, 0x10);
        }
        count = B_002DD2E8 + 1;
        B_002DD2E8 = count;
        if (count == 1) {
            CreateSlotheapSwAlign((struct SLOTHEAP *)&B_004520F8, FRAME_SIZE, 0x200, 0x10);
        }
        count = B_002DD2EC + 1;
        B_002DD2EC = count;
        if (count == 1) {
            CreateSlotheapSwAlign((struct SLOTHEAP *)&B_00452120, PROC_SIZE, 0x800, 0x10);
        }
        count = B_002DD2F0 + 1;
        B_002DD2F0 = count;
        if (count == 1) {
            CreateSlotheapSwAlign((struct SLOTHEAP *)&B_00452148, SIDEBAG_SIZE, 0xC8, 0x10);
        }
        count = B_002DD2F4 + 1;
        B_002DD2F4 = count;
        if (count == 1) {
            CreateSlotheapSwAlign((struct SLOTHEAP *)&B_00452170, METHOD_SIZE, 0x100, 0x10);
        }
    }
}
