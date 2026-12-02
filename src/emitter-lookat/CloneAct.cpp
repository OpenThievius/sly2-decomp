// SPDX-License-Identifier: GPL-3.0-or-later
#include "lookat.h"
#include "sw.h"
extern SW B_003DD490;
extern "C" {
void CopyAb__FPvT0Ui(void *pvDest, void *pvSource, unsigned int cb);

void CloneAct(LOOKAT *plookatDest, LOOKAT *plookatSource, ALO *palo, XF *pxf) {
    plookatDest->lookatk = plookatSource->lookatk;
    plookatDest->priority = plookatSource->priority;
    plookatDest->xfkind = plookatSource->xfkind;
    plookatDest->palo = palo;
    plookatDest->pxf = pxf;
    CopyAb__FPvT0Ui(plookatDest->unknown_0x18 + 4, plookatSource->unknown_0x18 + 4, B_003DD490.slotheapAct.cb - 0x1C);
}

}
