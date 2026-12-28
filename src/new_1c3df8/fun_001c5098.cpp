// SPDX-License-Identifier: GPL-3.0-or-later
#include "dprize.h"

extern "C" void HandleLoMessage(DPRIZE *, int msgid, void *pv);

// HandleDprizeMessage: message 10 is an SMA event; when the prize's own animation enters state 0x186, its expire hook is told and the
// prize is hidden
extern "C" void func_001C5098(DPRIZE *pdprize, int msgid, SMAMSG *pmsg)
{
    HandleLoMessage(pdprize, msgid, pmsg);
    if (msgid == 10) {
        if (pmsg->psma == pdprize->psma) {
            if (pmsg->event == 0x186) {
                NotifyDprizeSink(pdprize->aoidploB[2].plo, pdprize);
                pdprize->SetDprizes(DPRIZES_HIDDEN);
            }
        }
    }
}
