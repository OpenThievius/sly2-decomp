/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
#include "splicenodes.h"

struct CFrame;

void CFrame_DeletingDestructor(struct CFrame *pframe, unsigned grf);
void __builtin_delete(void *pv);

/* CFramePtr destructor (the pointer is its one word): drops the reference, deleting the frame at zero and the pointer itself when bit 0 of flags is set. */
void ReleaseCFramePtr(struct CFrame **ppframe, s32 flags) {
    struct CFrame *pframe;
    s32 refs;

    pframe = *ppframe;
    if (pframe != 0) {
        refs = pframe->node.cref - 1;
        pframe->node.cref = refs;
        if (refs == 0) {
            CFrame_DeletingDestructor(pframe, 3);
        }
    }
    if (flags & 1) {
        __builtin_delete(ppframe);
    }
}
