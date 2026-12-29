/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "pairnode.h"
extern "C" {
extern unsigned g_cchunkPair;
extern PAIRNODE *g_apchunkPair[];
}

static inline void LocateGcNode(PAIRNODE *pnode, unsigned *pinode, unsigned *pichunk)
{
    for (unsigned ichunk = 0; ichunk < g_cchunkPair; ichunk++) {
        PAIRNODE *pchunk = g_apchunkPair[ichunk];
        if (pchunk <= pnode && pnode < pchunk + 0x2000) {
            *pinode = (unsigned)(pnode - pchunk);
            *pichunk = ichunk;
            return;
        }
    }
    *pinode = 0;
    *pichunk = 0;
}

extern "C" void LinkPairNode(PAIRNODE *pnode, PAIRNODE **ppnodeHead)
{
    unsigned inode;
    unsigned ichunk;
    LocateGcNode(pnode, &inode, &ichunk);
    PAIRNODE *pnodeOld = *ppnodeHead;
    if (pnodeOld != 0) {
        unsigned bits = inode & 0x1fff;
        pnodeOld->grf = (pnodeOld->grf & ~0x1fff) | bits;
        pnodeOld->grf = (pnodeOld->grf & ~0x6000) | ((ichunk & 3) << 13);
    }
    unsigned inodeOld;
    unsigned ichunkOld;
    LocateGcNode(*ppnodeHead, &inodeOld, &ichunkOld);
    int grf = (pnode->grf & 0xe000ffff) | ((inodeOld & 0x1fff) << 16);
    pnode->grf = (grf & 0x9fffffff) | ((ichunkOld & 3) << 29);
    *ppnodeHead = pnode;
}
