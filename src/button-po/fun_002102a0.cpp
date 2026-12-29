// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
struct PO;
extern "C" void SetSwFocusOverride(SW *psw, PO *ppo);
extern "C" void func_002102A0(SW *psw)
{
    SetSwFocusOverride(psw, 0);
    // Calls Slot24 on every object in the world, class by class; a class's list is reached by its byte offset.
    for (int cid = 0; cid < 199; cid++) {
        SL *psl = (SL *)((char *)psw->aslCid + cid * 12);
        LO *plo = (LO *)psl->pvFirst;
        while (plo != 0) {
            plo->Slot24();
            plo = plo->ploNextCid;
        }
    }
}
