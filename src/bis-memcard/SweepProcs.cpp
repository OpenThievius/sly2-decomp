// SPDX-License-Identifier: GPL-3.0-or-later
#include "splicesizes.h"
#include "types.h"
#include "gcnode.h"
typedef GCNODE<PROC_SIZE> PROCNODE;
struct SlotHeap257948;
extern "C" {
extern PROCNODE *B_002DD2B0;
extern PROCNODE *B_002DD2B8;
extern PROCNODE *B_00452110[];
extern SlotHeap257948 B_00452120;
extern unsigned g_2dd598[];
void UnlinkProcNode(PROCNODE *);
void FreeSlotheapPv(SlotHeap257948 *, void *);
}

static inline PROCNODE *ProcNodeFromLink(unsigned index, unsigned pool) {
    if (index == 0 && pool == 0)
        return 0;
    return B_00452110[pool] + index;
}

extern "C" void SweepProcs(void) {
    PROCNODE *current;
    for (current = B_002DD2B0; current != B_002DD2B8;) {
        if (current->links.gen != g_2dd598[0])
            current->links.gen = g_2dd598[0];
        PROCNODE *next;
        next = ProcNodeFromLink(current->links.nextIndex, current->links.nextChunk);
        current = next;
    }
    while (current != 0) {
        PROCNODE *node = current;
        PROCNODE *next;
        next = ProcNodeFromLink(node->links.nextIndex, node->links.nextChunk);
        current = next;
        if (node->links.gen != g_2dd598[0]) {
            UnlinkProcNode(node);
            FreeSlotheapPv(&B_00452120, node);
        }
    }
}
