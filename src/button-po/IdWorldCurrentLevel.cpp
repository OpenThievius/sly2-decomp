// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
extern "C" {
s32 IdCurrentLevel(void);
extern s32 *B_003E1C48; /* one per level row, each read from a byte (LoadLevelTableFromBrx) */
s32 IdWorldCurrentLevel(void) {
    s32 irow = IdCurrentLevel();
    return irow == -1 ? -1 : B_003E1C48[irow];
}
}
