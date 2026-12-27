// SPDX-License-Identifier: GPL-3.0-or-later
#include "ropesim.h"
extern "C" ROPESIM *PattachCrv(CRV *pcrv, int wake);
extern "C" void SetRopeSimLength(ROPESIM *ropesim, float length);

/* Sets the length of the rope simulation attached to a curve. */
extern "C" void SetCrvRopeLength(CRV *pcrv, float length)
{
    SetRopeSimLength(PattachCrv(pcrv, 1), length);
}
