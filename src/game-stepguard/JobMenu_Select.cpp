#include "jobmenu.h"
extern "C" void Menu_ClearDialog(JOBMENU *);
extern "C" void JobMenu_Select(JOBMENU *menu, int index)
{
    if (menu->cent == 0)
        menu->isel = -1;
    else
        menu->isel = ClampRow(index, 0, menu->cent - 1);
    Menu_ClearDialog(menu);
}
