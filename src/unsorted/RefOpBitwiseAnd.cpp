/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
#include "cref.h"
#include "timedcall.h"
#include "splicebuiltins.h"
extern "C" {
CRef *RefOpBitwiseAnd(CRef *arg0, s32 arg1, CRef *arg2) {
    s32 mask = -1;
    CPair *node = 0;

    if (arg2->m_tagk != SCRIPT_TAG_EMPTY_LIST) {
        node = arg2->m_tag.m_ppair;
    }
    if (node != 0) {
        do {
            mask &= node->ref.m_tag.m_n;
            node = node->next;
        } while (node != 0);
    }
    arg0->m_tag.m_n = mask;
    arg0->m_tagk = TAGK_S32;
    return arg0;
}
}
