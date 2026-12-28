// SPDX-License-Identifier: GPL-3.0-or-later
#include "alloc.h"
#include "goalpost.h"

#define POSTPAIR_MAX 32

extern "C" {
void *AllocateZeroedFrontMemory(ALLOCREQ *request);
void LoadStepFromBrx(STEPGUARD *pstep, struct BufferedStream *pbis);

/* LoadGuardPosts */
void LoadStepguardPostsFromBrx(STEPGUARDPOSTS *pguard, BufferedStream *pbis)
{
    ALLOCREQ request;

    request.cb = POSTPAIR_MAX * sizeof(POSTPAIR);
    request.cbAlign = 0x10;
    pguard->apost = (POSTPAIR *)AllocateZeroedFrontMemory(&request);
    LoadStepFromBrx(pguard, pbis);
    pguard->tickPick = 0x7FFFFFFF;
}
}
