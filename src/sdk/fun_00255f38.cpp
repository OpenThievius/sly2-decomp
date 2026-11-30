/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "sly2.h"
#include "gcnode.h"
extern "C" {
extern unsigned g_2dd2d4;
extern struct NODE *B_00452160[];
}

struct NODE { char b[0x14]; };
static inline void LocateGcNode(NODE *pnode, unsigned *pinode, unsigned *pichunk)
{
    for (unsigned ichunk = 0; ichunk < g_2dd2d4; ichunk++) {
        NODE *pvChunk = B_00452160[ichunk];
        if (pvChunk <= pnode && pnode < (NODE *)((char *)pvChunk + 0x1400)) {
            *pinode = (unsigned)(pnode - pvChunk);
            *pichunk = ichunk;
            return;
        }
    }
    *pinode = 0;
    *pichunk = 0;
}


extern "C" void func_00255F38(void *pnode, NODE **ppnodeHead)
{
    NODE *pnodeAddress = (NODE *)pnode;
    unsigned inode;
    unsigned ichunk;
    LocateGcNode(pnodeAddress, &inode, &ichunk);
    if (*ppnodeHead != 0) {
        GNODE *pold = (GNODE *)*ppnodeHead;
        pold->prevIndex = inode;
        pold->prevChunk = ichunk;
    }
    unsigned inodeOld;
    unsigned ichunkOld;
    LocateGcNode(*ppnodeHead, &inodeOld, &ichunkOld);
    GNODE *pnew = (GNODE *)pnode;
    pnew->nextIndex = inodeOld;
    pnew->nextChunk = ichunkOld;
    *ppnodeHead = pnodeAddress;
}
