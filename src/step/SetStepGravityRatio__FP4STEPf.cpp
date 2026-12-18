// SPDX-License-Identifier: GPL-3.0-or-later
#include "step.h"
#include "phys.h"
#include "vu0inline.h"
// steer-ok: GMax keeps the constant as the first operand of the max, so its result shares the constant's register (matching.md "Register allocation"); same form as HitFx_GIntensity's GMin
#ifdef __mips__
static inline float GMax(float a, float b) { return a >? b; }
#else
static inline float GMax(float a, float b) { return a > b ? a : b; } /* host: GCC 2.95 has no >? on clang */
#endif
extern "C" void SetSoMass__FP2SOf(SO *, float);
extern "C" void SetStepGravityRatio__FP4STEPf(STEP *step, float ratio)
{
    float next = GMax(0.1f, ratio);
    SetSoMass__FP2SOf(step, step->pphys->field_0xD0 * step->field_0x260 / next);
    QW gravity = step->pphys->dvGravity;
    VectorHolder scale = VectorHolderFromFloat(next);
    gravity = VectorScaleX(gravity, scale.m_q);
    VectorHolder previous = VectorHolderFromMemory(step->field_0x260); // retail: lw $v1,0x260($s0); qmtc2.ni $v1,$vf3 ($s0 live)
    step->pphys->dvGravity = ScaleByReciprocalX(gravity, previous.m_q);
    step->field_0x260 = next;
}
