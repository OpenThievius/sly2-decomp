// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "step.h"
#include "ps2inline.h"
struct B8 { char b[8]; };
struct Vec12_204D48 { B8 head; int tail; };
extern "C" const Vec12_204D48 D_002C3CB8;
extern "C" void SetStepSpinRatio__FP4STEPf(STEP *step, float ratio)
{
    *(Vec12_204D48 *)step->smpSpin = D_002C3CB8;
    step->smpSpin[0] = step->smpSpin[0] * ratio;
    step->smpSpin[1] = step->smpSpin[1] * ratio;
    float root = Sqrt(ratio);
    float inverse = 1.0f / root;
    step->spinRatio = ratio;
    step->smpSpin[2] = step->smpSpin[2] * inverse;
}
