#include "sly2.h"
#include "cref.h"
#include "timedcall.h"
#include "splicebuiltins.h"
struct CFrame;

/* The item of the list in the first argument at the index in the second, counted from 0. */
extern "C" CRef RefOpNth(int carg, CRef *aref, CFrame *pframe)
{
    CRef refResult;
    refResult.SetTag(SCRIPT_TAG_EMPTY_LIST);
    if (aref[0].m_tagk == TAGK_Pair) {
        CRef *prefIndex = &aref[1];
        int ipair = 0;
        for (CPair *ppair = aref[0].m_tag.m_ppair; ppair != 0; ppair = ppair->next) {
            if (ipair == prefIndex->m_tag.m_n) {
                refResult = ppair->ref;
                break;
            }
            ipair++;
        }
    }
    return refResult;
}
