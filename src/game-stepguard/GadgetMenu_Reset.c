#include "types.h"
#include "menu.h"

void Menu_Reset(MENUVIEW *);
void GadgetMenu_InitPage(MENUVIEW *);

void GadgetMenu_Reset(MENUVIEW *menu) {
    Menu_Reset(menu);
    GadgetMenu_InitPage(menu);
}
