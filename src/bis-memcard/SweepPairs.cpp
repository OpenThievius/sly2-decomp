// SPDX-License-Identifier: GPL-3.0-or-later
#include "splicesizes.h"
#include "gcnode.h"
typedef GCNODE<PAIR_SIZE> PAIRNODE;
struct SlotHeap2577E0;
extern "C" {
extern PAIRNODE *B_002DD280;
extern PAIRNODE *B_002DD288;
extern PAIRNODE *B_00452098[];
extern SlotHeap2577E0 B_004520A8;
extern unsigned g_2dd598[];
void UnlinkPairNode(PAIRNODE *);
void FreeSlotheapPv(SlotHeap2577E0 *, void *);
}

// Retail reads the pair links at +4 as bitfields: next index (bits 16-28), next pool (bits 29-30) and the
// collector mark (bit 31), the same layout UnlinkPairNode (0x2550F8) uses. The next node comes from a helper
// that takes index and pool as arguments: the extracted fields land in fresh temps, as in retail.
static inline PAIRNODE *PairNodeFromLink(unsigned index, unsigned pool) {
    if (index == 0 && pool == 0)
        return 0;
    return B_00452098[pool] + index;
}

extern "C" void SweepPairs(void) {
    PAIRNODE *current;
    for (current = B_002DD280; current != B_002DD288;) {
        if (current->links.gen != g_2dd598[0])
            current->links.gen = g_2dd598[0];
        PAIRNODE *next;
        next = PairNodeFromLink(current->links.nextIndex, current->links.nextChunk);
        current = next;
    }
    while (current != 0) {
        PAIRNODE *node = current;
        PAIRNODE *next;
        next = PairNodeFromLink(node->links.nextIndex, node->links.nextChunk);
        current = next;
        if (node->links.gen != g_2dd598[0]) {
            UnlinkPairNode(node);
            FreeSlotheapPv(&B_004520A8, node);
        }
    }
}
