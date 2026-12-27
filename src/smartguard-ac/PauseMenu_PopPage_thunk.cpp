#include "pausemenu.h"

extern "C" {
extern PAUSEMENU B_003D9ED0;

void PauseMenu_PopPage_thunk(void) {
    func_001AF490(&B_003D9ED0);
}
}
