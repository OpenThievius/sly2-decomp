// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
#include "cref.h"
#include "gamesave.h"

extern SW B_003DD490;
extern "C" {
CRef RefGetSaveValue(SAVEVARS *, SAVEPATH *, SAVEDATA *);

/* reads a save value with the world's save variables */
CRef RefGetGameSaveValue(SAVEPATH *path, SAVEDATA *data) {
    return RefGetSaveValue(&B_003DD490.savevars, path, data);
}
}
