struct DL;
#include "joy.h"
#include "clock.h"
extern "C" void ClearPadSelectFlags(int);
int FIsDlEmpty__FP2DL(DL *);
extern "C" s32 FJoyButtonPressed(JOY *joy, s32 mask);
struct PAUSEITEM;
extern "C" int OpenPauseMenu(PAUSEITEM *pitemCaller);
extern "C" void ForgetPadButtons(JOY *joy, s32 mask);
struct PAUSEMENU;
extern "C" void PauseMenu_Update(PAUSEMENU *pmenu);
struct SHOPMENU;
extern "C" void ShopMenu_Update(SHOPMENU *menu);
struct GADGETMENU;
extern "C" void GadgetMenu_Update(GADGETMENU *menu);
struct CODELIST;
extern "C" void UpdateCodes(CODELIST *list);
struct SCREENWIPE;
extern "C" void UpdateScreenWipe(SCREENWIPE *wipe);
struct METER;
extern "C" void UpdateMeter(METER *meter);
struct HUDLABEL;
extern "C" void UpdateHudLabel(HUDLABEL *phudlabel);
struct JOBMENU;
extern "C" void JobMenu_Update(JOBMENU *job);
struct MEMCARDMENU;
extern "C" void MemcardMenu_Update(MEMCARDMENU *menu);
struct MENU;
extern "C" void BusyMenu_Update(MENU *menu);
extern "C" void Menu_Update(MENU *menu);
extern "C" void TitleMenu_Update(void *);
extern int B_002DFBC4;
extern JOY B_002DFC00;
extern JOY B_002E0D00;
extern char B_002E6550[];
extern char B_002E65A0[];
extern char B_003D9E80[];
extern char B_003D9ED0[];
extern char B_003DA0C0[];
extern char B_003DA0F0[];
extern char B_003DA150[];
extern char B_003DA3C0[];
extern char B_003DA4F0[];
extern char B_003DA530[];
extern char B_00443740[];
extern char B_002DDEC0[];
extern int g_2dfbc0;

/* Opens the pause menu on Start, or by itself (bit 1 of g_2dfbc0, clock past 5 seconds, dl empty, controller in state 1), then
   updates the menus and the HUD. */
extern "C" void CGc_Update(DL *dl)
{
    JOY *joy;
    if (B_002DFBC4 & 8) {
        if (g_2dded0.rate == 0.0f || g_2dded0.t / g_2dded0.rate > 0.1f)
            ClearPadSelectFlags(8);
    }
    if (g_2dfbc0 & 2)
        joy = &B_002DFC00;
    else
        joy = &B_002E0D00;
    if (FJoyButtonPressed(joy, JOYBTN_Start)) {
        if (!OpenPauseMenu(0))
            ForgetPadButtons(joy, JOYBTN_Start);
    } else if (g_2dfbc0 & 2) {
        int empty = FIsDlEmpty__FP2DL(dl);
        int idle = 0;
        if (joy->joys == 1 && g_2dded0.t >= 5.0f)
            idle = 1;
        if (empty && idle)
            OpenPauseMenu(0);
    }
    PauseMenu_Update((PAUSEMENU *)B_003D9ED0);
    ShopMenu_Update((SHOPMENU *)B_003DA150);
    GadgetMenu_Update((GADGETMENU *)B_003DA0F0);
    UpdateCodes((CODELIST *)B_002DDEC0);
    UpdateScreenWipe((SCREENWIPE *)B_00443740);
    UpdateMeter((METER *)B_003D9E80);
    UpdateHudLabel((HUDLABEL *)B_003DA0C0);
    JobMenu_Update((JOBMENU *)B_003DA3C0);
    MemcardMenu_Update((MEMCARDMENU *)B_002E6550);
    BusyMenu_Update((MENU *)B_002E65A0);
    Menu_Update((MENU *)B_003DA4F0);
    TitleMenu_Update(B_003DA530);
}
