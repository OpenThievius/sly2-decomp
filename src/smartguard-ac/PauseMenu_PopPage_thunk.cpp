#include "pausemenu.h"

extern "C" {
extern PAUSEMENU g_pausemenu;

void PauseMenu_PopPage_thunk(void) {
    func_001AF490(&g_pausemenu);
}
}
