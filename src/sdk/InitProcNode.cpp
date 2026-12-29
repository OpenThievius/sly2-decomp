/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "gcnode.h"
extern "C" {
void LinkProcNode(void *, unsigned *);
extern unsigned g_pprocFirst;
extern s32 g_2dd598;

GNODE *InitProcNode(GNODE *pnode) {
    pnode->cref = 0;
    LinkProcNode(pnode, &g_pprocFirst);
    pnode->gen = g_2dd598;
    return pnode;
}
}
