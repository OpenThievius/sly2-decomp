// SPDX-License-Identifier: GPL-3.0-or-later
#include "light.h"
extern "C" {
void InvalidateSwLights(LIGHT *light);

void SetLightFExcludeDynamicObjects(LIGHT *light, s32 fExclude) {
    if (fExclude != light->fExcludeDynamicObjects) {
        InvalidateSwLights(light);
        light->fExcludeDynamicObjects = fExclude;
        if (fExclude != 0) {
            light->fDynamic = 0;
        }
        InvalidateSwLights(light);
    }
}
}
