// SPDX-License-Identifier: GPL-3.0-or-later
#include "jt.h"

extern "C" void DrainJtPower(JT *, float);
extern "C" const float RO_002BD260;
extern "C" const float RO_002BD264;

extern "C" void DrainJtGadget(JT *pjt, GADGETSLOT *pslot)
{
    switch (pslot->gadget) {
    case 29:
        DrainJtPower(pjt, RO_002BD260);
        return;
    case 42:
        DrainJtPower(pjt, RO_002BD264);
        break;
    }
}
