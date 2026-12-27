#include "pausemenu.h"
extern "C" void PauseMenu_SetState(PAUSEMENU *pmenu, unsigned state);
extern "C" void func_001AF6A0(PAUSEMENU *menu)
{
    if (menu->state == PAUSESTATE_Idle)
        PauseMenu_SetState(menu, PAUSESTATE_AdjustBegin);
}
