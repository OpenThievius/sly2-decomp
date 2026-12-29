// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "step.h"
#include "ps2inline.h"
#include "smp.h"
extern "C" const SMP g_smpStepSpinDefault;
extern "C" void SetStepSpinRatio__FP4STEPf(STEP *step, float ratio)
{
    *(SMP *)step->smpSpin = g_smpStepSpinDefault;
    step->smpSpin[0] *= ratio;
    step->smpSpin[1] *= ratio;
    float root = Sqrt(ratio);
    float inverse = 1.0f / root;
    step->spinRatio = ratio;
    step->smpSpin[2] *= inverse;
}
