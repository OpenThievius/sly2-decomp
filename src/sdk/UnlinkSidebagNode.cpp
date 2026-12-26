// SPDX-License-Identifier: GPL-3.0-or-later
#include "splicesizes.h"
#include "gcnode.h"
typedef GCNODE<SIDEBAG_SIZE> SIDEBAGNODE;
extern "C" {
extern SIDEBAGNODE *B_002DD2C0;
extern SIDEBAGNODE *B_002DD2C8;
extern SIDEBAGNODE *B_002DD2CC;
extern SIDEBAGNODE *B_00452138[];

void UnlinkSidebagNode(SIDEBAGNODE *node) {
    SIDEBAGNODE *prev;
    SIDEBAGNODE *next;
    unsigned prevIndex = node->links.prevIndex;
    unsigned prevPool = node->links.prevChunk;
    if (prevIndex == 0 && prevPool == 0)
        prev = 0;
    else
        prev = B_00452138[prevPool] + prevIndex;
    unsigned nextIndex = node->links.nextIndex;
    unsigned nextPool = node->links.nextChunk;
    if (nextIndex == 0 && nextPool == 0)
        next = 0;
    else
        next = B_00452138[nextPool] + nextIndex;
    if (node == B_002DD2C8)
        B_002DD2C8 = next;
    if (prev) {
        prev->links.nextIndex = node->links.nextIndex;
        prev->links.nextChunk = node->links.nextChunk;
    } else if (node == B_002DD2C0) {
        B_002DD2C0 = next;
    } else if (node == B_002DD2CC) {
        B_002DD2CC = next;
    }
    if (next) {
        next->links.prevIndex = node->links.prevIndex;
        next->links.prevChunk = node->links.prevChunk;
    }
}
}
