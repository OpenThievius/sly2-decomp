// SPDX-License-Identifier: GPL-3.0-or-later
#include "stgswitch.h"
#include "alloc.h"
extern "C" void *AllocateBackMemory(ALLOCREQ *);

extern "C" void InitStgSwitchPreStage(STGSWITCH *pswitch) {
    pswitch->istage = -1;
    STGNODE *pnode = pswitch->anode - 1;
    pnode->id = -1;
    pnode->fForward = 1;
    if (pnode->ents == 0) {
        ALLOCREQ req;
        req.cb = 0x200;
        req.cbAlign = 0x10;
        pnode->ents = AllocateBackMemory(&req);
    }
}
