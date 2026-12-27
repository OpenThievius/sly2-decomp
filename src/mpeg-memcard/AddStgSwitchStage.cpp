// SPDX-License-Identifier: GPL-3.0-or-later
#include "stgswitch.h"
#include "alloc.h"

extern "C" {
void *AllocateBackMemory(ALLOCREQ *);

void AddStgSwitchStage(STGSWITCH *pstgswitch, s32 id) {
    ALLOCREQ req;
    s32 istage = pstgswitch->cstage;
    if (istage < CSTGNODE_MAX) {
        pstgswitch->istage = istage;
        pstgswitch->cstage = istage + 1;
        STGNODE *pnode = pstgswitch->anode + istage;
        pnode->id = id;
        pnode->fForward = 1;
        req.cb = 0x200;
        req.cbAlign = 0x10;
        pnode->ents = AllocateBackMemory(&req);
    }
}
}
