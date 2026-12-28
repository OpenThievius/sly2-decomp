// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "sw.h"
#include "timedcall.h"
#include "splicebuiltins.h"
struct CFrame;
extern SW B_003DD490;
struct LO;
extern "C" LO *PloFindSwObject(SW *psw, int grffso, int oid, LO *ploContext, void *pownerContext);

extern "C" CRef RefOpFindObject(int carg, CRef *aref, CFrame *pframe)
{
    CRef refResult;
    LO *ploContext = (LO *)aref[1].m_tag.m_pbasic;
    refResult.m_tagk = TAGK_Nil;
    LO *ploScope = aref[2].m_tagk != SCRIPT_TAG_EMPTY_LIST ? (LO *)aref[2].m_tag.m_ppair->ref.m_tag.m_pbasic : ploContext;
    SW *psw = &B_003DD490;
    int grffso = 5;
    if (ploContext != 0)
        grffso = 1;
    int oid = aref[0].m_tag.m_n;
    SCOPE *pscope = ploScope != 0 ? ploScope->pscope : psw->pscopeDefault;
    refResult.SetBasic((BASIC *)PloFindSwObject(psw, grffso, oid, ploContext, pscope));
    return refResult;
}
