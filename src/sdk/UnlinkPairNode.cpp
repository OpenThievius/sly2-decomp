// SPDX-License-Identifier: GPL-3.0-or-later
#include "splicesizes.h"
#include "gcnode.h"
typedef GCNODE<PAIR_SIZE> PAIRNODE;
extern "C" {
extern PAIRNODE *B_002DD280;
extern PAIRNODE *B_002DD288;
extern PAIRNODE *B_002DD28C;
extern PAIRNODE *B_00452098[];

void UnlinkPairNode(PAIRNODE *node) {
    PAIRNODE *prev;
    PAIRNODE *next;
    unsigned prevIndex = node->links.prevIndex;
    unsigned prevPool = node->links.prevChunk;
    if (prevIndex == 0 && prevPool == 0)
        prev = 0;
    else
        prev = B_00452098[prevPool] + prevIndex;
    unsigned nextIndex = node->links.nextIndex;
    unsigned nextPool = node->links.nextChunk;
    if (nextIndex == 0 && nextPool == 0)
        next = 0;
    else
        next = B_00452098[nextPool] + nextIndex;
    if (node == B_002DD288)
        B_002DD288 = next;
    if (prev) {
        prev->links.nextIndex = node->links.nextIndex;
        prev->links.nextChunk = node->links.nextChunk;
    } else if (node == B_002DD280) {
        B_002DD280 = next;
    } else if (node == B_002DD28C) {
        B_002DD28C = next;
    }
    if (next) {
        next->links.prevIndex = node->links.prevIndex;
        next->links.prevChunk = node->links.prevChunk;
    }
}
}
