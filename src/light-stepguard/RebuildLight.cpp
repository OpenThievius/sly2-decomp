// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "light.h"

extern "C" {
void ConvertAngleStrength__FffffPfT4(float, float, float, float, float *, float *);
void ConvertHsv255ToRgb255(VECTOR *, VECTOR *);
void GreyColor_1ed2d8(VECTOR *);
struct LO;
s128 PosLoWorld(LO *plo);
void FitLinearFunction__FffffPfT4(float, float, float, float, float *, float *);
void InvalidateSwLights(LIGHT *plight);

void RebuildLight(LIGHT *light)
{
    VECTOR rgb;
    float strength = light->strength;
    float intensity = light->hsv.z < strength ? strength : light->hsv.z;
    float cone = light->cone > 30.0f ? light->cone : 30.0f;
    ConvertAngleStrength__FffffPfT4(cone, 0.0f, 0.0f, intensity, &light->angleA, &light->angleB);
    ConvertHsv255ToRgb255(&light->hsv, &rgb);
    GreyColor_1ed2d8(&rgb);
    float red = rgb.x;
    float green = rgb.y;
    float blue = rgb.z;
    light->color[0] = red;
    light->color[1] = green;
    light->color[2] = blue;
    light->alpha = light->strength;
    if (intensity > 0.0f) {
        red /= intensity;
        green /= intensity;
        blue /= intensity;
        light->alpha /= intensity;
        light->color[0] = red;
        light->color[1] = green;
        light->color[2] = blue;
    }
    light->angleB = -light->angleB;
    light->modeCopy = light->mode;
    switch (light->mode) {
    case LIGHTMODE_Directional: {
        VECTOR *pos = &light->pos;
        pos->z = 0.0f;
        pos->y = 0.0f;
        light->scaleA = 1.0f;
        light->pos.x = 0.0f;
        light->scaleB = 0.0f;
        light->posCopy = *(BYTES12 *)light->PmatWorld();
        break;
    }
    case LIGHTMODE_Point:
        *(QW *)&light->pos = PosLoWorld(light);
        light->posCopy = *(BYTES12 *)&light->pos;
        FitLinearFunction__FffffPfT4(light->rangeA, 1.0f, light->rangeB, 0.0f, &light->fitA, &light->fitB);
        light->scaleA = light->fitA;
        light->scaleB = light->fitB;
        break;
    }
    float value = light->hsv.z;
    intensity = light->strength < value ? value : light->strength;
    light->scaleA *= intensity;
    light->scaleB *= intensity;
    InvalidateSwLights(light);
}
}
