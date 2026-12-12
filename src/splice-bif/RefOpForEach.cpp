// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "pairhandle.h"
struct CFrame;
extern "C" {
PairHandle *func_00121578(PairHandle *, CRef **, CRef **);
CRef RefEval(CPair *, CFrame *);
}
extern "C" CRef *RefOpForEach(CRef *pretRef, int carg, CRef *aref, CFrame *pframe)
{
    if (aref[1].m_tagk == TAGK_Pair) {
        PairHandle call;
        CRef *prefCallee;
        CRef *prefArg;
        func_00121578(&call, &prefCallee, &prefArg);
        *prefCallee = aref[0];
        for (CPair *element = aref[1].m_tag.m_ppair; element; ) {
            *prefArg = element->ref;
            CRef refIgnored = RefEval(call.p, pframe);
            element = element->next;
        }
    }
    pretRef->SetTag(TAGK_Void);
    return pretRef;
}
