#include "clock.h"
#include "menu.h"
#ifdef __mips__
/* The MIPS build writes the two members as words: the clock is then read after the first store. */
extern "C" void Menu_SetDialog(int *, int, int);
extern "C" void Menu_ResetState(int *menu)
{
    menu[10] = -1;
    *(float *)&menu[11] = g_2dded0.tReal;
    Menu_SetDialog(menu, MENUDIALOG_None, -1);
}
#else
extern "C" void Menu_SetDialog(MENU *, int, int);
extern "C" void Menu_ResetState(MENU *menu)
{
    menu->direction = -1;
    menu->tDirection = g_2dded0.tReal;
    Menu_SetDialog(menu, MENUDIALOG_None, -1);
}
#endif
