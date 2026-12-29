/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "shopmenu.h"
extern int g_fShopArrowsTakeRow_3DA570;
extern int g_crowShop_2C35B4;
extern "C" {
extern "C" int ShopMenu_IrowEnd(SHOPMENU *shop);
struct MENU;
void Menu_ClearDialog(MENU *menu);
}

void ShopMenu_Select(SHOPMENU *pshop, int isel)
{
    if (pshop->count == 0) {
        pshop->ifirst = 0;
        pshop->isel = -1;
        pshop->idGadget = -1;
        pshop->idLoot = -1;
    } else {
        isel = ClampRow(isel, 0, pshop->count - 1);
        pshop->isel = isel;
        if (g_fShopArrowsTakeRow_3DA570 != 0) {
            if (isel < pshop->ifirst) {
                pshop->ifirst = isel;
            } else {
                while (ShopMenu_IrowEnd(pshop) - 1 < pshop->isel) {
                    pshop->ifirst++;
                }
            }
            if (pshop->ifirst == 1) {
                pshop->ifirst = 0;
            }
        } else {
            int ifirstMin = (isel - g_crowShop_2C35B4) + 1;
            pshop->ifirst = ClampRow(pshop->ifirst, (ifirstMin < 0) ? 0 : ifirstMin, isel);
        }
        pshop->idGadget = pshop->arow[pshop->isel].id;
        pshop->idLoot = pshop->arow[pshop->isel].id;
    }
    Menu_ClearDialog(pshop);
}
