/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "light.h"

void RebuildLight(struct LIGHT *light);

void SetLightStrength(struct LIGHT *light, f32 strength) {
    light->strength = strength;
    RebuildLight(light);
}
