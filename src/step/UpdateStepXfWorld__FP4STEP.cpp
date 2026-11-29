// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "ps2inline.h"
struct LM { int unk; };
struct TNFN { float f0, f4, f8, fC, f10, f14, f18, f1C, f20, f24, f28, f2C, f30; u8 unknown_0x34[0x54]; float f88, f8C; };
extern LM D_002C41B0;
float GLimitLm(LM *, float);
extern "C" float atan2f(float, float);
void UpdateStepXfWorld(TNFN *step)
{
    if (step->f88 == -3.402823466e+38f && step->f8C == 3.402823466e+38f) {
        float sum = step->f4 + step->f10;
        float other = step->f20;
        float length = Sqrt(sum * sum + other * other);
        float raw = atan2f(step->f30, length);
        float angle = GLimitLm(&D_002C41B0, raw);
        step->f8C = angle;
        step->f88 = angle;
    }
}
