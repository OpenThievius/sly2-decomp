// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
extern "C" {
s32 IdCurrentLevel(void);
extern s32 *B_003E1C44; /* the episode of each level row */
s32 IEpisodeCurrent(void) {
    s32 irow = IdCurrentLevel();
    if (irow == -1) {
        return -1;
    }
    return B_003E1C44[irow];
}
}
