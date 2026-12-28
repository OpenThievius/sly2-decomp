// SPDX-License-Identifier: GPL-3.0-or-later
#include "tn.h"

// Gives the address of the tunnel's curve pointer; 0 when it has no curve.
extern "C" int GetCameraZoneRail(TN *tn, void **curve)
{
    if (!tn->pcrv) return 0;
    *curve = &tn->pcrv;
    return 1;
}
