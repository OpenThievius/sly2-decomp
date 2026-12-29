// SPDX-License-Identifier: GPL-3.0-or-later
#include "jt.h"
extern "C" {
extern unsigned g_agrfbtnGadgetSlot[];
}

/* the buttons of the player's gadget slots (JT::aslot) that hold gadget nKey */
extern "C" unsigned GrfbtnJtGadget(JT *pjt, int gadget)
{
    unsigned grfbtn = 0;
    for (int index = 0; index < 3; index++) {
        if (gadget == pjt->aslot[index].gadget) {
            grfbtn |= g_agrfbtnGadgetSlot[index];
        }
    }
    return grfbtn;
}
