// SPDX-License-Identifier: GPL-3.0-or-later
#include "pausemenu.h"
extern "C" {
void PauseMenu_SetState(PAUSEMENU *pmenu, unsigned state);

/* Leaves a sub-page. */
void func_001AF490(PAUSEMENU *pmenu) {
    if (pmenu->state == PAUSESTATE_Idle) {
        PauseMenu_SetState(pmenu, PAUSESTATE_SwitchOut);
        pmenu->depthNext = pmenu->depth - 1;
    }
}
}
