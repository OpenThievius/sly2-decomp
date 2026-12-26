// SPDX-License-Identifier: GPL-3.0-or-later
#include "splicesizes.h"
#include "types.h"
#include "gcnode.h"
typedef GCNODE<VARB_SIZE> VARBNODE;
struct SlotHeap257678;
extern "C" {
extern VARBNODE *B_002DD290;
extern VARBNODE *B_002DD298;
extern VARBNODE *B_004520C0[];
extern SlotHeap257678 B_004520D0;
extern unsigned g_2dd598[];
void UnlinkVarbNode(VARBNODE *);
void FreeSlotheapPv(SlotHeap257678 *, void *);
}

static inline VARBNODE *VarbNodeFromLink(unsigned index, unsigned pool) {
    if (index == 0 && pool == 0)
        return 0;
    return B_004520C0[pool] + index;
}

extern "C" void SweepVarbs(void) {
    VARBNODE *current;
    for (current = B_002DD290; current != B_002DD298;) {
        if (current->links.gen != g_2dd598[0])
            current->links.gen = g_2dd598[0];
        VARBNODE *next;
        next = VarbNodeFromLink(current->links.nextIndex, current->links.nextChunk);
        current = next;
    }
    while (current != 0) {
        VARBNODE *node = current;
        VARBNODE *next;
        next = VarbNodeFromLink(node->links.nextIndex, node->links.nextChunk);
        current = next;
        if (node->links.gen != g_2dd598[0]) {
            UnlinkVarbNode(node);
            FreeSlotheapPv(&B_004520D0, node);
        }
    }
}
