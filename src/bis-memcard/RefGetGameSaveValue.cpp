// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
#include "cref.h"
#include "gamesave.h"

extern SW g_sw;
extern "C" {
/* reads a save value with the world's save variables */
CRef RefGetGameSaveValue(SAVEPATH *path, SAVEDATA *data) {
    return RefGetSaveValue(&g_sw.savevars, path, data);
}
}
