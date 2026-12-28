/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "light.h"

void RemoveLoHierarchy(struct LO *plo);
void InvalidateSwLights(struct LIGHT *light);

void DeactivateLight(struct LIGHT *light) {
    RemoveLoHierarchy(light);
    InvalidateSwLights(light);
}
