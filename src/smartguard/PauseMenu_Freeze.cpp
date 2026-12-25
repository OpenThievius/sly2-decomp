#include "pausemenu.h"

extern "C" {
void ResetPadStepRepeat(void *pjoy);
void func_001D98A8(void);

void PauseMenu_Freeze(PAUSEMENU *pmenu, s32 fResetNav) {
    func_001D98A8();
    if (fResetNav != 0) {
        ResetPadStepRepeat(pmenu->pjoy);
    }
}
}
