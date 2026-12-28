#include "pausemenu.h"

extern "C" {
void PauseMenu_BeginAdjust(PAUSEMENU *pmenu);
extern PAUSEMENU g_pausemenu;

void PauseMenu_BeginAdjust_thunk(void) {
    PauseMenu_BeginAdjust(&g_pausemenu);
}
}
