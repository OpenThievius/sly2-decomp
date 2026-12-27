// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly.h"
extern "C" int FCheckJtCaneSide(SLY *);
/* the other swing of the alternate pair, or the one for the side the cane is on */
extern "C" int ChooseJtCaneAlternateSwing(SLY *psly)
{
    int jtcs;
    switch (psly->jtcs) {
    case JTCS_CANE_ALTERNATE: jtcs = JTCS_CANE_ALTERNATE + 1; break;
    case JTCS_CANE_ALTERNATE + 1: jtcs = JTCS_CANE_ALTERNATE; break;
    default: jtcs = FCheckJtCaneSide(psly) ? JTCS_CANE_ALTERNATE + 1 : JTCS_CANE_ALTERNATE; break;
    }
    return jtcs;
}
