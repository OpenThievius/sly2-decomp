// SPDX-License-Identifier: GPL-3.0-or-later
#include "sidebag.h"
extern "C" {
extern VARB *g_pvarbFirst;
extern VARB *g_pvarbMark;
extern VARB *g_pvarbRoot;
extern VARB *g_apchunkVarb[];

void UnlinkVarbNode(VARB *node) {
    VARB *prev;
    VARB *next;
    unsigned prevIndex = node->node.prevIndex;
    unsigned prevPool = node->node.prevChunk;
    if (prevIndex == 0 && prevPool == 0)
        prev = 0;
    else
        prev = g_apchunkVarb[prevPool] + prevIndex;
    unsigned nextIndex = node->node.nextIndex;
    unsigned nextPool = node->node.nextChunk;
    if (nextIndex == 0 && nextPool == 0)
        next = 0;
    else
        next = g_apchunkVarb[nextPool] + nextIndex;
    if (node == g_pvarbMark)
        g_pvarbMark = next;
    if (prev) {
        prev->node.nextIndex = node->node.nextIndex;
        prev->node.nextChunk = node->node.nextChunk;
    } else if (node == g_pvarbFirst) {
        g_pvarbFirst = next;
    } else if (node == g_pvarbRoot) {
        g_pvarbRoot = next;
    }
    if (next) {
        next->node.prevIndex = node->node.prevIndex;
        next->node.prevChunk = node->node.prevChunk;
    }
}
}
