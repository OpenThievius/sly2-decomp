// SPDX-License-Identifier: GPL-3.0-or-later
#include "cref.h"
#include "shopmenu.h"
extern "C" {
int FGadgetAcquired(int);
int FGadgetOnSale(int);
CRef func_001D8A38(const char *, const char *, char *, int);
int sprintf(char *, const char *, ...);
extern const char RO_002A79A0[];
extern const char RO_002A79D0[];
extern const char RO_002A79D8[];
void ShopMenu_BuildList(SHOPMENU *menu)
{
    for (int irow = 0; irow < menu->count; irow++)
        menu->arow[irow].id = -1;
    int mode = menu->mode;
    menu->count = 0;
    switch (mode) {
    case SHOPPAGE_Gadgets: {
        for (int gadget = 7; gadget < CGADGETDEF; gadget++) {
            if (FGadgetOnSale(gadget) != 0 && FGadgetAcquired(gadget) == 0) {
                unsigned int count = menu->count;
                if (count >= CSHOPROW + 1)
                    break;
                menu->arow[count].id = gadget;
                menu->count = count + 1;
            }
        }
        break;
    }
    case SHOPPAGE_Loot: {
        for (int loot = 0; loot < CLOOTROW; loot++) {
            CRef ref;
            char name[0x20];
            ref.m_tagk = TAGK_Nil;
            sprintf(name, RO_002A79A0, loot);
            ref = func_001D8A38(RO_002A79D0, RO_002A79D8, name, 0);
            if (ref.m_tag.m_n == 0)
                continue;
            unsigned int count = menu->count;
            if (count >= CSHOPROW + 1)
                break;
            menu->arow[count].id = loot;
            menu->count = count + 1;
        }
        break;
    }
    }
    ShopMenu_Select(menu, menu->isel);
}
}
