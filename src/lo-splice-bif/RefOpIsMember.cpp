// SPDX-License-Identifier: GPL-3.0-or-later
#include "timedcall.h"
struct CFrame;
struct NilRef : CRef { NilRef() { m_tagk = TAGK_Nil; } };
CRef RefOpEqual(int, CRef *, CFrame *);
extern "C" CRef RefOpIsMember(int carg, CRef *aref, CFrame *pframe)
{
    NilRef refResult;
    NilRef arefPair[2];
    CRef refFound(0, TAGK_Bool);
    CRef *pfound = &refFound;
    if (aref[1].m_tagk == TAGK_Pair) {
        static_cast<CRef &>(arefPair[0]) = aref[0];
        for (CPair *ppair = aref[1].m_tag.m_ppair; ppair; ppair = ppair->next) {
            static_cast<CRef &>(arefPair[1]) = ppair->ref;
            static_cast<CRef &>(refResult) = RefOpEqual(2, arefPair, pframe);
            if (refResult.m_tagk == TAGK_Bool && refResult.m_tag.m_bool != 0) {
                pfound->m_tag.m_bool = 1;
                break;
            }
        }
    }
    return refFound;
}
