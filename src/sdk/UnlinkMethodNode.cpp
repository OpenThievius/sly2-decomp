// SPDX-License-Identifier: GPL-3.0-or-later
#include "splicesizes.h"
#include "gcnode.h"
typedef GCNODE<METHOD_SIZE> METHODNODE;
extern "C" {
extern METHODNODE *B_002DD2D0;
extern METHODNODE *B_002DD2D8;
extern METHODNODE *B_002DD2DC;
extern METHODNODE *B_00452160[];

void UnlinkMethodNode(METHODNODE *node) {
    METHODNODE *prev;
    METHODNODE *next;
    unsigned prevIndex = node->links.prevIndex;
    unsigned prevPool = node->links.prevChunk;
    if (prevIndex == 0 && prevPool == 0)
        prev = 0;
    else
        prev = B_00452160[prevPool] + prevIndex;
    unsigned nextIndex = node->links.nextIndex;
    unsigned nextPool = node->links.nextChunk;
    if (nextIndex == 0 && nextPool == 0)
        next = 0;
    else
        next = B_00452160[nextPool] + nextIndex;
    if (node == B_002DD2D8)
        B_002DD2D8 = next;
    if (prev) {
        prev->links.nextIndex = node->links.nextIndex;
        prev->links.nextChunk = node->links.nextChunk;
    } else if (node == B_002DD2D0) {
        B_002DD2D0 = next;
    } else if (node == B_002DD2DC) {
        B_002DD2DC = next;
    }
    if (next) {
        next->links.prevIndex = node->links.prevIndex;
        next->links.prevChunk = node->links.prevChunk;
    }
}
}
