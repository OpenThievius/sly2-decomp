/* SPDX-License-Identifier: GPL-3.0-or-later */
/* VEHICLEGUN, one of a vehicle's guns (VEHICLE::apgun, 0xB0 bytes): the vehicle it belongs to, the Sma it drives, the two button masks
   that fire it and the ammunition slot and cost of a shot. CopyVehicleGun copies the block from 0x14 on (0x9C bytes). Fields from
   the readers named; func_001D2150 reads sma and the masks on a gun it also passes to FVehicleGunHasAmmo (so it is this class).
   C++ only. */
#ifndef SLY2_VEHICLEGUN_H
#define SLY2_VEHICLEGUN_H
#include "types.h"
#include "vehicle.h"

struct VEHICLEGUN {
    /* 0x00 */ void *pframe;      /* the first words are BASIC's (lo.h), written by hand here: AddVehicleGun, CloneVehicle clear these two */
    /* 0x04 */ void *psidebag;
    u8 unknown_0x8[0x4];
    /* 0x0C */ void *vtable;      /* the same two set it */
    /* 0x10 */ VEHICLE *pvehicle; /* readers: FVehicleGunHasAmmo, SpendVehicleGunAmmo (its ammunition slot) */
    union {
        /* 0x14 */ u8 field_0x14[0x4]; /* CopyVehicleGun copies from here on (0x9C bytes in all) */
        /* 0x14 */ s32 word_0x14;      /* the same word: AddVehicleGun (the script's first argument) */
    };
    /* 0x18 */ s32 oidSm;         /* PostVehicleLoad */
    /* 0x1C */ struct SM *psm;    /* PostVehicleLoad: the object oidSm names */
    /* 0x20 */ struct SMA *sma;   /* reader: func_001D2150 (SetSmaGoal 0x67 when it fires, 0x68 on a press) */
    /* 0x24 */ u32 heldMask;      /* func_001D2150 tests the stick's held buttons against it */
    /* 0x28 */ s32 pressedMask;   /* func_001D2150 passes it to FButtonPressedWithin */
    /* 0x2C */ s32 oidXf;         /* PostVehicleLoad: -1 for none */
    /* 0x30 */ struct XF *pxf;    /* PostVehicleLoad: the frame oidXf names */
    /* 0x34 */ void *pact;        /* PostVehicleLoad: func_0012DC18's result */
    /* 0x38 */ s32 oidMuzzle;     /* PostVehicleLoad: -1 for none */
    /* 0x3C */ struct LO *ploMuzzle; /* PostVehicleLoad: the object oidMuzzle names */
    /* 0x40 */ struct BYTES8 field_0x40; /* InitVehicleGun sets the defaults from here to 0x68 and from 0x88 on */
    /* 0x48 */ struct BYTES8 field_0x48;
    /* 0x50 */ struct VECTOR field_0x50;
    /* 0x60 */ struct BYTES8 field_0x60;
    /* 0x68 */ f32 field_0x68;
    /* 0x6C */ s32 iammo;         /* the ammunition slot: FVehicleGunHasAmmo, SpendVehicleGunAmmo */
    /* 0x70 */ s32 cost;          /* what a shot takes: FVehicleGunHasAmmo (needs it), SpendVehicleGunAmmo (spends it) */
    u8 unknown_0x74[0xC];
    /* 0x80 */ s32 mode;        /* func_001D2240 passes over a gun whose mode is 4 */
    u8 unknown_0x84[0x4];
    /* 0x88 */ f32 field_0x88;
    /* 0x8C */ f32 field_0x8C;
    /* 0x90 */ s32 field_0x90;
    /* 0x94 */ f32 field_0x94;
    /* 0x98 */ f32 field_0x98;
    /* 0x9C */ f32 field_0x9C;
    u8 unknown_0xA0[0x10];
};
#endif
