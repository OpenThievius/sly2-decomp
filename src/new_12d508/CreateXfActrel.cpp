// SPDX-License-Identifier: GPL-3.0-or-later
#include "act.h"
#include "xf.h"

extern "C" ACT *PactNewForXf(int kind, ALO *palo, XF *pxf, int priority, int xfk);
extern "C" void InsertXfAct(ALO *, XF *, ACT *);

extern "C" ACTREL *CreateXfActrel(ALO *palo, XF *pxf, int priority, int xfk, XF *pxfTarget, MATRIX4 *pmat)
{
    ACTREL *pact = (ACTREL *)PactNewForXf(6, palo, pxf, priority, xfk);
    pact->pxfTarget = pxfTarget;
    pact->mat = *pmat;
    InsertXfAct(palo, pxf, &pact->act);
    return pact;
}
