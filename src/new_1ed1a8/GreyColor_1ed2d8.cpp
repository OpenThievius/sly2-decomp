// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "lm.h"
#include "sw.h"
#include "ps2inline.h"
#include "vu0inline.h"
#ifdef __mips__
extern int B_003E12C8;
#else
extern SW B_003DD490;
#define B_003E12C8 (B_003DD490.field_0x3E38)
#endif
extern LM g_2bbb60;
extern float D_FLT_002C3690, D_FLT_002C3694, D_FLT_002C3698;
extern "C" {
float PowF_245b58(float, float);
float GLimitLm__FP2LMf(LM *, float);
void ConvertHsvToRgb__FP6VECTORT0(VECTOR *, VECTOR *);

/* Gives a colour a fixed hue and saturation, with a value that follows the colour's luminance, while B_003E12C8 is
   set. */
void GreyColor_1ed2d8(VECTOR *prgb)
{
    VECTOR hsv;
    VECTOR weights;
    if (B_003E12C8 != 0) {
        VECTOR *pweights = &weights;
        pweights->x = 0.3f;
        pweights->y = 0.6f;
        pweights->z = 0.1f;
        float luminance = LaneX(DotProduct(*(QW *)prgb, *(QW *)pweights));
        hsv.x = D_FLT_002C3690;
        hsv.y = D_FLT_002C3694;
        hsv.z = GLimitLm__FP2LMf(&g_2bbb60, PowF_245b58(luminance, D_FLT_002C3698));
        ConvertHsvToRgb__FP6VECTORT0(&hsv, prgb);
    }
}
}
