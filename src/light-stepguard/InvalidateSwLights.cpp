// SPDX-License-Identifier: GPL-3.0-or-later
#include "light.h"
#include "sw.h"
extern "C" {
extern SW g_sw;

/* marks the world stale after a light changed */
void InvalidateSwLights(LIGHT *plight) {
    if (plight->fDynamic == 0) {
        SW *psw = &g_sw;
        psw->frame++;
    }
    if ((plight->fExcludeDynamicObjects == 0) && (plight->mode != LIGHTMODE_Directional)) {
        g_sw.fLightsDirty = 1;
    }
}

}
