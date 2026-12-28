// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
#include "jt.h"
#include "pausemenu.h"
#include "jobmenu.h"
#include "po_screen_api.h"
#include "binoc.h"
extern "C" {
extern PAUSEITEM D_002C00E8[];
extern PAUSEITEM B_002F65D0[];
extern PAUSEMENU B_003D9ED0;
extern SW B_003DD490;
extern JOBMENU B_003DA3C0;
extern char B_002E6550[];
extern PAUSELABELS D_002BFD38;
int FSwLoadBusy(struct SW *psw);
int CGc_FFindScreen(void *);
struct PO;
PO *PpoSwFocusBase(SW *psw);
int FIsBasicDerivedFrom(BASIC *pbasic, int cidBase);
void SetBinocState(BINOC *binoc, int state);
int IEpisodeCurrent();
s32 CidGetBasic(BASIC *pbasic);
}
/* Pushes the pause menu's first page with the items that apply now; 0 when the menu cannot open. */
extern "C" int OpenPauseMenu(PAUSEITEM *pitemCaller)
{
    if (B_003D9ED0.pblot == 0) return 0;
    if (FSwLoadBusy(&B_003DD490) != 0) return 0;
    if (CGc_FFindScreen(B_002E6550) != 0) return 0;
    void *ppo = PpoSwFocusBase(&B_003DD490);
    if (ppo != 0) {
        if (FIsBasicDerivedFrom((BASIC *)ppo, CID_JT) != 0)
            SetBinocState((BINOC *)((JT *)ppo)->PvBinoc(), BINOCS_Nil);
    }
    if (func_002127C8() == 0) return 0;
    PAUSEITEM *source = D_002C00E8;
    PAUSEITEM *dest = B_002F65D0;
    for (unsigned index = 0; index < 7; index++, source++) {
        int show = 1;
        switch (source->kind) {
        case 0x2C:
            break;
        case 0x6A:
            show = 0;
            if (B_003DA3C0.pblot != 0 && IEpisodeCurrent() != 0)
                show = 1;
            break;
        case 0x6B:
            show = 0;
            if (B_003DD490.pjobCurrent != 0 && IEpisodeCurrent() != 0)
                show = 1;
            break;
        case 0x43:
            show = 0;
            if (ppo != 0) {
                int cid = CidGetBasic((BASIC *)ppo);
                if (cid < 0x38) {
                    if (cid >= 0x35) show = 1;
                }
            }
            break;
        case 0x42:
            show = IEpisodeCurrent() != 0;
            break;
        }
        if (show) {
            *dest = *source;
            dest++;
        }
    }
    PauseMenu_Push(&B_003D9ED0, (int)(dest - B_002F65D0), B_002F65D0, B_003D9ED0.pblot, &D_002BFD38);
    if (pitemCaller != 0)
        pitemCaller->grf |= PAUSEITEMF_KeepOpen;
    return 1;
}
