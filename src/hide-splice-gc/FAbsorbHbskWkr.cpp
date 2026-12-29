// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "hbsk.h"
#include "jt.h"
#include "binoc.h"
#include "types.h"
extern "C" int FAbsorbSoWkr(SO *, WKR *);
extern "C" char g_sw;
struct HITFX;
struct LO;
extern "C" s128 PosLoWorld(LO *plo);
extern "C" struct HITFX *SpawnSwHitFx(SW *sw, int kind, QW pos, LO *arg);
extern "C" void SetBinocState(BINOC *binoc, int state);
extern "C" void SetHbskHbsks(HBSK *, int);
extern "C" int FAbsorbHbskWkr(HBSK *phbsk, WKR *pwkr)
{
    if (FAbsorbSoWkr(phbsk, pwkr) == 0)
        return 0;
    if (phbsk->hbsks != 3) {
        if ((pwkr->flags & 8) != 0) {
            SpawnSwHitFx((SW *)&g_sw, 0, PosLoWorld(phbsk), phbsk);
            JT *pjt = phbsk->pjt;
            if (pjt != 0) {
                SetBinocState((BINOC *)pjt->PvBinoc(), BINOCS_Nil);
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
