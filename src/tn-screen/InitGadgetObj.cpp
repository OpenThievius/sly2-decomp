// SPDX-License-Identifier: GPL-3.0-or-later
#include "gadgetobj.h"
#include "sw.h"
extern "C" {
struct SO;
void InitSo(SO *so);
void InitGadgetObj(GADGETOBJ *gadget) {
    InitSo(gadget);
    u32 grfSw = gadget->grfSw;
    gadget->field_0x178 = -0xA;
    gadget->field_0x170 = 3000.0f;
    gadget->field_0x158 = -1;
    gadget->state = -1;
    if (!(grfSw & 1)) {
        gadget->pgrfentry->grf |= 6;
        return;
    }
    gadget->grfSw = grfSw | 6;
}
}
