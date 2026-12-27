// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "cref.h"
#include "splicebuiltins.h"
#include "timedcall.h"
struct CFrame;

// The list a value holds.
// steer-ok: as in AddScriptValues, retail clears the list pointer in the branch's delay slot; the member read written in place does not match
static inline CPair *ListPairs(const CRef &list)
{
    return list.m_tag.m_ppair;
}

// Script built-in: the smallest of arguments[0] and the numbers of the list arguments[1], ints and floats compared with each other.
extern "C" CRef GetScriptMinimum(int count, CRef *arguments, CFrame *frame)
{
    CRef best = arguments[0];
    CPair *pair;
    if (arguments[1].m_tagk != SCRIPT_TAG_EMPTY_LIST)
        pair = ListPairs(arguments[1]);
    else
        pair = 0;
    for (; pair != 0; pair = pair->next) {
        if (best.m_tagk == TAGK_S32) {
            if (pair->ref.m_tagk == TAGK_S32) {
                CRef *candidate = &pair->ref;
                if (candidate->m_tag.m_n < best.m_tag.m_n)
                    best = *candidate;
            } else {
                CRef *candidate = &pair->ref;
                if (candidate->m_tag.m_g < (float)best.m_tag.m_n)
                    best = *candidate;
            }
        } else {
            if (pair->ref.m_tagk == TAGK_S32) {
                CRef *candidate = &pair->ref;
                if ((float)candidate->m_tag.m_n < best.m_tag.m_g)
                    best = *candidate;
            } else {
                CRef *candidate = &pair->ref;
                if (candidate->m_tag.m_g < best.m_tag.m_g)
                    best = *candidate;
            }
        }
    }
    return best;
}
