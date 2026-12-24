// SPDX-License-Identifier: GPL-3.0-or-later
#include "asmlabel.h"
#include "ps2inline.h"
#include "cref.h"
#include "pairhandle.h"
struct CFrame;
extern "C" {
CRef *CRef_CopyConstruct(CRef *, const CRef *);
CPair *PpairNew(void);
PairHandle *func_00121578(PairHandle *, CRef **, CRef **);
CRef *bevy_splice_value_list_ref(CRef *, CPair *);
CRef RefEval(CPair *, CFrame *);
void CRef_ConstructPair(CRef *, CPair *);
}
#ifdef __mips__
extern "C" CRef RefOpMap(int carg, CRef *aref, CFrame *pframe) return result
{
#else
extern "C" CRef RefOpMap(int carg, CRef *aref, CFrame *pframe)
{
    CRef result; /* host: g++'s named return value as a local returned on every path (NRVO builds it in the return slot, as retail's does) */
#endif
    if (aref[1].m_tagk == 0) {
        CRef_CopyConstruct(&result, &aref[1]);
#ifdef __mips__
        return;
#else
        return result;
#endif
    }
    CPair *tail;
    CRef *prefCallee;
    CRef *prefArg;
    PairHandle holder(PpairNew());
    PairHandle call;
    SchedulingBarrier(); // fence-ok: without it the argument move of the second PairHandle_Init call is not in the jal's delay slot (4 words)
    func_00121578(&call, &prefCallee, &prefArg);
    *prefCallee = aref[0];
    CPair *element = aref[1].m_tag.m_ppair;
    while (element != 0) {
        *prefArg = element->ref;
        PairHandle value(PpairNew());
        CRef *pvalueRef = &value.p->ref;
        *pvalueRef = RefEval(call.p, pframe);
        if (holder.p->ref.m_tagk != 0x1F)
            bevy_splice_value_list_ref(&holder.p->ref, value.p);
        else
            PairHandle_Assign(&tail->next, value.p);
        CPair *t = value.p;
        element = element->next;
        tail = t;
    }
    CRef_ConstructPair(&result, holder.p->ref.m_tag.m_ppair);
#ifdef __mips__
    return;
#else
    return result;
#endif
}
