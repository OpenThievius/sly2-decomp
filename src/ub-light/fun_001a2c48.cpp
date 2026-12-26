// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
extern "C" {
struct INTPAIR { s32 first; s32 second; };

/* the entries of D_002BFBD0: PAL has one more */
#ifdef VERSION_EU
#define C_PAIR 8U
#else
#define C_PAIR 7U
#endif

extern u32 B_002E1E58;
extern INTPAIR D_002BFBD0[];

void func_001A2C48(s32 *pfirst, s32 *psecond) {
    INTPAIR *pentry;

    if (B_002E1E58 >= C_PAIR) {
        B_002E1E58 = 0;
    }
    pentry = &D_002BFBD0[B_002E1E58];
    if (pfirst != 0) {
        *pfirst = pentry->first;
    }
    if (psecond != 0) {
        *psecond = pentry->second;
    }
}

}
