// SPDX-License-Identifier: GPL-3.0-or-later
#include "carrypart.h"
#include "carrythrow.h"

extern "C" void Carry_Init(CARRYPART *pcarry)
{
    pcarry->state = CARRYTHROWS_Nil;
    pcarry->kind = CARRYKIND_NONE;
}
