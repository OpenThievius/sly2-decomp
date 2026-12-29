// SPDX-License-Identifier: GPL-3.0-or-later
#include "carrythrow.h"

extern "C" void CarryThrow_Init(CARRYTHROW *pcarry, JT *pjtOwner)
{
    CARRYVECTOR *pomega = &pcarry->omega;
    CARRYVECTOR *pvecAim = &pcarry->vecAim;
    CARRYVECTOR *pvecLaunch = &pcarry->vecLaunch;
    pcarry->pjtOwner = pjtOwner;
    pcarry->state = CARRYTHROWS_Nil;
    pcarry->lmReach.gMin = 500.0f;
    pcarry->lmReach.gMax = 1500.0f;
    pcarry->dtArcMax = 1.5f;
    pcarry->radAimMax = pcarry->radTurnHold = 1.0f;
    pcarry->svAim = 1000.0f;
    pomega->f[0] = 0.0f;
    pomega->f[1] = 0.0f;
    pomega->f[2] = 25.0f;
    pvecAim->f[0] = 1000.0f;
    pvecAim->f[1] = 0.0f;
    pvecAim->f[2] = 0.0f;
    pvecLaunch->f[0] = 42.0f;
    pvecLaunch->f[1] = -73.0f;
    pvecLaunch->f[2] = -50.0f;
}
