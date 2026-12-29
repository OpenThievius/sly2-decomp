/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "gcnode.h"
extern "C" {
void LinkVarbNode(void *, unsigned *);
extern unsigned g_pvarbFirst;
extern s32 g_2dd598;

GNODE *InitVarbNode(GNODE *pnode) {
    pnode->cref = 0;
    LinkVarbNode(pnode, &g_pvarbFirst);
    pnode->gen = g_2dd598;
    return pnode;
}
}
