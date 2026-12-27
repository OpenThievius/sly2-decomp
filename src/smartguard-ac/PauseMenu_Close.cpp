#include "pausemenu.h"

extern "C" {
void PauseMenu_SetState(PAUSEMENU *pmenu, unsigned state);

/* Closes the whole menu from any depth. */
void PauseMenu_Close(PAUSEMENU *pmenu) {
    if (pmenu->state == PAUSESTATE_Idle) {
        if (pmenu->depth >= 2) {
            pmenu->depth = 1;
        }
        PauseMenu_SetState(pmenu, PAUSESTATE_Close);
    }
}
}
