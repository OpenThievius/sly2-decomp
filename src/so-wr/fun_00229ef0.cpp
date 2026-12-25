// SPDX-License-Identifier: GPL-3.0-or-later
#include "sw.h"
#include "so.h"

#define CLASS_ID_PO 0x32
#define OBJECT_FLAGS_SET 0xA

/* the beacon over an object of the level (so_wr_22a908.cpp draws it), as its constructor sees it */
struct BEACON : SO {
    /* 0x150 */ u8 unknown_0x150[0x4];
    /* 0x154 */ s32 focusClass;    /* the class the focused object must have for the beacon to become active */
    /* 0x158 */ f32 nearDistance;  /* it becomes active within this distance of the focus */
    /* 0x15C */ f32 farDistance;   /* and stays so up to this one */
    u8 unknown_0x160[0x18];
    /* 0x178 */ s32 heightCameraSerial; /* the camera activation the height was computed for, -1 for none */
    u8 unknown_0x17C[0x8];
    /* 0x184 */ s32 gadget;        /* the gadget that puts the beacon out once it is acquired, -1 for none */
};
extern "C" void InitSo(SO *);

// Initializes a beacon.
extern "C" void func_00229EF0(BEACON *beacon)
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
