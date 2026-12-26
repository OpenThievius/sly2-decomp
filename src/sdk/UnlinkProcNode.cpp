// SPDX-License-Identifier: GPL-3.0-or-later
#include "splicesizes.h"
#include "gcnode.h"
typedef GCNODE<PROC_SIZE> PROCNODE;
extern "C" {
extern PROCNODE *B_002DD2B0;
extern PROCNODE *B_002DD2B8;
extern PROCNODE *B_002DD2BC;
extern PROCNODE *B_00452110[];

void UnlinkProcNode(PROCNODE *node) {
    PROCNODE *prev;
    PROCNODE *next;
    unsigned prevIndex = node->links.prevIndex;
    unsigned prevPool = node->links.prevChunk;
    if (prevIndex == 0 && prevPool == 0)
        prev = 0;
    else
        prev = B_00452110[prevPool] + prevIndex;
    unsigned nextIndex = node->links.nextIndex;
    unsigned nextPool = node->links.nextChunk;
    if (nextIndex == 0 && nextPool == 0)
        next = 0;
    else
        next = B_00452110[nextPool] + nextIndex;
    if (node == B_002DD2B8)
        B_002DD2B8 = next;
    if (prev) {
        prev->links.nextIndex = node->links.nextIndex;
        prev->links.nextChunk = node->links.nextChunk;
    } else if (node == B_002DD2B0) {
        B_002DD2B0 = next;
    } else if (node == B_002DD2BC) {
        B_002DD2BC = next;
    }
    if (next) {
        next->links.prevIndex = node->links.prevIndex;
        next->links.prevChunk = node->links.prevChunk;
    }
}
}
