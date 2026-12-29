/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "gcnode.h"
extern "C" {
void LinkPairNode(GNODE *, GNODE **);
extern GNODE *g_ppairFirst;
extern s32 g_2dd598;

GNODE *LinkNewPairNode(GNODE *pnode) {
    pnode->cref = 0;
    LinkPairNode(pnode, &g_ppairFirst);
    pnode->gen = g_2dd598;
    return pnode;
}
}
