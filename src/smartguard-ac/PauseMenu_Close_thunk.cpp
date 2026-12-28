#include "pausemenu.h"

extern "C" {
extern PAUSEMENU g_pausemenu;

void PauseMenu_Close_thunk(void) {
    PauseMenu_Close(&g_pausemenu);
}
}
