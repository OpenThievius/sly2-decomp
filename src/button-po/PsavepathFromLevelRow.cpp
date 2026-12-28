// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "savevars.h"

extern "C" {
extern SAVEPATH *B_003E1C4C; /* one per level row (LoadLevelTableFromBrx) */

SAVEPATH *PsavepathFromLevelRow(int irow) {
    return B_003E1C4C + irow;
}
}
