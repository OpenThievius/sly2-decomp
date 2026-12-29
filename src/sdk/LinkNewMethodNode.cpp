/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "gcnode.h"
extern "C" {
void PrependGcNode(void *, unsigned *);
extern unsigned g_pmethodFirst;
extern s32 g_2dd598;

GNODE *LinkNewMethodNode(GNODE *pnode) {
    pnode->cref = 0;
    PrependGcNode(pnode, &g_pmethodFirst);
    pnode->gen = g_2dd598;
    return pnode;
}
}
