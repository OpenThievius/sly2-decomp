#include "pausemenu.h"

extern "C" {
void func_001AF6A0(PAUSEMENU *pmenu);
extern PAUSEMENU g_pausemenu;

void PauseMenu_BeginAdjust_thunk(void) {
    func_001AF6A0(&g_pausemenu);
}
}
