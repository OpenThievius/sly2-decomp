// SPDX-License-Identifier: GPL-3.0-or-later
#include "carrypart.h"

extern "C" void Carry_UpdateReach(CARRYPART *pcarry);

extern "C" void Carry_UpdateReach_thunk(void *unused, CARRYPART *pcarry) {
    Carry_UpdateReach(pcarry);
}
