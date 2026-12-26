// SPDX-License-Identifier: GPL-3.0-or-later
#include "splicesizes.h"
#include "gcnode.h"
typedef GCNODE<VARB_SIZE> VARBNODE;
extern "C" {
extern VARBNODE *B_002DD290;
extern VARBNODE *B_002DD298;
extern VARBNODE *B_002DD29C;
extern VARBNODE *B_004520C0[];

void UnlinkVarbNode(VARBNODE *node) {
    VARBNODE *prev;
    VARBNODE *next;
    unsigned prevIndex = node->links.prevIndex;
    unsigned prevPool = node->links.prevChunk;
    if (prevIndex == 0 && prevPool == 0)
        prev = 0;
    else
        prev = B_004520C0[prevPool] + prevIndex;
    unsigned nextIndex = node->links.nextIndex;
    unsigned nextPool = node->links.nextChunk;
    if (nextIndex == 0 && nextPool == 0)
        next = 0;
    else
        next = B_004520C0[nextPool] + nextIndex;
    if (node == B_002DD298)
        B_002DD298 = next;
    if (prev) {
        prev->links.nextIndex = node->links.nextIndex;
        prev->links.nextChunk = node->links.nextChunk;
    } else if (node == B_002DD290) {
        B_002DD290 = next;
    } else if (node == B_002DD29C) {
        B_002DD29C = next;
    }
    if (next) {
        next->links.prevIndex = node->links.prevIndex;
        next->links.prevChunk = node->links.prevChunk;
    }
}
}
