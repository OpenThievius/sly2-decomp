// SPDX-License-Identifier: GPL-3.0-or-later
#include "pzo_hide.h"
#define CHASER_STATES 5
#define FLT_MAX 3.402823466e+38f

struct SOHIT;
extern "C" void SoHit_Init(SOHIT *pso);
extern "C" void Chaser_SetTurnSmp(CHASER *, float);
extern "C" void Chaser_SetSpeedGain(CHASER *, float);
extern "C" void ClearAnimEntryOids(void *unused, int count, ANIMENTRY *pentry);
extern "C" void Chaser_Init(CHASER *pchaser)
{
    SoHit_Init(pchaser);
    pchaser->clqRemaining.g0 = 1.0f;
    pchaser->clqTurn.g0 = 1.0f;
    pchaser->clqYaw.g1 = 1.0f;
    pchaser->field_0x338 = 250.0f;
    pchaser->lmYaw.gMin = -FLT_MAX;
    pchaser->lmYaw.gMax = FLT_MAX;
    Chaser_SetTurnSmp(pchaser, 1.0f);
    Chaser_SetSpeedGain(pchaser, 1.0f);
    ClearAnimEntryOids(pchaser, CHASER_STATES, pchaser->aentry);
    pchaser->state = -1;
}
