// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "savevars.h"
#include "memcard.h"
static inline int SumBytes(unsigned char *pb, int cb)
{
    int sum = 0;
    for (; cb != 0; cb--)
        sum += *pb++;
    return sum;
}
extern "C" int FSaveDataMatchesLayout(SAVEVARS *psavevars, SAVEDATA *psavedata)
{
    int sum = SumBytes((unsigned char *)psavevars->arec, psavevars->crec * sizeof(SAVEVARREC));
    int f = 0;
    if (psavevars->arec[psavevars->crec - 1].ib == psavedata->nLayout)
        f = sum == psavedata->nChecksum;
    return f;
}
