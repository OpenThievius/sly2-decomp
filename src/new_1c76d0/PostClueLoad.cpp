// SPDX-License-Identifier: GPL-3.0-or-later
#include "lo.h"
#include "types.h"
#include "sw.h"
#include "clue.h"
extern SW B_003DD490;
extern "C" void PostLoLoad(LO *plo);
extern "C" int FClueFound(int);
/* Gives the clue the next number and removes it when that clue was found already. */
extern "C" void PostClueLoad(CLUE *self)
{
    PostLoLoad(self);
    self->idClue = B_003DD490.serialClueNext++;
    if (FClueFound(self->idClue) != 0)
        self->Remove();
}
