// SPDX-License-Identifier: GPL-3.0-or-later
#include "cref.h"
#include "manualpairhandle.h"
#include "splicebuiltins.h"
struct CFrame;
extern "C" {
CRef RefEval(CPair *, CFrame *);
CRef *CopyScriptValue(CRef *, CRef *);
struct CPair;
CRef *ConstructScriptValueChain(CRef *self, CPair *pair);
CPair *PpairNew(void);
CRef *SetScriptValueChain(CRef *, CPair *);
ManualPairHandle *BuildScriptElementCall(ManualPairHandle *, CRef **, CRef **);
}

// Script built-in: a new list of the elements of arguments[1] for which the procedure arguments[0] returns true.
extern "C" CRef *FilterScriptList(CRef *result, int count, CRef *arguments, CFrame *frame)
{
    if (arguments[1].m_tagk == SCRIPT_TAG_EMPTY_LIST) {
        CopyScriptValue(result, &arguments[1]);
        return result;
    }
    ManualPairHandle call;
    ManualPairHandle kept; /* a pair whose value is the list of the elements kept */
    CRef *callee;
    CRef *argument;
    BuildScriptElementCall(&call, &callee, &argument);
    *callee = arguments[0];
    CPair *element = arguments[1].m_tag.m_ppair;
    kept.p = 0;
    CPair *tail;
    while (element != 0) {
        *argument = element->ref;
        CRef condition = RefEval(call.p, frame);
        if (condition.m_tagk == TAGK_Bool && condition.m_tag.m_bool != 0) {
            ManualPairHandle item;
            CPair *itemPair = PpairNew();
            PairHandle_Init((PairHandle *)&item, itemPair);
            item.p->ref = element->ref;
            if (kept.p == 0) {
                CPair *keptPair = PpairNew();
                PairHandle_Assign(&kept.p, keptPair);
                SetScriptValueChain(&kept.p->ref, item.p);
            } else {
                PairHandle_Assign(&tail->next, item.p);
            }
            CPair *held = item.p;
            tail = held;
            ReleasePair(held);
        }
        element = element->next;
    }
    if (kept.p == 0) {
        result->SetTag(SCRIPT_TAG_EMPTY_LIST);
        ReleasePair(kept.p);
        ReleasePair(call.p);
    } else {
        ConstructScriptValueChain(result, kept.p->ref.m_tag.m_ppair);
        ReleasePair(kept.p);
        ReleasePair(call.p);
    }
    return result;
}
