#include "types.h"
#include "menu.h"


void Menu_Reset(struct MENUVIEW *self);
void JobMenu_InitPage(MENUVIEW *);

void JobMenu_Reset(MENUVIEW *menu) {
    Menu_Reset(menu);
    JobMenu_InitPage(menu);
}
