/* SPDX-License-Identifier: GPL-3.0-or-later */
/* VEHICLEGUN, one of a vehicle's guns (VEHICLE::apgun, 0xB0 bytes): the vehicle it belongs to, the Sma it drives, the two button masks
   that fire it and the ammunition slot and cost of a shot. CopyVehicleGun copies the block from 0x14 on (0x9C bytes). Fields from
   the readers named; UpdateVehicleInput reads sma and the masks on a gun it also passes to FVehicleGunHasAmmo (so it is this class).
   C++ only. */
#ifndef SLY2_VEHICLEGUN_H
#define SLY2_VEHICLEGUN_H
#include "types.h"
#include "lm.h"
#include "vehicle.h"

struct VEHICLEGUN {
    /* 0x00 */ void *pframe;      /* the first words are BASIC's (lo.h), written by hand here: AddVehicleGun, CloneVehicle clear these two */
    /* 0x04 */ void *psidebag;
    u8 unknown_0x8[0x4];
    /* 0x0C */ void *vtable;      /* the same two set it */
    /* 0x10 */ VEHICLE *pvehicle; /* readers: FVehicleGunHasAmmo, SpendVehicleGunAmmo (its ammunition slot) */
    union {
        /* 0x14 */ u8 field_0x14[0x4]; /* CopyVehicleGun copies from here on (0x9C bytes in all) */
        /* 0x14 */ s32 oid;            /* the same word: the id AddVehicleGun is given and PgunFindVehicleGun finds the gun by */
    };
    /* 0x18 */ s32 oidSm;         /* PostVehicleLoad */
    /* 0x1C */ struct SM *psm;    /* PostVehicleLoad: the object oidSm names */
    /* 0x20 */ struct SMA *sma;   /* reader: UpdateVehicleInput (SetSmaGoal 0x67 when it fires, 0x68 on a press) */
    /* 0x24 */ u32 heldMask;      /* UpdateVehicleInput tests the stick's held buttons against it */
    /* 0x28 */ s32 pressedMask;   /* UpdateVehicleInput passes it to FButtonPressedWithin */
    /* 0x2C */ s32 oidXf;         /* PostVehicleLoad: -1 for none */
    /* 0x30 */ struct XF *pxf;    /* PostVehicleLoad: the frame oidXf names */
    /* 0x34 */ void *pact;        /* PostVehicleLoad: CreateXfAct1's result */
    /* 0x38 */ s32 oidMuzzle;     /* PostVehicleLoad: -1 for none */
    /* 0x3C */ struct LO *ploMuzzle; /* PostVehicleLoad: the object oidMuzzle names */
    /* the unions give the names UpdateVehicle reads the bytes by */
    union {
        /* 0x40 */ struct LM lmRad;     /* the limits of the aim's elevation */
        /* 0x40 */ struct BYTES8 field_0x40; /* InitVehicleGun sets the defaults from here to 0x68 and from 0x88 on */
    };
    union {
        /* 0x48 */ struct LM lmSpeed;   /* and of the shot's speed */
        /* 0x48 */ struct BYTES8 field_0x48;
    };
    union {
        /* 0x50 */ struct CLQ clqFlight; /* the shot's flight time by the distance to the target */
        /* 0x50 */ struct VECTOR field_0x50;
    };
    union {
        /* 0x60 */ struct LM lmFlight;  /* and its limits */
        /* 0x60 */ struct BYTES8 field_0x60;
    };
    /* 0x68 */ f32 gravity;       /* UpdateVehicle: the shot's gravity */
    /* 0x6C */ s32 iammo;         /* the ammunition slot: FVehicleGunHasAmmo, SpendVehicleGunAmmo */
    /* 0x70 */ s32 cost;          /* what a shot takes: FVehicleGunHasAmmo (needs it), SpendVehicleGunAmmo (spends it) */
    /* 0x74 */ f32 rad;          /* UpdateVehicle: the elevation it aims at */
    /* 0x78 */ f32 speed;        /* and the shot's speed */
    /* 0x7C */ f32 sStandoff;   /* UpdateVehicleAi: how far from its target it circles */
    /* 0x80 */ s32 mode;        /* PgunFindActiveVehicleGun passes over a gun whose mode is 4; UpdateVehicleAi: how to approach the target with it */
    /* 0x84 */ struct LO *ploZone; /* UpdateVehicleAi: it fires only at a target in this volume, when set */
    /* 0x88 */ struct LM lmEngage; /* UpdateVehicleAi: the distances it starts to fight at */
    /* 0x90 */ struct LM lmKeep;   /* and stays in the fight at */
    /* 0x98 */ struct LM lmReload; /* seconds from one shot to the next */
    /* 0xA0 */ s32 fOnTarget;    /* UpdateVehicle: a shot within the limits reaches the target */
    u8 unknown_0xA4[0xC];
};

#ifdef __cplusplus
/* Functions that several sources call. */
struct VEHICLE;

extern "C" {
int FVehicleGunHasAmmo(VEHICLEGUN *gun);
void InitVehicleGun(VEHICLEGUN *gun, VEHICLE *pvehicle);
}
#endif

#endif
