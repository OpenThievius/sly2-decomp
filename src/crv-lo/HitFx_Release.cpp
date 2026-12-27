// SPDX-License-Identifier: GPL-3.0-or-later
#include "hitfx.h"
#include "sw.h"
extern SW B_003DD490;
void FreeSlotheapPv(SLOTHEAP *pslotheap, void *pv);
extern "C" {
void Basic_FreeSubscribers(BASIC *);
struct CFrame;
void CFramePtr_Assign(struct CFrame **pptr, struct CFrame *frame);
void SidebagPtr_Assign(CSidebag **, int);

void HitFx_Release(HITFX *phitfx)
{
    if (--phitfx->cRef <= 0) {
        CFramePtr_Assign(&phitfx->pframe, 0);
        SidebagPtr_Assign(&phitfx->psidebag, 0);
        Basic_FreeSubscribers(phitfx);
        FreeSlotheapPv(&B_003DD490.slotheapHitfx, phitfx);
    }
}
}
