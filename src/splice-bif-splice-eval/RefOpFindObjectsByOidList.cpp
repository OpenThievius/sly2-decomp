// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "pairhandle.h"
#include "sw.h"
#include "splicebuiltins.h"
struct CFrame;
extern SW g_sw;
extern "C" {
struct LO;
LO *PloFindSwObject(SW *psw, int grffso, int oid, LO *ploContext, void *pownerContext);
CPair *PpairNew(void);
CRef *ConstructScriptValueChain(CRef *, CPair *);
CRef *SetScriptValueChain(CRef *, CPair *);
}

/* RefOpFindObject for each id of a list: the list of the objects found (aref[0] the ids, aref[1] the object the search starts
   from, aref[2] the optional object whose scope it uses) */
extern "C" CRef RefOpFindObjectsByOidList(int carg, CRef *aref, CFrame *pframe)
{
    CRef refResult;
    refResult.m_tagk = TAGK_Nil;
    if (aref[0].m_tagk == SCRIPT_TAG_EMPTY_LIST)
        return aref[0];
    LO *ploContext = (LO *)aref[1].m_tag.m_pbasic;
    LO *ploScope = aref[2].m_tagk != SCRIPT_TAG_EMPTY_LIST ? (LO *)aref[2].m_tag.m_ppair->ref.m_tag.m_pbasic : ploContext;
    PairHandle list(PpairNew());
    CPair *ppairId = aref[0].m_tag.m_ppair;
    CPair *ppairTail;
    while (ppairId != 0) {
        PairHandle item(PpairNew());
        CRef *prefItem = &item.p->ref;
        SW *psw = &g_sw;
        int grffso = 5;
        if (ploContext != 0)
            grffso = 1;
        int oid = ppairId->ref.m_tag.m_n;
        SCOPE *pscope = ploScope != 0 ? ploScope->pscope : psw->pscopeDefault;
        prefItem->SetBasic(PloFindSwObject(psw, grffso, oid, ploContext, pscope));
        if (list.p->ref.m_tagk != TAGK_Pair)
            SetScriptValueChain(&list.p->ref, item.p);
        else
            PairHandle_Assign(&ppairTail->next, item.p);
        CPair *ppairItem = item.p;
        ppairId = ppairId->next;
        ppairTail = ppairItem;
    }
    {
        CRef refList;
        ConstructScriptValueChain(&refList, list.p->ref.m_tag.m_ppair);
        refResult = refList;
    }
    return refResult;
}
