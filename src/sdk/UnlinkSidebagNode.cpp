// SPDX-License-Identifier: GPL-3.0-or-later
#include "sidebag.h"
extern "C" {
extern SIDEBAG *g_psidebagFirst;
extern SIDEBAG *g_psidebagMark;
extern SIDEBAG *g_psidebagRoot;
extern SIDEBAG *g_apchunkSidebag[];

void UnlinkSidebagNode(SIDEBAG *node) {
    SIDEBAG *prev;
    SIDEBAG *next;
    unsigned prevIndex = node->node.prevIndex;
    unsigned prevPool = node->node.prevChunk;
    if (prevIndex == 0 && prevPool == 0)
        prev = 0;
    else
        prev = g_apchunkSidebag[prevPool] + prevIndex;
    unsigned nextIndex = node->node.nextIndex;
    unsigned nextPool = node->node.nextChunk;
    if (nextIndex == 0 && nextPool == 0)
        next = 0;
    else
        next = g_apchunkSidebag[nextPool] + nextIndex;
    if (node == g_psidebagMark)
        g_psidebagMark = next;
    if (prev) {
        prev->node.nextIndex = node->node.nextIndex;
        prev->node.nextChunk = node->node.nextChunk;
    } else if (node == g_psidebagFirst) {
        g_psidebagFirst = next;
    } else if (node == g_psidebagRoot) {
        g_psidebagRoot = next;
    }
    if (next) {
        next->node.prevIndex = node->node.prevIndex;
        next->node.prevChunk = node->node.prevChunk;
    }
}
}
