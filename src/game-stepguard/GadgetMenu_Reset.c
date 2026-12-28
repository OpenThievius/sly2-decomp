#include "types.h"
#include "menu.h"


void Menu_Reset(struct MENUVIEW *self);
void GadgetMenu_InitPage(MENUVIEW *);

void GadgetMenu_Reset(MENUVIEW *menu) {
    Menu_Reset(menu);
    GadgetMenu_InitPage(menu);
}
