#include "jobmenu.h"
#include "blot.h"
struct MENU;
extern "C" void Menu_PostLoad(MENU *menu);
extern "C" void JobMenu_PostLoad(JOBMENU *menu)
{
    Menu_PostLoad(menu);
    BLOT *pblot = menu->pblot;
    if (pblot)
        pblot->fSlowsClock = 1;
}
