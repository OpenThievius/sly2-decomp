// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "tn.h"
#include "sw.h"
#include "bytes8.h"

#define OBJECT_FLAG_SET 2

extern "C" {
extern const QW D_002C41C0;
extern const BYTES8 D_002C41D0;
void InitXfm(void *);
void SetAloFreezeMode(void *, int);
void InitCameraZone(TN *ptn)
{
    InitXfm(ptn);
    const QW *initialValue = &D_002C41C0;
    ptn->dtPushIn = 2.0f;
    ptn->dtPullBack = 2.0f;
    ptn->gPushIn = 1.0f;
    ptn->gPullBack = 1.0f;
    ptn->ifollow = TNFOLLOW_DEFAULT;
    ptn->clqLook = *initialValue;
    *(BYTES8 *)&ptn->lmLook = D_002C41D0;
    ptn->tnsOverride = TN_NO_OVERRIDE;
    ptn->flags = FTND_FORWARD | FTND_REVERSE | FTND_FREE;
    SetAloFreezeMode(ptn, 1);
    if (!(ptn->grfSw & 1))
        ptn->pgrfentry->grf |= OBJECT_FLAG_SET;
    else
        ptn->grfSw |= OBJECT_FLAG_SET;
}
}
