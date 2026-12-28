// SPDX-License-Identifier: GPL-3.0-or-later
#include "gadgetobj.h"

extern "C" int FGadgetObjCanStick(GADGETOBJ *pgadget) {
    switch (pgadget->gadget) {
    case 0x4:
        return pgadget->state == 1;
    default:
        return 0;
    case 0x5:
    case 0x7:
    case 0x9:
    case 0xB:
    case 0xD:
    case 0x1A:
    case 0x25:
    case 0x29:
        return 1;
    }
}
