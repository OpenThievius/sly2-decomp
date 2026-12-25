// SPDX-License-Identifier: GPL-3.0-or-later
#include "cref.h"
struct CFrame;

// Script built-in: whether two values are identical: the same tag and the same word, so two lists only when they are the same pair. The special
// forms' tags (below TAGK_S32) and TAGK_Void hold nothing to compare.
#ifdef __mips__
extern "C" CRef bevy_splice_bif_ref_op_eqv(int count, CRef *arguments, CFrame *frame) return result
{
#else
extern "C" CRef bevy_splice_bif_ref_op_eqv(int count, CRef *arguments, CFrame *frame)
{
    CRef result; /* host: g++'s named return value as a local returned at the end (NRVO builds it in the return slot, as retail's does) */
#endif
    CRef *second = arguments + 1;
    int isIdentical;
    if (arguments->m_tagk != second->m_tagk) {
        isIdentical = 0;
    } else {
        switch (arguments->m_tagk) {
        case TAGK_S32:
        case TAGK_Bool:
        case TAGK_Symid:
        case TAGK_Bifk:
            isIdentical = arguments->m_tag.m_n == second->m_tag.m_n;
            break;
        case TAGK_Pair:
            isIdentical = arguments->m_tag.m_ppair == second->m_tag.m_ppair;
            break;
        case TAGK_Proc:
            isIdentical = arguments->m_tag.m_pproc == second->m_tag.m_pproc;
            break;
        case TAGK_Basic:
            isIdentical = arguments->m_tag.m_pbasic == second->m_tag.m_pbasic;
            break;
        case TAGK_Method:
            isIdentical = arguments->m_tag.m_pmethod == second->m_tag.m_pmethod;
            break;
        case 0: case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 10:
        case 11: case 12: case 13: case 14: case 15: case 16: case 17: case 18: case 19: case 20:
        case TAGK_Void:
            isIdentical = 1;
            break;
        }
    }
    result.m_tag.m_n = isIdentical;
    result.m_tagk = TAGK_Bool;
#ifndef __mips__
    return result;
#endif
}
