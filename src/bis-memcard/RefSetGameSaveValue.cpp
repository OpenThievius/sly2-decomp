// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
#include "cref.h"
#include "gamesave.h"

extern SW B_003DD490;
extern "C" {
CRef RefSetSaveValue(SAVEVARS *, SAVEPATH *, const CRef *, SAVEDATA *);

/* stores a save value with the world's save variables */
CRef RefSetGameSaveValue(SAVEPATH *path, const CRef &value, SAVEDATA *data) {
    return RefSetSaveValue(&B_003DD490.savevars, path, &value, data);
}
}
