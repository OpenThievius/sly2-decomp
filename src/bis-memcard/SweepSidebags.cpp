// SPDX-License-Identifier: GPL-3.0-or-later
#include "splicesizes.h"
#include "types.h"
#include "gcnode.h"
typedef GCNODE<SIDEBAG_SIZE> SIDEBAGNODE;
struct SlotHeap257AB0;
extern "C" {
extern SIDEBAGNODE *B_002DD2C0;
extern SIDEBAGNODE *B_002DD2C8;
extern SIDEBAGNODE *B_00452138[];
extern SlotHeap257AB0 B_00452148;
extern unsigned g_2dd598[];
void UnlinkSidebagNode(SIDEBAGNODE *);
void FreeSlotheapPv(SlotHeap257AB0 *, void *);
}

static inline SIDEBAGNODE *SidebagNodeFromLink(unsigned index, unsigned pool) {
    if (index == 0 && pool == 0)
        return 0;
    return B_00452138[pool] + index;
}

extern "C" void SweepSidebags(void) {
    SIDEBAGNODE *current;
    for (current = B_002DD2C0; current != B_002DD2C8;) {
        if (current->links.gen != g_2dd598[0])
            current->links.gen = g_2dd598[0];
        SIDEBAGNODE *next;
        next = SidebagNodeFromLink(current->links.nextIndex, current->links.nextChunk);
        current = next;
    }
    while (current != 0) {
        SIDEBAGNODE *node = current;
        SIDEBAGNODE *next;
        next = SidebagNodeFromLink(node->links.nextIndex, node->links.nextChunk);
        current = next;
        if (node->links.gen != g_2dd598[0]) {
            UnlinkSidebagNode(node);
            FreeSlotheapPv(&B_00452148, node);
        }
    }
}
