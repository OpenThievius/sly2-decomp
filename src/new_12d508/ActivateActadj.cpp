// SPDX-License-Identifier: GPL-3.0-or-later
#include "act.h"
extern "C" void ActivateActadj(ACTADJ *pactadj)
{
    ACT *pact = pactadj->act.pactNext;
    pactadj->pactBase = pact;
    if (pact != 0) {
        CallActSlot1(pact);
    }
}
