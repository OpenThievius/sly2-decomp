// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
#include "so.h"
#include "beacon.h"

#define CLASS_ID_PO 0x32
#define OBJECT_FLAGS_SET 0xA

extern "C" void InitSo(SO *);

// Initializes a beacon.
extern "C" void InitBeacon(BEACON *beacon)
{
    InitSo(beacon);
    beacon->focusClass = CLASS_ID_PO;
    beacon->nearDistance = 300.0f;
    beacon->farDistance = 500.0f;
    beacon->heightCameraSerial = -1;
    beacon->gadget = -1;
    u32 flags = beacon->grfSw;
    if ((flags ^ 1) & 1)
        beacon->pgrfentry->grf |= OBJECT_FLAGS_SET;
    else
        beacon->grfSw = flags | OBJECT_FLAGS_SET;
    beacon->grfso &= (~0UL ^ (1UL << 35));
}
