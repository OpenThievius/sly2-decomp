// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "lo.h"
#include "sw.h"
#include "classinfo.h"
extern "C" CLASSINFO g_aclassinfo[];
extern "C" SW g_sw;
extern "C" void *PframeFromSpliceBlock(SW *, int, LO *);
extern "C" void CFramePtr_Assign(struct CFrame **pptr, struct CFrame *frame);
struct SL;
extern "C" SL *PdlFromSwOid(SW *psw, int oid);
struct SL;
extern "C" SL *PdlFromSwCid(SW *psw, s32 cid);
struct SL;
extern "C" void AppendSlEntry(SL *psl, void *pv);
extern "C" int FIsLoInWorld(LO *);

extern "C" LO *PloNew(int cid, SO *paloParent, int oid, int isplice)
{
    LO *plo = (LO *)g_aclassinfo[cid].pfnCreate();
    plo->psoParent = paloParent;
    plo->oid = oid;
    CFramePtr_Assign(&plo->pframe, (CFrame *)(PframeFromSpliceBlock(&g_sw, isplice, plo)));
    AppendSlEntry(PdlFromSwOid(&g_sw, oid), plo);
    AppendSlEntry(PdlFromSwCid(&g_sw, cid), plo);
    plo->Init();
    if (((int)(plo->grfo >> 60) & 1) != 0)
        plo->AddHierarchy();
    if (FIsLoInWorld(plo) != 0)
        plo->Slot23();
    LO **pploEnd = g_sw.pploPostLoadEnd;
    if (pploEnd != 0) {
        *pploEnd = plo;
        g_sw.pploPostLoadEnd = pploEnd + 1;
    }
    return plo;
}
