#include "types.h"
#include "lookat.h"
#include "xf.h"
// SPDX-License-Identifier: GPL-3.0-or-later
extern "C" int FLookatInList(LOOKAT *plookat)
{
    for (LOOKAT *plookatCur = (LOOKAT *)plookat->pxf->pactFirst; plookatCur != 0; plookatCur = plookatCur->plookatNext) {
        if (plookatCur == plookat) return 1;
    }
    return 0;
}
