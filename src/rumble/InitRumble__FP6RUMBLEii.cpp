// SPDX-License-Identifier: GPL-3.0-or-later
#include "rumble.h"

extern "C" {
void SetRumbleRums__FP6RUMBLE4RUMS(RUMBLE *, RUMS);

void InitRumble__FP6RUMBLEii(RUMBLE *rumble, s32 port, s32 slot) {
    if (rumble->rums == RUMS_Off) {
        SetRumbleRums__FP6RUMBLE4RUMS(rumble, RUMS_Idle);
    } else {
        SetRumbleRums__FP6RUMBLE4RUMS(rumble, RUMS_StoppingToIdle);
    }
    rumble->nPort = port;
    rumble->nSlot = slot;
}
}
