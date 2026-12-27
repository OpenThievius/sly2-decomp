/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "cref.h"
#include "timedcall.h"
#include "splicetokens.h"

struct CRef *ConstructScriptValueChain(struct CRef *pref, struct CPair *ppair);
void SetTag__4CRef4TAGK(struct CRef *pref, enum TAGK tagk);

struct CRef *RefOpCdr(struct CRef *pref, s32 carg, struct CRef *aref) {
    struct CPair *pnext;

    pnext = aref->m_tag.m_ppair->next;
    if (pnext == 0) {
        SetTag__4CRef4TAGK(pref, (enum TAGK)SCRIPTTOKEN_EmptyList);
    } else {
        ConstructScriptValueChain(pref, pnext);
    }
    return pref;
}
