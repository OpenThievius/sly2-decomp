// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "ps2inline.h"
#include "vu0inline.h"
#include "lm.h"
#include "sly2.h"
#include "vectorquad.h"
#include "sw.h"
/* SW under the type name that is part of UpdateSwFog's symbol */
struct FOGSW : SW {};
struct FOGRGB { float x, y, z; };
#define PER_BYTE (1.0f / 255.0f)

extern LM g_2bbb60;
extern "C" {
void ConvertHsvToRgb__FP6VECTORT0(VECTOR *, VECTOR *);
float GLimitLm__FP2LMf(LM *, float);
void GreyColor_1ed2d8(VECTOR *);
}
void UpdateSwFog(FOGSW *psw)
{
    VECTOR hsv;
    VECTOR rgb;
    VECTORQUAD scale;
    hsv.x = ((VECTOR *)&psw->hsvFog)->x;
    hsv.y = ((VECTOR *)&psw->hsvFog)->y * PER_BYTE;
    hsv.z = ((VECTOR *)&psw->hsvFog)->z * PER_BYTE;
    ConvertHsvToRgb__FP6VECTORT0(&hsv, &rgb);
    scale.q = VectorFromFloat(psw->scaleFog * PER_BYTE);
    *(QW *)&rgb = VectorScaleX(*(QW *)&rgb, scale.q);
    GreyColor_1ed2d8(&rgb);
    *(FOGRGB *)psw->vifParams = *(FOGRGB *)&rgb;
    ((float *)psw->vifParams)[3] = psw->alphaFog * PER_BYTE;
    if (psw->field_0x3E38 != 0)
        ((float *)psw->vifParams)[3] = GLimitLm__FP2LMf(&g_2bbb60, ((float *)psw->vifParams)[3] + 0.3f);
    psw->frame++;
}
