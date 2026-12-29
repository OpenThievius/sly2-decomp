// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
#include "jt.h"
#include "pausemenu.h"
#include "jobmenu.h"
#include "po_screen_api.h"
#include "binoc.h"
extern "C" {
extern PAUSEITEM D_002C00E8[];
extern PAUSEITEM g_apauseitemPause[];
extern PAUSEMENU g_pausemenu;
extern SW g_sw;
extern JOBMENU g_jobmenu;
extern char g_memcardmenu[];
extern PAUSELABELS g_pauselabelsMenu;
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
    if (g_pausemenu.pblot == 0) return 0;
    if (FSwLoadBusy(&g_sw) != 0) return 0;
    if (CGc_FFindScreen(g_memcardmenu) != 0) return 0;
    void *ppo = PpoSwFocusBase(&g_sw);
    if (ppo != 0) {
        if (FIsBasicDerivedFrom((BASIC *)ppo, CID_JT) != 0)
            SetBinocState((BINOC *)((JT *)ppo)->PvBinoc(), BINOCS_Nil);
    }
    if (FBlotListQuiet() == 0) return 0;
    PAUSEITEM *source = D_002C00E8;
    PAUSEITEM *dest = g_apauseitemPause;
    for (unsigned index = 0; index < 7; index++, source++) {
        int show = 1;
        switch (source->kind) {
        case 0x2C:
            break;
        case 0x6A:
            show = 0;
            if (g_jobmenu.pblot != 0 && IEpisodeCurrent() != 0)
                show = 1;
            break;
        case 0x6B:
            show = 0;
            if (g_sw.pjobCurrent != 0 && IEpisodeCurrent() != 0)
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
    PauseMenu_Push(&g_pausemenu, (int)(dest - g_apauseitemPause), g_apauseitemPause, g_pausemenu.pblot, &g_pauselabelsMenu);
    if (pitemCaller != 0)
        pitemCaller->grf |= PAUSEITEMF_KeepOpen;
    return 1;
}
