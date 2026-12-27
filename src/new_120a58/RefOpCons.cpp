// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "pairhandle.h"
struct CFrame;
extern "C" {
CPair *PpairNew(void);
struct CPair;
CRef *ConstructScriptValueChain(CRef *self, CPair *pair);
}
extern "C" CRef *RefOpCons(CRef *pref, int carg, CRef *aref, CFrame *pframe)
{
    PairHandle h(PpairNew());
    h.p->ref = *aref;
    CRef *pcdr = &aref[1];
    if (pcdr->m_tagk == TAGK_Pair) {
        PairHandle_Assign(&h.p->next, pcdr->m_tag.m_ppair);
    }
    ConstructScriptValueChain(pref, h.p);
    return pref;
}
