// SPDX-License-Identifier: GPL-3.0-or-later
#include "act.h"
extern "C" void InvalidateXfSegment(LO *plo, XF *pxf);
extern "C" void ReselectActadj(ACTADJ *pactadj) {
    if (pactadj->pactBase != pactadj->act.pactNext) {
        InvalidateXfSegment((LO *)pactadj->act.palo, pactadj->act.pxf);
        ACT *pactOld = pactadj->pactBase;
        if (pactOld != 0) {
            CallActSlot2(pactOld);
        }
        ACT *pactNew = pactadj->act.pactNext;
        pactadj->pactBase = pactNew;
        if (pactNew != 0) {
            CallActSlot1(pactNew);
        }
    }
}
