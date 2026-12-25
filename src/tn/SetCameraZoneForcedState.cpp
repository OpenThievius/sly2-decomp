// SPDX-License-Identifier: GPL-3.0-or-later
#include "tn.h"

extern "C" void UpdateCameraZoneState(TN *, int);

// Forces the tunnel's state (-1: none, the focus's position decides) and applies it.
void SetCameraZoneForcedState(TN *tn, int state)
{
    if (state != tn->tnsOverride) {
        tn->tnsOverride = state;
        UpdateCameraZoneState(tn, 0);
    }
}
