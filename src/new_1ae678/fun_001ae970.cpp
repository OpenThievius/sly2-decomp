#include "pausemenu.h"

extern "C" {
void PauseMenu_Close(PAUSEMENU *pmenu);
void PauseMenu_SetState(PAUSEMENU *pmenu, s32 state);

void func_001AE970(PAUSEMENU *pmenu) {
    PauseMenu_Close(pmenu);
    PauseMenu_SetState(pmenu, PAUSESTATE_Hidden);
    pmenu->pblot = 0;
}
}
