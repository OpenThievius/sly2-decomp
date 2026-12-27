// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"

/* only the field this function reads: a pointer to an int it tests */
struct UBG {
    u8 unknown_0x0[0x10];
    s32 *pcount;
};

extern "C" void func_801A0B40(void *p, int state);

void UpdateUbgSgs__FP3UBG(UBG *pubg)
{
    if (*pubg->pcount > 0) {
        func_801A0B40(pubg, 0);
    } else {
        func_801A0B40(pubg, 8);
    }
}
