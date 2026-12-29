// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "sw.h"
#include "timedcall.h"
#include "splicebuiltins.h"
struct CFrame;
extern SW g_sw;
extern "C" {
int CploFindSwObjects(SW *, int, int, LO *, SCOPE *, int, LO **);
extern "C" CRef RefFromAplo(int cplo, LO **aplo);
}

extern "C" CRef RefOpFindObjects(int carg, CRef *aref, CFrame *pframe)
{
    CRef refResult;
    LO *ploContext = (LO *)aref[1].m_tag.m_pbasic;
    refResult.m_tagk = TAGK_Nil;
    LO *ploScope = aref[2].m_tagk != SCRIPT_TAG_EMPTY_LIST ? (LO *)aref[2].m_tag.m_ppair->ref.m_tag.m_pbasic : ploContext;
    SW *psw = &g_sw;
    int grffso = 5;
    if (ploContext != 0)
        grffso = 1;
    int oid = aref[0].m_tag.m_n;
    SCOPE *pscope = ploScope != 0 ? ploScope->pscope : psw->pscopeDefault;
    LO *aplo[0x40];
    int cplo = CploFindSwObjects(psw, grffso, oid, ploContext, pscope, 0x40, aplo);
    {
        CRef refList = RefFromAplo(cplo, aplo);
        refResult = refList;
    }
    return refResult;
}
