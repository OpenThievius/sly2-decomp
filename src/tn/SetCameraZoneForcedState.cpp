// SPDX-License-Identifier: GPL-3.0-or-later
#include "tn.h"

extern "C" void UpdateCameraZoneState(TN *, int);

// Forces the tunnel's state (TN_NO_OVERRIDE: none, the focus's position decides) and applies it.
extern "C" void SetCameraZoneForcedState(TN *tn, int state)
{
    if (state != tn->tnsOverride) {
        tn->tnsOverride = state;
        UpdateCameraZoneState(tn, 0);
    }
}
