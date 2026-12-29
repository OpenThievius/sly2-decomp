/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "slotso.h"
#include "asega.h"

extern "C" {
void HandleLoMessage(LO *plo, int msgid, void *pv);
void SetSlotSoState(SLOTSO *, int);
}

extern "C" void HandleSlotSoMessage(SLOTSO *pslotso, int msgid, ASEGA *pasega)
{
    HandleLoMessage(pslotso, msgid, pasega);
    if (msgid == 2 && pasega == pslotso->pactAnim) {
        if (pasega->paseg == pslotso->aslot[SLOTSOS_Alert].paseg) {
            SetSlotSoState(pslotso, SLOTSOS_Flee);
        }
    }
}
