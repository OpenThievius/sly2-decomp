// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
#include "sly2.h"
#include "rip.h"
extern SW B_003DD490;
struct SLOTHEAP;
extern "C" void FreeSlotheapPv(SLOTHEAP *heap, void *item);

void ReleaseRip(RIP *rip)
{
    int cref = rip->cref - 1;
    rip->cref = cref;
    if (cref != 0)
        return;
    rip->Release();
    RIPSUB *sub = rip->psub;
    if (sub != 0) {
        do {
            LO *lo = sub->plo;
            lo->HandleMessage(8, rip);
            RIPSUB *next = sub->psubNext;
            FreeSlotheapPv(&B_003DD490.slotheapSubscriber, sub);
            sub = next;
        } while (sub != 0);
    }
    rip->psub = 0;
    FreeSlotheapPv(&B_003DD490.slotheapRip, rip);
}
