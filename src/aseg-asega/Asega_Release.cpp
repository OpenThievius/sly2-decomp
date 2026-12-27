// SPDX-License-Identifier: GPL-3.0-or-later
#include "asega.h"
#include "sw.h"
extern SW B_003DD490;

void FreeSlotheapPv(SLOTHEAP *pslotheap, void *pv);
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
        FreeSlotheapPv(&B_003DD490.slotheapAsega, pasega);
    }
}
}
