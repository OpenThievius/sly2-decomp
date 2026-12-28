// SPDX-License-Identifier: GPL-3.0-or-later
#include "lo.h"
#include "sw.h"
#include "stgswitch.h"
#include "stepguard.h"
struct JOBMGR;

extern "C" {
int FStgSwitchDone(STGSWITCH *);
int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
PO *PpoSwFocusBase(SW *);
void RunStgSwitchStage(STGSWITCH *, STGNODE *);
int FStgSwitchInStageRange(STGSWITCH *);
s128 PosLoWorld(LO *plo);
struct HITFX *SpawnSwHitFx(SW *, int, QW, LO *);
void bevy_camera_follow_activity(JOBMGR *mgr, int event, void *arg);
extern SW g_sw;
extern JOBMGR g_jobmgr[];

void RunStgSwitch(STGSWITCH *psw)
{
    if (FStgSwitchDone(psw) != 0)
        return;
    if (psw->ploHit == (LO *)PpoSwFocusBase(&g_sw)) {
        psw->grfFx = GRFSTGFX_Jolt | GRFSTGFX_Rumble | GRFSTGFX_Break;
    } else if (psw->kind == 0x100 || psw->kind == 0x10000) {
        psw->grfFx = GRFSTGFX_Break;
    } else if (psw->kind == 0x20000) {
        psw->grfFx = GRFSTGFX_Break;
    } else if (psw->ploHit == 0) {
        psw->grfFx = 0;
    } else if (FIsBasicDerivedFrom(psw->ploHit, 0x3B) != 0) {
        psw->grfFx = GRFSTGFX_Break;
    } else {
        psw->grfFx = 0;
    }
    psw->HandleSpliceEvent(0x10, 0, 0, 0, 0);
    if (psw->grfFx & GRFSTGFX_Cancel)
        return;
    STGNODE *pnode = &psw->anode[psw->istage];
    RunStgSwitchStage(psw, psw->anode - 1);
    RunStgSwitchStage(psw, pnode);
    if (psw->ploHit == 0 || !FIsBasicDerivedFrom(psw->ploHit, CID_STEPGUARD) || FIsBasicDerivedFrom(psw->ploHit, 0x3C) != 0)
        SpawnSwHitFx(&g_sw, 0, PosLoWorld(psw), psw->ploHit);
    if (pnode->fForward > 0) {
        psw->fPending++;
        if (psw->fPending >= pnode->fForward) {
            psw->fPending = 0;
            psw->istage++;
            if (psw->istage >= psw->cstage) {
                psw->PostMessage(0x10, psw);
                psw->HandleSpliceEvent(5, 0, 0, 0, 0);
                bevy_camera_follow_activity(g_jobmgr, 0x11, psw);
            }
        }
    }
    if (FStgSwitchInStageRange(psw) != 0) {
        pnode = &psw->anode[psw->istage];
        if (pnode->fForward <= 0) {
            for (int iclass = 0; iclass < psw->cclass; iclass++)
                psw->aclass[iclass].field_0x4 = 0;
        }
    }
}
}
