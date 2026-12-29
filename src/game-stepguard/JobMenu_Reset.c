#include "types.h"
#include "menu.h"


void Menu_Reset(struct MENU *self);
void JobMenu_InitPage(struct JOBMENU *menu);

void JobMenu_Reset(MENUVIEW *menu) {
    Menu_Reset(menu);
    JobMenu_InitPage(menu);
}
