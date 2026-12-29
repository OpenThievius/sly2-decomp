// SPDX-License-Identifier: GPL-3.0-or-later
#include "light.h"
extern "C" {
void RebuildLight(LIGHT *light);
void InvalidateSwLights(LIGHT *light);

void SetLightKind(LIGHT *light, s32 mode)
{
    InvalidateSwLights(light);
    light->mode = mode;
    RebuildLight(light);
}
}
