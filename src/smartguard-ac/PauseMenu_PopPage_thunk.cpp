#include "pausemenu.h"

extern "C" {
void func_001AF490(PAUSEMENU *pmenu);
extern PAUSEMENU B_003D9ED0;

void PauseMenu_PopPage_thunk(void) {
    func_001AF490(&B_003D9ED0);
}
}
