// SPDX-License-Identifier: GPL-3.0-or-later
#include "pairhandle.h"
#include "swfind.h"

extern "C" CPair *PpairNew();
extern "C" CRef *CRef_SetBasic(CRef *, BASIC *);
extern "C" CRef *CRef_ConstructPair(CRef *, int *);
extern "C" CRef *CRef_CopyConstruct(CRef *, CRef *);
extern "C" void bevy_splice_value_list_ref(CRef *, CPair *);
extern SW B_003DD490;

struct EvalNode_1242B8 {
    s32 unknown_0;
    EvalNode_1242B8 *pnext;
    s32 unknown_8;
    void *pcontext;
    s32 fHasContext;
    EvalNode_1242B8 *pcontextNode;
};

struct EvalItem_1242B8 {
    s32 unknown_0;
    s32 unknown_4;
    s32 unknown_8;
    s32 oid;
    EvalItem_1242B8 *pnext;
};

extern "C" CRef *func_001242B8(CRef *result, int, EvalNode_1242B8 *input)
{
    CRef temporary;
    temporary.m_tagk = TAGK_Nil;
    if (input->unknown_0 == 0) {
        CRef_CopyConstruct(result, (CRef *)input);
    } else {
        LO *context = (LO *)input->pcontext;
        LO *lookupContext = input->fHasContext ? (LO *)input->pcontextNode->pcontext : context;
        PairHandle list(PpairNew());
        EvalItem_1242B8 *itemNode = (EvalItem_1242B8 *)input->pnext;
        CPair *last = 0;
        while (itemNode != 0) {
            PairHandle item(PpairNew());
            SCOPE *ownerContext = lookupContext != 0
                ? lookupContext->pscope
                : B_003DD490.pscopeDefault;
            CRef_SetBasic(&item.p->ref, PloFindSwObject(&B_003DD490,
                context != 0 ? 1 : 5, itemNode->oid, context, ownerContext));
            if (list.p->ref.m_tagk != TAGK_Pair) {
                bevy_splice_value_list_ref(&list.p->ref, item.p);
            } else {
                PairHandle_Assign(&last->next, item.p);
            }
            itemNode = itemNode->pnext;
            last = item.p;
        }
        CRef pairValue;
        CRef_ConstructPair(&pairValue, (int *)&list.p->ref.m_tag.m_ppair);
        temporary = pairValue;
        CRef_CopyConstruct(result, &temporary);
    }
    return result;
}
