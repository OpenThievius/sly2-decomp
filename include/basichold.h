/* SPDX-License-Identifier: GPL-3.0-or-later */
/* BASICHOLD, a reference held for a scope: the constructor counts it (BASIC's slot 1), the destructor releases it (slot 2). The functions that
   call out to scripts and message handlers hold the animation or the state machine they work on this way (HandleAsegaEvent, SendAsegaMessage,
   PsmaApplySmInternal, SetSmaGoal). Name ours. C++ only. */
#ifndef SLY2_BASICHOLD_H
#define SLY2_BASICHOLD_H
#include "lo.h"

struct BASICHOLD {
    BASIC *p;
    BASICHOLD(BASIC *pbasic)
    {
        p = pbasic;
        pbasic->OnAdd();
    }
    ~BASICHOLD() { p->Slot2(); }
};
#endif
