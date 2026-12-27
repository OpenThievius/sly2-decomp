// SPDX-License-Identifier: GPL-3.0-or-later
#include "pzo_hide.h"
#define CHASER_STATES 5
#define FLT_MAX 3.402823466e+38f

struct SOHIT;
extern "C" void func_0017F090(SOHIT *pso);
extern "C" void func_001813C0(CHASER *, float);
extern "C" void func_001813F0(CHASER *, float);
extern "C" void func_0017F3E0(void *unused, int count, ANIMENTRY *pentry);
extern "C" void Chaser_Init(CHASER *pchaser)
{
    func_0017F090(pchaser);
    pchaser->clqRemaining.g0 = 1.0f;
    pchaser->clqTurn.g0 = 1.0f;
    pchaser->clqYaw.g1 = 1.0f;
    pchaser->field_0x338 = 250.0f;
    pchaser->lmYaw.gMin = -FLT_MAX;
    pchaser->lmYaw.gMax = FLT_MAX;
    func_001813C0(pchaser, 1.0f);
    func_001813F0(pchaser, 1.0f);
    func_0017F3E0(pchaser, CHASER_STATES, pchaser->aentry);
    pchaser->state = -1;
}
