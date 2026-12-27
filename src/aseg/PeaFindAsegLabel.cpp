// SPDX-License-Identifier: GPL-3.0-or-later
#include "asega.h"

/* The label event (kind 11) with an id, or 0. */
extern "C" ASEGEVENT *PeaFindAsegLabel(ASEG *paseg, int id)
{
    for (int ievent = 0; ievent < paseg->cea; ievent++) {
        ASEGEVENT *pevt = &paseg->aea[ievent];
        if ((pevt->eatyp == 11) & (pevt->id == id))
            return pevt;
    }
    return 0;
}
