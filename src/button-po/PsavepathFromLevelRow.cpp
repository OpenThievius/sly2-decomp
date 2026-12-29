// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "savevars.h"

extern "C" {
extern SAVEPATH *g_asavepathLevel; /* one per level row (LoadLevelTableFromBrx) */

SAVEPATH *PsavepathFromLevelRow(int irow) {
    return g_asavepathLevel + irow;
}
}
