#include "clock.h"
#include "menu.h"
#ifdef __mips__
/* Retail's code keeps the load of g_2dded0.tReal after the first store; a member access lets gcc 2.95 hoist it (a member cannot alias a global), the word
   index does not (score 6 typed), so the MIPS build keeps the words. A host uses the typed members. */
extern "C" void Menu_SetDialog(int *, int, int);
extern "C" void Menu_ResetState(int *menu)
{
    menu[10] = -1;
    *(float *)&menu[11] = g_2dded0.tReal;
    Menu_SetDialog(menu, -1, -1);
}
#else
extern "C" void Menu_SetDialog(MENU *, int, int);
extern "C" void Menu_ResetState(MENU *menu)
{
    menu->direction = -1;
    menu->tDirection = g_2dded0.tReal;
    Menu_SetDialog(menu, -1, -1);
}
#endif
