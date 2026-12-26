// SPDX-License-Identifier: GPL-3.0-or-later
#include "splicesizes.h"
#include "types.h"
#include "gcnode.h"
typedef GCNODE<METHOD_SIZE> METHODNODE;
struct SlotHeap257C18;
extern "C" {
extern METHODNODE *B_002DD2D0;
extern METHODNODE *B_002DD2D8;
extern METHODNODE *B_00452160[];
extern SlotHeap257C18 B_00452170;
extern unsigned g_2dd598[];
void func_00256120(METHODNODE *);
void FreeSlotheapPv(SlotHeap257C18 *, void *);
}

static inline METHODNODE *ProcNodeFromLink(unsigned index, unsigned pool) {
    if (index == 0 && pool == 0)
        return 0;
    return B_00452160[pool] + index;
}

extern "C" void func_00257C18(void) {
    METHODNODE *current;
    for (current = B_002DD2D0; current != B_002DD2D8;) {
        if (current->links.gen != g_2dd598[0])
            current->links.gen = g_2dd598[0];
        METHODNODE *next;
        next = ProcNodeFromLink(current->links.nextIndex, current->links.nextChunk);
        current = next;
    }
    while (current != 0) {
        METHODNODE *node = current;
        METHODNODE *next;
        next = ProcNodeFromLink(node->links.nextIndex, node->links.nextChunk);
        current = next;
        if (node->links.gen != g_2dd598[0]) {
            func_00256120(node);
            FreeSlotheapPv(&B_00452170, node);
        }
    }
}
