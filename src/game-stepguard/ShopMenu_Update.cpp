// SPDX-License-Identifier: GPL-3.0-or-later
#include "cref.h"
#include "shopmenu.h"
#include "joy.h"
#include "jobmgr.h"
#include "sw.h"
#include "new_161458_api.h"
struct AMB;
struct LO;

extern "C" void SetEmitterUnpositioned(AMB *pamb, LO *palo);
extern "C" {
int FJoyButtonPressed(JOY *, int);
void Menu_SetDialog(MENU *, int, int);
void Menu_Update(MENU *);
void Menu_UpdateStick(MENU *);
AMB *NewEmitter(int);
void SetGadgetAcquired(int, int);
void SetGameCoins(void *, int);
void ShopMenu_SetPage(SHOPMENU *, int);
void ShopMenu_UpdateBlot(SHOPMENU *);
void func_0019F0A8(void *);
CRef GetSaveValueByName(const char *first, ...);
extern "C" CRef SetSaveValueByName(const CRef &value, const char *first, ...);
int sprintf(char *, const char *, ...);
extern JOBMGR g_jobmgr;
extern SW g_sw;
extern GADGETDEF g_agadgetdef[];
extern LOOTROW g_alootrow[];
extern const char RO_002A79A0[];
extern const char RO_002A79D0[];
extern const char RO_002A79D8[];
void ShopMenu_Update(SHOPMENU *menu)
{
    Menu_Update(menu);
    if (menu->mode == SHOPPAGE_None)
        return;
    JOY *pjoy = menu->pjoy;
    if (pjoy == 0)
        return;
    if (menu->dialogKind != MENUDIALOG_Question && FJoyButtonPressed(pjoy, JOYBTN_Triangle)) {
        ShopMenu_SetPage(menu, SHOPPAGE_None);
        return;
    }
    switch (menu->mode) {
    case SHOPPAGE_Gadgets:
        if (FJoyButtonPressed(menu->pjoy, JOYBTN_Cross)) {
            int gadget = menu->idGadget;
            if (gadget == -1) {
                SetEmitterUnpositioned(NewEmitter(MENUSFX_Refuse), 0);
            } else {
                int price = g_agadgetdef[gadget].price;
                int coins = GetGameCoins(&g_jobmgr);
                if (menu->dialogKind == MENUDIALOG_Question) {
                    Menu_SetDialog(menu, MENUDIALOG_None, -1);
                    SetGameCoins(&g_jobmgr, coins - price);
                    SetGadgetAcquired(menu->idGadget, 1);
                    ShopMenu_BuildList(menu);
                    SetEmitterUnpositioned(NewEmitter(MENUSFX_Buy), 0);
                    func_0019F0A8(&g_sw);
                } else if (coins >= price) {
                    Menu_SetDialog(menu, MENUDIALOG_Question, 0x34);
                } else {
                    Menu_SetDialog(menu, MENUDIALOG_Notice, 0x35);
                }
            }
        }
        break;
    case SHOPPAGE_Loot:
        if (FJoyButtonPressed(menu->pjoy, JOYBTN_Cross)) {
            int loot = menu->idLoot;
            if (loot == -1) {
                SetEmitterUnpositioned(NewEmitter(MENUSFX_Refuse), 0);
            } else {
                CRef ref;
                char name[0x20];
                ref.m_tagk = TAGK_Nil;
                sprintf(name, RO_002A79A0, loot);
                ref = GetSaveValueByName(RO_002A79D0, RO_002A79D8, name, 0);
                if (ref.m_tag.m_n > 0) {
                    SetSaveValueByName(CRef(ref.m_tag.m_n - 1, TAGK_S32), RO_002A79D0, RO_002A79D8, name, 0);
                    SetGameCoins(&g_jobmgr, GetGameCoins(&g_jobmgr) + g_alootrow[menu->idLoot].price);
                    ShopMenu_BuildList(menu);
                    SetEmitterUnpositioned(NewEmitter(MENUSFX_Buy), 0);
                }
            }
        }
        break;
    }
    if (menu->dialogKind == MENUDIALOG_Question && FJoyButtonPressed(menu->pjoy, JOYBTN_Triangle))
        Menu_SetDialog(menu, MENUDIALOG_None, -1);
    if (FJoyButtonPressed(menu->pjoy, JOYBTN_Square)) {
        Menu_SetDialog(menu, MENUDIALOG_None, -1);
        ShopMenu_SetPage(menu, menu->mode == SHOPPAGE_Gadgets);
    }
    if (menu->dialogKind != MENUDIALOG_Question)
        Menu_UpdateStick(menu);
    ShopMenu_UpdateBlot(menu);
}
}
