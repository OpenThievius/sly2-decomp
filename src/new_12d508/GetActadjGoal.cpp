// SPDX-License-Identifier: GPL-3.0-or-later
#include "act.h"
#include "vu0inline.h"
struct ACTADJ { ACT act; ACT *pactBase; QW offset; };
extern "C" void func_0012CF28(ACTADJ *);
extern "C" void GetActadjGoal(ACTADJ *pactadj)
{
    ACT *pact = pactadj->pactBase;
    if (pact != 0) {
        CallActvtEntry(pact, &((ACTVT *)pact->vtable)->slot4);
        pactadj->act.pxf->posGoal = VectorAdd(pactadj->act.pxf->posGoal, pactadj->offset);
        pactadj->act.pxf->field_0xE0 = VectorAdd(pactadj->act.pxf->field_0xE0, pactadj->offset);
    } else {
        func_0012CF28(pactadj);
    }
}
