#include "types.h"
#include "menu.h"

void Menu_Reset(MENUVIEW *);
void ShopMenu_InitPage(MENUVIEW *);

void ShopMenu_Reset(MENUVIEW *menu) {
    Menu_Reset(menu);
    ShopMenu_InitPage(menu);
}
