// SPDX-License-Identifier: GPL-3.0-or-later
#include "step.h"
#include "phys.h"
#include "vu0inline.h"
extern "C" void SetSoMass__FP2SOf(SO *, float);
extern "C" void SetStepGravityRatio__FP4STEPf(STEP *step, float ratio)
{
    float minimum = 0.1f;
    float next = minimum < ratio ? ratio : minimum;
    SetSoMass__FP2SOf(step, step->pphys->field_0xD0 * step->field_0x260 / next);
    QW gravity = step->pphys->dvGravity;
    VectorHolder scale = VectorHolderFromFloat(next);
    gravity = VectorScaleX(gravity, scale.m_q);
    VectorHolder previous = VectorHolderFromMemory(step->field_0x260);
    step->pphys->dvGravity = ScaleByReciprocalX(gravity, previous.m_q);
    step->field_0x260 = next;
}
