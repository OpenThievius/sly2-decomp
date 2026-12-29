// SPDX-License-Identifier: GPL-3.0-or-later
#include "splicesizes.h"
#include "gcnode.h"
typedef GCNODE<FRAME_SIZE> FRAMENODE;
extern "C" {
extern FRAMENODE *g_pframeFirst;
extern FRAMENODE *g_pframeMark;
extern FRAMENODE *g_pframeRoot;
extern FRAMENODE *g_apchunkFrame[];

void UnlinkFrameNode(FRAMENODE *node) {
    FRAMENODE *prev;
    FRAMENODE *next;
    unsigned prevIndex = node->links.prevIndex;
    unsigned prevPool = node->links.prevChunk;
    if (prevIndex == 0 && prevPool == 0)
        prev = 0;
    else
        prev = g_apchunkFrame[prevPool] + prevIndex;
    unsigned nextIndex = node->links.nextIndex;
    unsigned nextPool = node->links.nextChunk;
    if (nextIndex == 0 && nextPool == 0)
        next = 0;
    else
        next = g_apchunkFrame[nextPool] + nextIndex;
    if (node == g_pframeMark)
        g_pframeMark = next;
    if (prev) {
        prev->links.nextIndex = node->links.nextIndex;
        prev->links.nextChunk = node->links.nextChunk;
    } else if (node == g_pframeFirst) {
        g_pframeFirst = next;
    } else if (node == g_pframeRoot) {
        g_pframeRoot = next;
    }
    if (next) {
        next->links.prevIndex = node->links.prevIndex;
        next->links.prevChunk = node->links.prevChunk;
    }
}
}
