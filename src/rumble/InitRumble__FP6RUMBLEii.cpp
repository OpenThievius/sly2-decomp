// SPDX-License-Identifier: GPL-3.0-or-later
#include "rumble.h"
void SetRumbleRums(RUMBLE *rumble, RUMS rums);

extern "C" {


void InitRumble__FP6RUMBLEii(RUMBLE *rumble, s32 port, s32 slot) {
    if (rumble->rums == RUMS_Off) {
        SetRumbleRums(rumble, RUMS_Idle);
    } else {
        SetRumbleRums(rumble, RUMS_StoppingToIdle);
    }
    rumble->nPort = port;
    rumble->nSlot = slot;
}
}
