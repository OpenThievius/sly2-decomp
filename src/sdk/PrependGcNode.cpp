/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "splicesizes.h"
#include "sly2.h"
#include "gcnode.h"
extern "C" {
extern unsigned g_2dd2d4;
extern GCNODE<METHOD_SIZE> *g_apchunkMethod[];
}

/* the nodes are the slots of g_slotheapMethod (splicesizes.h); a chunk is 0x100 of them, as the heap's creation sets */
static inline void LocateGcNode(GCNODE<METHOD_SIZE> *pnode, unsigned *pinode, unsigned *pichunk)
{
    for (unsigned ichunk = 0; ichunk < g_2dd2d4; ichunk++) {
        GCNODE<METHOD_SIZE> *pvChunk = g_apchunkMethod[ichunk];
        if (pvChunk <= pnode && pnode < (GCNODE<METHOD_SIZE> *)((char *)pvChunk + METHOD_SIZE * 0x100)) {
            *pinode = (unsigned)(pnode - pvChunk);
            *pichunk = ichunk;
            return;
        }
    }
    *pinode = 0;
    *pichunk = 0;
}


extern "C" void PrependGcNode(void *pnode, GCNODE<METHOD_SIZE> **ppnodeHead)
{
    GCNODE<METHOD_SIZE> *pnodeAddress = (GCNODE<METHOD_SIZE> *)pnode;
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
