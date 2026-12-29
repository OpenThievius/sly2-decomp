/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "splicesizes.h"
#include "sly2.h"
#include "gcnode.h"
extern "C" {
extern unsigned g_cchunkSidebag;
extern GCNODE<SIDEBAG_SIZE> *g_apchunkSidebag[];
}

/* the nodes are the slots of g_slotheapSidebag (splicesizes.h); a chunk is 0xC8 of them, as the heap's creation sets */
static inline void LocateGcNode(GCNODE<SIDEBAG_SIZE> *pnode, unsigned *pinode, unsigned *pichunk)
{
    for (unsigned ichunk = 0; ichunk < g_cchunkSidebag; ichunk++) {
        GCNODE<SIDEBAG_SIZE> *pvChunk = g_apchunkSidebag[ichunk];
        if (pvChunk <= pnode && pnode < (GCNODE<SIDEBAG_SIZE> *)((char *)pvChunk + SIDEBAG_SIZE * 0xC8)) {
            *pinode = (unsigned)(pnode - pvChunk);
            *pichunk = ichunk;
            return;
        }
    }
    *pinode = 0;
    *pichunk = 0;
}


extern "C" void LinkSidebagNode(void *pnode, GCNODE<SIDEBAG_SIZE> **ppnodeHead)
{
    GCNODE<SIDEBAG_SIZE> *pnodeAddress = (GCNODE<SIDEBAG_SIZE> *)pnode;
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
