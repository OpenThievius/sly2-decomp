// SPDX-License-Identifier: GPL-3.0-or-later
#include "sidebag.h"
extern "C" {
extern VARB *B_002DD290;
extern VARB *B_002DD298;
extern VARB *B_002DD29C;
extern VARB *B_004520C0[];

void UnlinkVarbNode(VARB *node) {
    VARB *prev;
    VARB *next;
    unsigned prevIndex = node->node.prevIndex;
    unsigned prevPool = node->node.prevChunk;
    if (prevIndex == 0 && prevPool == 0)
        prev = 0;
    else
        prev = B_004520C0[prevPool] + prevIndex;
    unsigned nextIndex = node->node.nextIndex;
    unsigned nextPool = node->node.nextChunk;
    if (nextIndex == 0 && nextPool == 0)
        next = 0;
    else
        next = B_004520C0[nextPool] + nextIndex;
    if (node == B_002DD298)
        B_002DD298 = next;
    if (prev) {
        prev->node.nextIndex = node->node.nextIndex;
        prev->node.nextChunk = node->node.nextChunk;
    } else if (node == B_002DD290) {
        B_002DD290 = next;
    } else if (node == B_002DD29C) {
        B_002DD29C = next;
    }
    if (next) {
        next->node.prevIndex = node->node.prevIndex;
        next->node.prevChunk = node->node.prevChunk;
    }
}
}
