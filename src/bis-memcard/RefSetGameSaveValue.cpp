// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
#include "cref.h"
#include "gamesave.h"

extern SW g_sw;
extern "C" {
CRef RefSetSaveValue(SAVEVARS *, SAVEPATH *, const CRef *, SAVEDATA *);

/* stores a save value with the world's save variables */
CRef RefSetGameSaveValue(SAVEPATH *path, const CRef &value, SAVEDATA *data) {
    return RefSetSaveValue(&g_sw.savevars, path, &value, data);
}
}
