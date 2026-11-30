/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "sly2.h"
#include "gcnode.h"
extern "C" {
extern unsigned B_002DD294;
extern struct NODE *B_004520C0[];
}

struct NODE { char b[0x18]; };
static inline void LocateGcNode(NODE *pnode, unsigned *pinode, unsigned *pichunk)
{
    for (unsigned ichunk = 0; ichunk < B_002DD294; ichunk++) {
        NODE *pvChunk = B_004520C0[ichunk];
        if (pvChunk <= pnode && pnode < (NODE *)((char *)pvChunk + 0xC000)) {
            *pinode = (unsigned)(pnode - pvChunk);
            *pichunk = ichunk;
            return;
        }
    }
    *pinode = 0;
    *pichunk = 0;
}


extern "C" void LinkVarbNode(void *pnode, NODE **ppnodeHead)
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
