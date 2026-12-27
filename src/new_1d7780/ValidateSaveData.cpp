// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "savevars.h"
#include "memcard.h"
void *memset(void *, int, unsigned int);
extern "C" void ValidateSaveData(SAVEVARS *psavevars, SAVEDATA *psavedata)
{
    int nChecksum = NChecksumSaveVars(psavevars);
    unsigned nLayout = psavevars->arec[psavevars->crec - 1].ib;
    if (nLayout != (unsigned)psavedata->nLayout || nChecksum != psavedata->nChecksum) {
        memset(psavedata, 0, SAVEDATA_VALUES_SIZE);
        psavedata->nLayout = nLayout;
        psavedata->nChecksum = nChecksum;
    }
}
