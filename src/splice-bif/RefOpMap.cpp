// SPDX-License-Identifier: GPL-3.0-or-later
#include "asmlabel.h"
#include "ps2inline.h"
#include "cref.h"
#include "pairhandle.h"
struct CFrame;
#define SCRIPT_TAG_EMPTY_LIST 0
extern "C" {
CRef *CRef_CopyConstruct(CRef *, const CRef *);
CPair *PpairNew(void);
PairHandle *func_00121578(PairHandle *, CRef **, CRef **);
CRef *bevy_splice_value_list_ref(CRef *, CPair *);
CRef RefEval(CPair *, CFrame *);
void CRef_ConstructPair(CRef *, CPair *);
}

// Script built-in: a new list of what the procedure arguments[0] returns for each element of the list arguments[1].
#ifdef __mips__
extern "C" CRef RefOpMap(int count, CRef *arguments, CFrame *frame) return result
{
#else
extern "C" CRef RefOpMap(int count, CRef *arguments, CFrame *frame)
{
    CRef result; /* host: g++'s named return value as a local returned on every path (NRVO builds it in the return slot, as retail's does) */
#endif
    if (arguments[1].m_tagk == SCRIPT_TAG_EMPTY_LIST) {
        CRef_CopyConstruct(&result, &arguments[1]);
#ifdef __mips__
        return;
#else
        return result;
#endif
    }
    CPair *tail;
    CRef *callee;
    CRef *argument;
    PairHandle mapped(PpairNew()); /* a pair whose value is the new list */
    PairHandle call;
    SchedulingBarrier(); // fence-ok: without it the argument move of the second PairHandle_Init call is not in the jal's delay slot (4 words)
    func_00121578(&call, &callee, &argument);
    *callee = arguments[0];
    CPair *element = arguments[1].m_tag.m_ppair;
    while (element != 0) {
        *argument = element->ref;
        PairHandle item(PpairNew());
        CRef *itemValue = &item.p->ref;
        *itemValue = RefEval(call.p, frame);
        if (mapped.p->ref.m_tagk != TAGK_Pair)
            bevy_splice_value_list_ref(&mapped.p->ref, item.p);
        else
            PairHandle_Assign(&tail->next, item.p);
        CPair *newTail = item.p;
        element = element->next;
        tail = newTail;
    }
    CRef_ConstructPair(&result, mapped.p->ref.m_tag.m_ppair);
#ifdef __mips__
    return;
#else
    return result;
#endif
}
