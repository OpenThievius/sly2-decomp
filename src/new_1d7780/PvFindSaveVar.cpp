// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "savevars.h"

struct SAVEVARS;
struct SAVEPATH;

extern "C" {
extern s32 D_002C2D90[];
int FFindSaveVar(SAVEVARS *psavevars, SAVEPATH *ppath, SAVEVARLOC *psavevarloc);
char *PvFindSaveVar(SAVEVARS *psavevars, SAVEPATH *ppath, char *base) {
    SAVEVARLOC savevarloc;
    FFindSaveVar(psavevars, ppath, &savevarloc);
    return base + (savevarloc.prec->ib + savevarloc.iElement * D_002C2D90[savevarloc.prec->savek]);
}
}
