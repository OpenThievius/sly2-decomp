// SPDX-License-Identifier: GPL-3.0-or-later
#include "po.h"
#include "keypad.h"
#include "grfentry.h"

extern "C" void InitPo(PO *po);

// Whether an LO's flag word holds its world table entry rather than the flags themselves.
static inline bool FIsEntryPointer(int grf) { return (grf & 1) == 0; }

extern "C" void func_001C8280(KEYPAD *pkeypad)
{
    InitPo(pkeypad);
    pkeypad->code = 123;
    pkeypad->streamA = -1;
    pkeypad->streamClue = -1;
    pkeypad->streamB = -1;
    pkeypad->gadget = -1;
    pkeypad->state = KEYPAD_Nil;
    pkeypad->icell = -1;
    int grf = pkeypad->grfSw;
    if (FIsEntryPointer(grf)) {
        pkeypad->pgrfentry->grf |= 2;
    } else {
        pkeypad->grfSw = grf | 2;
    }
}
