// SPDX-License-Identifier: GPL-3.0-or-later
#include "splicesizes.h"
#include "types.h"
#include "gcnode.h"
#include "sw.h"
typedef GCNODE<METHOD_SIZE> METHODNODE;
void FreeSlotheapPv(SLOTHEAP *pslotheap, void *pv);
extern "C" {
extern METHODNODE *B_002DD2D0;
extern METHODNODE *B_002DD2D8;
extern METHODNODE *B_00452160[];
extern SLOTHEAP B_00452170;
extern unsigned g_2dd598[];
void func_00256120(METHODNODE *);
}

static inline METHODNODE *MethodNodeFromLink(unsigned index, unsigned pool) {
    if (index == 0 && pool == 0)
        return 0;
    return B_00452160[pool] + index;
}

extern "C" void func_00257C18(void) {
    METHODNODE *pnode;
    for (pnode = B_002DD2D0; pnode != B_002DD2D8;) {
        if (pnode->links.gen != g_2dd598[0])
            pnode->links.gen = g_2dd598[0];
        METHODNODE *pnodeNext = MethodNodeFromLink(pnode->links.nextIndex, pnode->links.nextChunk);
        pnode = pnodeNext;
    }
    while (pnode != 0) {
        METHODNODE *pnodeDead = pnode;
        METHODNODE *pnodeNext = MethodNodeFromLink(pnodeDead->links.nextIndex, pnodeDead->links.nextChunk);
        pnode = pnodeNext;
        if (pnodeDead->links.gen != g_2dd598[0]) {
            func_00256120(pnodeDead);
            FreeSlotheapPv(&B_00452170, pnodeDead);
        }
    }
}
