// SPDX-License-Identifier: GPL-3.0-or-later
#include "shopmenu.h"
#include "clock.h"
struct AMB;
struct LO;
extern "C" void SetEmitterUnpositioned(AMB *pamb, LO *palo);
extern "C" {
void ShopMenu_SetPage(SHOPMENU *, int);
AMB *NewEmitter(int);
void ShopMenu_SetDirection(SHOPMENU *menu, int direction)
{
    if (direction == menu->direction)
        return;
    menu->direction = direction;
    menu->tDirection = g_2dded0.tReal;
    switch (direction) {
    case 0:
        ShopMenu_SetPage(menu, SHOPPAGE_Loot);
        break;
    case 4:
        ShopMenu_SetPage(menu, SHOPPAGE_Gadgets);
        break;
    case 1:
    case 2:
    case 3: {
        int isel = menu->isel;
        if (isel > 0) {
            ShopMenu_Select(menu, isel - 1);
            SetEmitterUnpositioned(NewEmitter(MENUSFX_Move), 0);
        } else {
            SetEmitterUnpositioned(NewEmitter(MENUSFX_Refuse), 0);
        }
        break;
    }
    case 5:
    case 6:
    case 7: {
        int isel = menu->isel;
        if (isel < menu->count - 1) {
            ShopMenu_Select(menu, isel + 1);
            SetEmitterUnpositioned(NewEmitter(MENUSFX_Move), 0);
        } else {
            SetEmitterUnpositioned(NewEmitter(MENUSFX_Refuse), 0);
        }
        break;
    }
    }
}
}
