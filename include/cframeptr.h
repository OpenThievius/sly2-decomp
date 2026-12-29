/* SPDX-License-Identifier: GPL-3.0-or-later */
/* A counted pointer to a splice frame (splicenodes.h), released by its destructor. C++ only. */
#ifndef SLY2_CFRAMEPTR_H
#define SLY2_CFRAMEPTR_H
#include "splicenodes.h"

extern "C" void CFrame_DeletingDestructor(CFrame *pframe, unsigned grf);

struct CFramePtr {
    CFrame *pframe;
    ~CFramePtr()
    {
        CFrame *held = pframe;
        if (held != 0) {
            if (--held->node.cref == 0)
                CFrame_DeletingDestructor(held, 3);
        }
    }
};
#endif
