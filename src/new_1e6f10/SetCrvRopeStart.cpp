// SPDX-License-Identifier: GPL-3.0-or-later
#include "ropesim.h"
extern "C" ROPESIM *PattachCrv(CRV *, int);
extern "C" void SetCrvRopeStart(CRV *pcrv, LO *plo)
{
    SetRopeSimEnd(PattachCrv(pcrv, 1), 0, plo);
}
