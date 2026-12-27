// SPDX-License-Identifier: GPL-3.0-or-later
#include "lookat.h"
#include "sw.h"
extern SW B_003DD490;
extern "C" {
void CopyAb__FPvT0Ui(void *pvDest, void *pvSource, unsigned int cb);

/* Copies a look-at act onto a clone's transform; the fields of the act's own kind, after LOOKAT, are copied as one block. */
void CloneAct(LOOKAT *plookatDest, LOOKAT *plookatSource, ALO *palo, XF *pxf) {
    plookatDest->lookatk = plookatSource->lookatk;
    plookatDest->priority = plookatSource->priority;
    plookatDest->xfkind = plookatSource->xfkind;
    plookatDest->palo = palo;
    plookatDest->pxf = pxf;
    CopyAb__FPvT0Ui(plookatDest + 1, plookatSource + 1, B_003DD490.slotheapAct.cb - sizeof(LOOKAT));
}

}
