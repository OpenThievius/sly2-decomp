// SPDX-License-Identifier: GPL-3.0-or-later
#include "splicesizes.h"
#include "types.h"
#include "gcnode.h"
typedef GCNODE<FRAME_SIZE> FRAMENODE;
struct SlotHeap257510;
extern "C" {
extern FRAMENODE *B_002DD2A0;
extern FRAMENODE *B_002DD2A8;
extern FRAMENODE *B_004520E8[];
extern SlotHeap257510 B_004520F8;
extern unsigned g_2dd598[];
void UnlinkFrameNode(FRAMENODE *);
void FreeSlotheapPv(SlotHeap257510 *, void *);
}

static inline FRAMENODE *FrameNodeFromLink(unsigned index, unsigned pool) {
    if (index == 0 && pool == 0)
        return 0;
    return B_004520E8[pool] + index;
}

extern "C" void SweepFrames(void) {
    FRAMENODE *current;
    for (current = B_002DD2A0; current != B_002DD2A8;) {
        if (current->links.gen != g_2dd598[0])
            current->links.gen = g_2dd598[0];
        FRAMENODE *next;
        next = FrameNodeFromLink(current->links.nextIndex, current->links.nextChunk);
        current = next;
    }
    while (current != 0) {
        FRAMENODE *node = current;
        FRAMENODE *next;
        next = FrameNodeFromLink(node->links.nextIndex, node->links.nextChunk);
        current = next;
        if (node->links.gen != g_2dd598[0]) {
            UnlinkFrameNode(node);
            FreeSlotheapPv(&B_004520F8, node);
        }
    }
}
