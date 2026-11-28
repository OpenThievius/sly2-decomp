// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "step.h"
struct B8 { char b[8]; };
struct Vec12_204D48 { B8 head; int tail; };
// Sqrt: sqrt.s with an early-clobber output (=&f). Measured on every sqrt.s user (16 sources): none gets worse, six get closer, two reach 0 (a third holds VU0 asm and stays out);
// retail's helper keeps the result out of the operand's register. The one Sqrt helper form (docs/contributing/exceptions.md).
static inline float Sqrt(float x) { float r; asm volatile("sqrt.s %0, %1" : "=&f"(r) : "f"(x)); return r; }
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
