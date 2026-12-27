// SPDX-License-Identifier: GPL-3.0-or-later
#include "timedcall.h"
extern "C" {
extern CPair *B_002DD280;
extern CPair *B_002DD288;
extern CPair *B_002DD28C;
extern CPair *B_00452098[];

void UnlinkPairNode(CPair *node) {
    CPair *prev;
    CPair *next;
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
