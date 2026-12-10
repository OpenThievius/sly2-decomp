// SPDX-License-Identifier: GPL-3.0-or-later
#include "act.h"

extern "C" void DeactivateActadj(ACTADJ *pactadj)
{
    ACT *pact = pactadj->pactBase;
    if (pact != 0) {
        CallActSlot2(pact);
        pactadj->pactBase = 0;
    }
}
