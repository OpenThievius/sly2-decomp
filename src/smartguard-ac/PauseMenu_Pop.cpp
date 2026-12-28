// SPDX-License-Identifier: GPL-3.0-or-later
#include "pausemenu.h"
extern "C" {
void PauseMenu_SetState(PAUSEMENU *pmenu, unsigned state);

void PauseMenu_Pop(PAUSEMENU *pmenu) {
    if (pmenu->state == PAUSESTATE_Idle) {
        PauseMenu_SetState(pmenu, PAUSESTATE_Leave);
        if (FPauseMenuOnSlotPage(pmenu) != 0) {
            int depthNew = pmenu->depth - 1;
            pmenu->depth = depthNew;
            pmenu->depthNext = depthNew;
        }
    }
}
}
