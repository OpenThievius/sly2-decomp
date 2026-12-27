// SPDX-License-Identifier: GPL-3.0-or-later
#include "sidebag.h"
extern "C" {
extern SIDEBAG *B_002DD2C0;
extern SIDEBAG *B_002DD2C8;
extern SIDEBAG *B_002DD2CC;
extern SIDEBAG *B_00452138[];

void UnlinkSidebagNode(SIDEBAG *node) {
    SIDEBAG *prev;
    SIDEBAG *next;
    unsigned prevIndex = node->node.prevIndex;
    unsigned prevPool = node->node.prevChunk;
    if (prevIndex == 0 && prevPool == 0)
        prev = 0;
    else
        prev = B_00452138[prevPool] + prevIndex;
    unsigned nextIndex = node->node.nextIndex;
    unsigned nextPool = node->node.nextChunk;
    if (nextIndex == 0 && nextPool == 0)
        next = 0;
    else
        next = B_00452138[nextPool] + nextIndex;
    if (node == B_002DD2C8)
        B_002DD2C8 = next;
    if (prev) {
        prev->node.nextIndex = node->node.nextIndex;
        prev->node.nextChunk = node->node.nextChunk;
    } else if (node == B_002DD2C0) {
        B_002DD2C0 = next;
    } else if (node == B_002DD2CC) {
        B_002DD2CC = next;
    }
    if (next) {
        next->node.prevIndex = node->node.prevIndex;
        next->node.prevChunk = node->node.prevChunk;
    }
}
}
