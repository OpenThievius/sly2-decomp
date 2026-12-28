// SPDX-License-Identifier: GPL-3.0-or-later
#include "slotheaps.h"
#include "asega.h"
#include "sw.h"
extern SW g_sw;

extern "C" {
struct BASIC;
void Basic_FreeSubscribers(BASIC *basic);
struct CFrame;
void CFramePtr_Assign(struct CFrame **pptr, struct CFrame *frame);
void SidebagPtr_Assign(void *, void *);

void Asega_Release(ASEGA *pasega)
{
    s32 cref = pasega->cref - 1;
    pasega->cref = cref;
    if (cref <= 0) {
        CFramePtr_Assign(&pasega->pframe, 0);
        SidebagPtr_Assign(&pasega->psidebag, 0);
        Basic_FreeSubscribers(pasega);
        FreeSlotheapPv(&g_sw.slotheapAsega, pasega);
    }
}
}
