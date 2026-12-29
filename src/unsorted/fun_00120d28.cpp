#include "cref.h"
#include "timedcall.h"

extern "C" CRef *RefOpLength(CRef *arg0, int unused_a1, CRef *arg2) {
    CPair *node;

    int count = 0;
    if (arg2->m_tagk == TAGK_Pair) {
        node = arg2->m_tag.m_ppair;
        if (node != 0) {
            do {
                node = node->next;
                count += 1;
            } while (node != 0);
        }
    }
    arg0->m_tag.m_n = count;
    arg0->m_tagk = TAGK_S32;
    return arg0;
}
