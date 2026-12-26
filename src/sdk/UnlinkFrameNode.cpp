// SPDX-License-Identifier: GPL-3.0-or-later
#include "splicesizes.h"
#include "gcnode.h"
typedef GCNODE<FRAME_SIZE> FRAMENODE;
extern "C" {
extern FRAMENODE *B_002DD2A0;
extern FRAMENODE *B_002DD2A8;
extern FRAMENODE *B_002DD2AC;
extern FRAMENODE *B_004520E8[];

void UnlinkFrameNode(FRAMENODE *node) {
    FRAMENODE *prev;
    FRAMENODE *next;
    unsigned prevIndex = node->links.prevIndex;
    unsigned prevPool = node->links.prevChunk;
    if (prevIndex == 0 && prevPool == 0)
        prev = 0;
    else
        prev = B_004520E8[prevPool] + prevIndex;
    unsigned nextIndex = node->links.nextIndex;
    unsigned nextPool = node->links.nextChunk;
    if (nextIndex == 0 && nextPool == 0)
        next = 0;
    else
        next = B_004520E8[nextPool] + nextIndex;
    if (node == B_002DD2A8)
        B_002DD2A8 = next;
    if (prev) {
        prev->links.nextIndex = node->links.nextIndex;
        prev->links.nextChunk = node->links.nextChunk;
    } else if (node == B_002DD2A0) {
        B_002DD2A0 = next;
    } else if (node == B_002DD2AC) {
        B_002DD2AC = next;
    }
    if (next) {
        next->links.prevIndex = node->links.prevIndex;
        next->links.prevChunk = node->links.prevChunk;
    }
}
}
