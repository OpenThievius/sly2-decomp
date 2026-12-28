// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "recon.h"
#include "binoc.h"
#include "jt.h"
#include "sly.h"
extern "C" char B_003DD490[];
struct BASIC;
extern "C" int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
extern "C" void *PloFindSwObject_thunk(void *, int, int, void *);
extern "C" int CploFindSwObjectsByClass(void *, int, int, void *, int, RECON **);
extern "C" void func_00201DC8(BINOCRECON *pbinocrecon)
{
    if (FIsBasicDerivedFrom(pbinocrecon->pbinoc->pjt, CID_SLY)) {
        pbinocrecon->pblotA = (BLOT *)PloFindSwObject_thunk(B_003DD490, 0x405, 0x362, 0);
        pbinocrecon->pblotB = (BLOT *)PloFindSwObject_thunk(B_003DD490, 0x405, 0x365, 0);
    }
    pbinocrecon->pobjWipe = PloFindSwObject_thunk(B_003DD490, 0x405, 0x602, 0);
    pbinocrecon->ctarget = CploFindSwObjectsByClass(B_003DD490, 0x405, 0x2E, 0, 0x10, pbinocrecon->aptarget);
    HideReconLinks(pbinocrecon);
}
