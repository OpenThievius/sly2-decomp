// SPDX-License-Identifier: GPL-3.0-or-later
#include "light.h"
extern "C" {
void InvalidateSwLights(LIGHT *light);

void SetLightDynamic(LIGHT *light, s32 fDynamic) {
    if (fDynamic != light->fDynamic) {
        InvalidateSwLights(light);
        light->fDynamic = fDynamic;
        if (fDynamic != 0) {
            light->fExcludeDynamicObjects = 0;
        }
        InvalidateSwLights(light);
    }
}
}
