// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "dl.h"
#include "lo.h"
#include "menu.h"
extern int g_2dd318;
extern "C" {
struct METER;
void ReleaseMeter(METER *meter);
struct PAUSEMENU;
void func_001AE970(PAUSEMENU *pmenu);
void func_001A3070(s32 *pvalue);
void GadgetMenu_Reset(struct Menu *menu);
void ShopMenu_Reset(struct Menu *menu);
struct HUDLABEL;
void InitHudLabel(HUDLABEL *phudlabel);
void JobMenu_Reset(struct Menu *menu);
void MemcardMenu_Reset(MENU *menu);
void Menu_Reset(MENU *self);
extern METER B_003D9E80;
extern PAUSEMENU B_003D9ED0;
extern s32 B_002E1E60;
extern struct Menu B_003DA0F0, B_003DA150, B_003DA3C0;
extern HUDLABEL B_003DA0C0;
extern MENU B_002E6550, B_002E65A0, B_003DA4F0, B_003DA530;
}

/* closes every menu on the list, then resets the HUD and menu objects */
extern "C" void CGc_Shutdown(DL *list)
{
    DLI iterator;
    PushDli(&iterator, list);
    for (MENU *item = (MENU *)PvStep(&iterator); item != 0; item = (MENU *)PvStep(&iterator)) {
        item->Slot11();
    }
    g_2dd318 = 0;
    ReleaseMeter(&B_003D9E80);
    func_001AE970(&B_003D9ED0);
    func_001A3070(&B_002E1E60);
    GadgetMenu_Reset(&B_003DA0F0);
    ShopMenu_Reset(&B_003DA150);
    InitHudLabel(&B_003DA0C0);
    JobMenu_Reset(&B_003DA3C0);
    MemcardMenu_Reset(&B_002E6550);
    Menu_Reset(&B_002E65A0);
    Menu_Reset(&B_003DA4F0);
    Menu_Reset(&B_003DA530);
    PopDli(&iterator);
}
