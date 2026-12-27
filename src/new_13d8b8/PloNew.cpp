// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "lo.h"
#include "sw.h"
#include "classinfo.h"
extern "C" CLASSINFO D_002BAAE8[];
extern "C" SW B_003DD490;
extern "C" void *PframeFromSpliceBlock(SW *, int, LO *);
extern "C" void CFramePtr_Assign(void *, void *);
struct SL;
extern "C" SL *PdlFromSwOid(SW *psw, int oid);
struct SL;
extern "C" SL *PdlFromSwCid(SW *psw, s32 cid);
struct SL;
extern "C" void AppendSlEntry(SL *psl, void *pv);
extern "C" int FIsLoInWorld(LO *);

extern "C" LO *PloNew(int cid, SO *paloParent, int oid, int isplice)
{
    LO *plo = (LO *)D_002BAAE8[cid].pfnCreate();
    plo->psoParent = paloParent;
    plo->oid = oid;
    CFramePtr_Assign(&plo->pframe, PframeFromSpliceBlock(&B_003DD490, isplice, plo));
    AppendSlEntry(PdlFromSwOid(&B_003DD490, oid), plo);
    AppendSlEntry(PdlFromSwCid(&B_003DD490, cid), plo);
    plo->Init();
    if (((int)(plo->grfo >> 60) & 1) != 0)
        plo->AddHierarchy();
    if (FIsLoInWorld(plo) != 0)
        plo->Slot23();
    LO **pploEnd = B_003DD490.pploPostLoadEnd;
    if (pploEnd != 0) {
        *pploEnd = plo;
        B_003DD490.pploPostLoadEnd = pploEnd + 1;
    }
    return plo;
}
