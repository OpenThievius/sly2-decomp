// SPDX-License-Identifier: GPL-3.0-or-later
#include "light.h"
#include "sw.h"
extern "C" {
extern SW B_003DD490;

/* marks the world stale after a light changed */
void func_001A3B38(LIGHT *plight) {
    if (plight->fDynamic == 0) {
        SW *psw = &B_003DD490;
        psw->frame++;
    }
    if ((plight->fExcludeDynamicObjects == 0) && (plight->mode != LIGHTMODE_Directional)) {
        B_003DD490.fLightsDirty = 1;
    }
}

}
