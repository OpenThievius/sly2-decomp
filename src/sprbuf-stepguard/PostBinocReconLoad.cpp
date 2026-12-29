// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "recon.h"
#include "binoc.h"
#include "jt.h"
#include "sly.h"
struct LO;
struct SW;
extern "C" SW g_sw;
struct BASIC;
extern "C" int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
extern "C" LO *PloFindSwObject_thunk(SW *psw, int grffso, int oid, LO *ploContext);
extern "C" int CploFindSwObjectsByClass(SW *psw, int grffso, int cid, LO *ploContext, int cploMax, LO **aplo);
extern "C" void PostBinocReconLoad(BINOCRECON *pbinocrecon)
{
    if (FIsBasicDerivedFrom(pbinocrecon->pbinoc->pjt, CID_SLY)) {
        pbinocrecon->pblotA = (BLOT *)PloFindSwObject_thunk(&g_sw, 0x405, 0x362, 0);
        pbinocrecon->pblotB = (BLOT *)PloFindSwObject_thunk(&g_sw, 0x405, 0x365, 0);
    }
    pbinocrecon->pobjWipe = PloFindSwObject_thunk(&g_sw, 0x405, 0x602, 0);
    pbinocrecon->ctarget = CploFindSwObjectsByClass(&g_sw, 0x405, 0x2E, 0, 0x10, (LO **)pbinocrecon->aptarget);
    HideReconLinks(pbinocrecon);
}
