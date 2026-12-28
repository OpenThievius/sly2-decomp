#include "pausemenu.h"

extern "C" {
extern PAUSEMENU g_pausemenu;

void PauseMenu_PopPage_thunk(void) {
    PauseMenu_PopPage(&g_pausemenu);
}
}
