// SPDX-License-Identifier: GPL-3.0-or-later
#include "timedcall.h"
extern "C" {
extern CPair *g_ppairFirst;
extern CPair *g_ppairMark;
extern CPair *g_ppairRoot;
extern CPair *g_apchunkPair[];

void UnlinkPairNode(CPair *node) {
    CPair *prev;
    CPair *next;
    unsigned prevIndex = node->links.prevIndex;
    unsigned prevPool = node->links.prevChunk;
    if (prevIndex == 0 && prevPool == 0)
        prev = 0;
    else
        prev = g_apchunkPair[prevPool] + prevIndex;
    unsigned nextIndex = node->links.nextIndex;
    unsigned nextPool = node->links.nextChunk;
    if (nextIndex == 0 && nextPool == 0)
        next = 0;
    else
        next = g_apchunkPair[nextPool] + nextIndex;
    if (node == g_ppairMark)
        g_ppairMark = next;
    if (prev) {
        prev->links.nextIndex = node->links.nextIndex;
        prev->links.nextChunk = node->links.nextChunk;
    } else if (node == g_ppairFirst) {
        g_ppairFirst = next;
    } else if (node == g_ppairRoot) {
        g_ppairRoot = next;
    }
    if (next) {
        next->links.prevIndex = node->links.prevIndex;
        next->links.prevChunk = node->links.prevChunk;
    }
}
}
