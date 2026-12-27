// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
extern "C" {
/* a counted object that VirtualRefPtr_Assign takes and drops references of through its virtuals */
struct COUNTEDOBJ {
    u8 unknown_0x0[0xC];
    virtual void TakeRef();
    virtual void DropRef();
};
void VirtualRefPtr_Assign(COUNTEDOBJ **ppobj, COUNTEDOBJ *pobj) {
    if (pobj != 0)
        pobj->TakeRef();
    COUNTEDOBJ *pobjOld = *ppobj;
    if (pobjOld != 0)
        pobjOld->DropRef();
    *ppobj = pobj;
}
}
