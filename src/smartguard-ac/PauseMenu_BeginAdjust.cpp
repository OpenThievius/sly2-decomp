#include "pausemenu.h"
extern "C" void PauseMenu_SetState(PAUSEMENU *pmenu, unsigned state);
extern "C" void PauseMenu_BeginAdjust(PAUSEMENU *menu)
{
    if (menu->state == PAUSESTATE_Idle)
        PauseMenu_SetState(menu, PAUSESTATE_AdjustBegin);
}
