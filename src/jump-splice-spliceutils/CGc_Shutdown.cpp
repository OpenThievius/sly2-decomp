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
extern PAUSEMENU g_pausemenu;
extern s32 B_002E1E60;
extern struct Menu g_gadgetmenu, g_shopmenu, g_jobmenu;
extern HUDLABEL g_hudlabel;
extern MENU g_memcardmenu, g_busymenu, B_003DA4F0, g_titlemenu;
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
    func_001AE970(&g_pausemenu);
    func_001A3070(&B_002E1E60);
    GadgetMenu_Reset(&g_gadgetmenu);
    ShopMenu_Reset(&g_shopmenu);
    InitHudLabel(&g_hudlabel);
    JobMenu_Reset(&g_jobmenu);
    MemcardMenu_Reset(&g_memcardmenu);
    Menu_Reset(&g_busymenu);
    Menu_Reset(&B_003DA4F0);
    Menu_Reset(&g_titlemenu);
    PopDli(&iterator);
}
