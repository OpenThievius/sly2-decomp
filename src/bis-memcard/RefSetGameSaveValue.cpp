// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
#include "cref.h"
#include "gamesave.h"

extern SW B_003DD490;
extern "C" {
CRef RefSetSaveValue(SWSAVEVARS *, SAVEPATH *, const CRef *, SAVEDATA *);

/* the same with the value to store; the CRef comes back through the caller's slot (declared in gamesave.h) */
CRef RefSetGameSaveValue(SAVEPATH *path, const CRef &value, SAVEDATA *data) {
    return RefSetSaveValue(&B_003DD490.savevars, path, &value, data);
}
}
