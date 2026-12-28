// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "hbsk.h"
#include "jt.h"
#include "binoc.h"
extern "C" int FAbsorbSoWkr(SO *, WKR *);
extern "C" char B_003DD490;
struct LO;
extern "C" s128 PosLoWorld(LO *plo);
extern "C" struct HITFX *SpawnSwHitFx(void *, int, QW, HBSK *);
extern "C" void SetBinocState(void *, int);
extern "C" void SetHbskHbsks(HBSK *, int);
extern "C" int FAbsorbHbskWkr(HBSK *phbsk, WKR *pwkr)
{
    if (FAbsorbSoWkr(phbsk, pwkr) == 0)
        return 0;
    if (phbsk->hbsks != 3) {
        if ((pwkr->flags & 8) != 0) {
            SpawnSwHitFx(&B_003DD490, 0, PosLoWorld(phbsk), phbsk);
            JT *pjt = phbsk->pjt;
            if (pjt != 0) {
                SetBinocState(pjt->PvBinoc(), BINOCS_Nil);
                phbsk->pjt->SetMode(0);
            }
            SetHbskHbsks(phbsk, 3);
            void *apvArg[2];
            apvArg[0] = pwkr;
            apvArg[1] = &pwkr->grftak;
            phbsk->HandleSpliceEvent(0xB, 0, 2, (sptr)apvArg, 0);
        }
    }
    return 1;
}
