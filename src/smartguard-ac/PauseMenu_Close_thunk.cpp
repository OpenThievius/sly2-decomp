#include "pausemenu.h"

extern "C" {
extern PAUSEMENU B_003D9ED0;

void PauseMenu_Close_thunk(void) {
    PauseMenu_Close(&B_003D9ED0);
}
}
