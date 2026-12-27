// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "crv.h"
struct CONSTR;
extern "C" void FindCrvClosestPointAll(CRV *, QW, CONSTR *, QW *, QW *, float *, float *);
extern "C" QW PosClosestOnCrv(CRV *pcrv, QW pos)
{
    QW closest;
    FindCrvClosestPointAll(pcrv, pos, 0, &closest, 0, 0, 0);
    return closest;
}
