// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "jt.h"
#include "clock.h"
extern "C" {
extern "C" CRef SetSaveValueByName(const CRef &value, const char *first, ...);
int sprintf(char *, const char *, ...);
extern const char RO_002A4D50[];
extern const char RO_002A4D58[];
}
extern "C" void EquipJtGadget(JT *jt, unsigned slot, int gadget)
{
    if (slot < 3) {
        GADGETSLOT *pslot = &jt->aslot[slot];
        SetJtGadgetSlotState(jt, pslot, -1);
        pslot->gadget = gadget;
        pslot->state = 0;
        pslot->tState = g_2dded0.t;
        GADGETSLOT *pslotSave = jt->aslot;
        GADGETSLOT *pslotOther = jt->aslot;
        for (int index = 0; index < 3; index++, pslotOther++) {
            if (index != slot && pslotOther->gadget == gadget) {
                SetJtGadgetSlotState(jt, pslotOther, -1);
                pslotOther->gadget = -1;
            }
            char name[16];
            sprintf(name, RO_002A4D50, index);
            int gadgetSaved = pslotSave->gadget;
            pslotSave++;
            SetSaveValueByName(CRef(gadgetSaved, TAGK_S32), jt->Slot103(), RO_002A4D58, name, 0);
        }
        jt->Slot105();
    }
}
