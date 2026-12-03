// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
#include "cref.h"
#include "gamesave.h"

extern SW B_003DD490;
extern "C" {
CRef RefSetSaveValue(SWSAVEVARS *, SAVEPATH *, CRef *, SAVEDATA *);

/* the same with the value to store; the CRef comes back through the caller's slot */
CRef RefSetGameSaveValue(SAVEPATH *path, CRef *pvalue, SAVEDATA *data) {
    return RefSetSaveValue(&B_003DD490.savevars, path, pvalue, data);
}
}
