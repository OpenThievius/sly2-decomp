// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly.h"

/* the gadget slot of a gadget, or null */
extern "C" GADGETSLOT *func_0018D6F8(SLY *psly, int gadget)
{
    switch (gadget) {
    case 0x1A: return &psly->aslotSly[0];
    case 0x25: return &psly->aslotSly[1];
    case 0x26: return &psly->aslotSly[2];
    case 0x29: return &psly->aslotSly[3];
    }
    return 0;
}
