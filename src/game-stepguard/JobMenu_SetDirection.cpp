// SPDX-License-Identifier: GPL-3.0-or-later
#include "jobmenu.h"
#include "clock.h"
struct AMB;
struct LO;
extern "C" void SetEmitterUnpositioned(AMB *pamb, LO *palo);
extern "C" {
void JobMenu_SetPage(JOBMENU *, int);
AMB *NewEmitter(int);
void JobMenu_SetDirection(JOBMENU *menu, int direction)
{
    if (direction == menu->direction)
        return;
    menu->direction = direction;
    menu->tDirection = g_2dded0.tReal;
    switch (direction) {
    case 0:
        if (menu->cent != 0)
            JobMenu_SetPage(menu, JOBPAGE_Tasks);
        break;
    case 4:
        JobMenu_SetPage(menu, JOBPAGE_Jobs);
        break;
    case 1:
    case 2:
    case 3: {
        int isel = menu->isel;
        if (isel > 0) {
            JobMenu_Select(menu, isel - 1);
            SetEmitterUnpositioned(NewEmitter(MENUSFX_Move), 0);
        }
        break;
    }
    case 5:
    case 6:
    case 7: {
        int isel = menu->isel;
        if (isel < menu->cent - 1) {
            JobMenu_Select(menu, isel + 1);
            SetEmitterUnpositioned(NewEmitter(MENUSFX_Move), 0);
        }
        break;
    }
    }
}
}
