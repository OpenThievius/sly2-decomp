// SPDX-License-Identifier: GPL-3.0-or-later
#include "splicesizes.h"
#include "gcnode.h"
typedef GCNODE<PROC_SIZE> PROCNODE;
extern "C" {
extern PROCNODE *g_pprocFirst;
extern PROCNODE *g_pprocMark;
extern PROCNODE *g_pprocRoot;
extern PROCNODE *g_apchunkProc[];

void UnlinkProcNode(PROCNODE *node) {
    PROCNODE *prev;
    PROCNODE *next;
    unsigned prevIndex = node->links.prevIndex;
    unsigned prevPool = node->links.prevChunk;
    if (prevIndex == 0 && prevPool == 0)
        prev = 0;
    else
        prev = g_apchunkProc[prevPool] + prevIndex;
    unsigned nextIndex = node->links.nextIndex;
    unsigned nextPool = node->links.nextChunk;
    if (nextIndex == 0 && nextPool == 0)
        next = 0;
    else
        next = g_apchunkProc[nextPool] + nextIndex;
    if (node == g_pprocMark)
        g_pprocMark = next;
    if (prev) {
        prev->links.nextIndex = node->links.nextIndex;
        prev->links.nextChunk = node->links.nextChunk;
    } else if (node == g_pprocFirst) {
        g_pprocFirst = next;
    } else if (node == g_pprocRoot) {
        g_pprocRoot = next;
    }
    if (next) {
        next->links.prevIndex = node->links.prevIndex;
        next->links.prevChunk = node->links.prevChunk;
    }
}
}
