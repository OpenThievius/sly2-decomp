// SPDX-License-Identifier: GPL-3.0-or-later
#include "splicesizes.h"
#include "gcnode.h"
typedef GCNODE<METHOD_SIZE> METHODNODE;
extern "C" {
extern METHODNODE *g_pmethodFirst;
extern METHODNODE *g_pmethodMark;
extern METHODNODE *g_pmethodRoot;
extern METHODNODE *g_apchunkMethod[];

void UnlinkMethodNode(METHODNODE *node) {
    METHODNODE *prev;
    METHODNODE *next;
    unsigned prevIndex = node->links.prevIndex;
    unsigned prevPool = node->links.prevChunk;
    if (prevIndex == 0 && prevPool == 0)
        prev = 0;
    else
        prev = g_apchunkMethod[prevPool] + prevIndex;
    unsigned nextIndex = node->links.nextIndex;
    unsigned nextPool = node->links.nextChunk;
    if (nextIndex == 0 && nextPool == 0)
        next = 0;
    else
        next = g_apchunkMethod[nextPool] + nextIndex;
    if (node == g_pmethodMark)
        g_pmethodMark = next;
    if (prev) {
        prev->links.nextIndex = node->links.nextIndex;
        prev->links.nextChunk = node->links.nextChunk;
    } else if (node == g_pmethodFirst) {
        g_pmethodFirst = next;
    } else if (node == g_pmethodRoot) {
        g_pmethodRoot = next;
    }
    if (next) {
        next->links.prevIndex = node->links.prevIndex;
        next->links.prevChunk = node->links.prevChunk;
    }
}
}
