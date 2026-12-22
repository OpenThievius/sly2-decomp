// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "pairhandle.h"
#include "sw.h"
struct CFrame;
extern SW B_003DD490;
extern "C" {
LO *PloFindSwObject(SW *, int, int, LO *, SCOPE *);
CPair *PpairNew();
CRef *CRef_ConstructPair(CRef *, CPair *);
CRef *bevy_splice_value_list_ref(CRef *, CPair *);
}

/* RefOpFindObject for each id of a list: the list of the objects found (aref[0] the ids, aref[1] the object the search starts
   from, aref[2] the optional object whose scope it uses) */
extern "C" CRef func_001242B8(int carg, CRef *aref, CFrame *pframe)
{
    CRef refResult;
    refResult.m_tagk = TAGK_Nil;
    if (aref[0].m_tagk == 0)
        return aref[0];
    LO *basis = (LO *)aref[1].m_tag.m_pbasic;
    LO *scopeObject;
    if (aref[2].m_tagk != 0)
        scopeObject = (LO *)aref[2].m_tag.m_ppair->ref.m_tag.m_pbasic;
    else
        scopeObject = basis;
    PairHandle list(PpairNew());
    CPair *element = aref[0].m_tag.m_ppair;
    CPair *tail;
    while (element != 0) {
        PairHandle item(PpairNew());
        CRef *prefItem = &item.p->ref;
        SW *psw = &B_003DD490;
        int grffso = 5;
        if (basis != 0)
            grffso = 1;
        int id = element->ref.m_tag.m_n;
        SCOPE *pscope;
        if (scopeObject != 0)
            pscope = scopeObject->pscope;
        else
            pscope = psw->pscopeDefault;
        prefItem->SetBasic(PloFindSwObject(psw, grffso, id, basis, pscope));
        if (list.p->ref.m_tagk != TAGK_Pair)
            bevy_splice_value_list_ref(&list.p->ref, item.p);
        else
            PairHandle_Assign(&tail->next, item.p);
        CPair *ppairItem = item.p;
        element = element->next;
        tail = ppairItem;
    }
    {
        CRef refList;
        CRef_ConstructPair(&refList, list.p->ref.m_tag.m_ppair);
        refResult = refList;
    }
    return refResult;
}
