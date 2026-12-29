#include "types.h"
#include "menu.h"


void Menu_Reset(struct MENUVIEW *self);
void ShopMenu_InitPage(MENUVIEW *);

void ShopMenu_Reset(MENUVIEW *menu) {
    Menu_Reset(menu);
    ShopMenu_InitPage(menu);
}
