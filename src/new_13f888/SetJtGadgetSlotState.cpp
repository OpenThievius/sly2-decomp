#include "clock.h"
#include "jt.h"

void SetJtGadgetSlotState(JT *jt, GADGETSLOT *slot, int state)
{
    if (slot->state == state)
        return;
    if (slot->state == 1)
        jt->Slot102(slot->gadget);
    slot->state = state;
    slot->tState = g_2dded0.t;
    switch (state) {
    case 2:
        jt->UseGadget(slot->gadget);
        slot->state = 0;
        return;
    case 1:
        jt->UseGadget(slot->gadget);
        break;
    }
}
