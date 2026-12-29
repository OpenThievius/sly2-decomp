// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "savevars.h"

extern "C" {
extern s32 g_acbSavek[]; // the size of one value of each SAVEK
char *PvFindSaveVar(SAVEVARS *psavevars, SAVEPATH *ppath, char *pbBase) {
    SAVEVARLOC savevarloc;
    FFindSaveVar(psavevars, ppath, &savevarloc);
    return pbBase + (savevarloc.prec->ib + savevarloc.iElement * g_acbSavek[savevarloc.prec->savek]);
}
}
