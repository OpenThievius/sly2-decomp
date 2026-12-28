#include "menu.h"
#include "blot.h"
extern "C" void Menu_PostLoad(MENU *);
extern "C" void Menu52D_PostLoad(MENU *menu)
{
    Menu_PostLoad(menu);
    if (menu->pblot)
        menu->pblot->fSlowsClock = 1;
}
