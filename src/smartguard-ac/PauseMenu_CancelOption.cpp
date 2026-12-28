#include "pausemenu.h"
#include "gamesave.h"

extern "C" {
struct SAVEDATA;
void ApplyOptionsFromSave(SAVEDATA *psave);
void PauseMenu_SetState(PAUSEMENU *pmenu, unsigned state);

/* Puts the save's options back; pitem is not used. */
void PauseMenu_CancelOption(PAUSEMENU *pmenu, PAUSEITEM *pitem) {
    ApplyOptionsFromSave(&g_savedata);
    PauseMenu_SetState(pmenu, PAUSESTATE_AdjustEnd);
}
}
