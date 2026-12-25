// SPDX-License-Identifier: GPL-3.0-or-later
#include "tn.h"

extern "C" void UpdateTnCallback(TN *, int);

// Forces the tunnel's state (-1: none, the focus's position decides) and applies it.
void SetTnTnsOverride(TN *tn, int state)
{
    if (state != tn->tnsOverride) {
        tn->tnsOverride = state;
        UpdateTnCallback(tn, 0);
    }
}
