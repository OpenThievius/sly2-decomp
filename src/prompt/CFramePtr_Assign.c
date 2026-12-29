/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
#include "splicenodes.h"
struct CFrame;

void CFrame_DeletingDestructor(struct CFrame *pframe, unsigned grf);

void CFramePtr_Assign(struct CFrame **pptr, struct CFrame *frame) {
    struct CFrame *old;
    s32 count;

    if (frame != 0) {
        frame->node.cref += 1;
    }
    old = *pptr;
    if (old != 0) {
        count = old->node.cref - 1;
        old->node.cref = count;
        if (count == 0) {
            CFrame_DeletingDestructor(old, 3);
        }
    }
    *pptr = frame;
}
