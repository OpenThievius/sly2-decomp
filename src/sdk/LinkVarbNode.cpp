/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "splicesizes.h"
#include "sly2.h"
#include "gcnode.h"
extern "C" {
extern unsigned g_cchunkVarb;
extern GCNODE<VARB_SIZE> *g_apchunkVarb[];
}

/* the nodes are the slots of g_slotheapVarb (splicesizes.h); a chunk is 0x800 of them, as the heap's creation sets */
static inline void LocateGcNode(GCNODE<VARB_SIZE> *pnode, unsigned *pinode, unsigned *pichunk)
{
    for (unsigned ichunk = 0; ichunk < g_cchunkVarb; ichunk++) {
        GCNODE<VARB_SIZE> *pvChunk = g_apchunkVarb[ichunk];
        if (pvChunk <= pnode && pnode < (GCNODE<VARB_SIZE> *)((char *)pvChunk + VARB_SIZE * 0x800)) {
            *pinode = (unsigned)(pnode - pvChunk);
            *pichunk = ichunk;
            return;
        }
    }
    *pinode = 0;
    *pichunk = 0;
}


extern "C" void LinkVarbNode(void *pnode, GCNODE<VARB_SIZE> **ppnodeHead)
{
    GCNODE<VARB_SIZE> *pnodeAddress = (GCNODE<VARB_SIZE> *)pnode;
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
