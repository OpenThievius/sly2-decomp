// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "savevars.h"
#include "memcard.h"
extern "C" int FSaveDataMatchesLayout(SAVEVARS *psavevars, SAVEDATA *psavedata)
{
    int nChecksum = NChecksumSaveVars(psavevars);
    int f = 0;
    if (psavevars->arec[psavevars->crec - 1].ib == psavedata->nLayout)
        f = nChecksum == psavedata->nChecksum;
    return f;
}
