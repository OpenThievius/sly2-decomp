/* SPDX-License-Identifier: GPL-3.0-or-later */
/* VEHICLE, a drivable vehicle (retail's InitVehicle, SetVehicleState, AddVehicleWheel ... and the Ref bindings that call them):
   a PO (include/po.h) whose own fields start at 0x180. Only the fields the readers named below use are declared; the rest are
   sized gaps. In C the PO part is a plain gap. C and C++. */
#ifndef SLY2_VEHICLE_H
#define SLY2_VEHICLE_H
#include "types.h"
#include "bytes8.h"
#include "sly2.h"
#ifdef __cplusplus
#include "po.h"
#endif

struct LO;
struct CRV;
struct SMA;
struct BLOT;
struct VEHICLEGUN;

/* one of the vehicle's wheels, 0x60 bytes (AddVehicleWheel fills the next one from a script's arguments) */
struct VEHICLEWHEEL {
    /* 0x00 */ s32 oid;          /* AddVehicleWheel (the script's object id) */
    /* 0x04 */ struct XF *pxf;    /* func_001D41F8: the frame the wheel is drawn with */
    /* 0x08 */ void *pxps;       /* the head of the wheel's contact list: AddVehicleCustomXps and NotifyVehicleXpEnded pass its address
                                  (func_001F4DA8 walks and unlinks it) */
    u8 unknown_0xC[0x8];
    /* 0x14 */ f32 radSteer;     /* func_001D41F8 */
    /* 0x18 */ f32 dradSpin;     /* func_001D41F8 */
    /* 0x1C */ f32 radSpin;      /* func_001D41F8 */
    /* 0x20 */ f32 radius;       /* AddVehicleWheel (the script's radius), UpdateVehicleBounds (extends the bounds by it) */
    /* 0x24 */ struct BYTES8 field_0x24; /* AddVehicleWheel copies the script's eight bytes */
    u8 unknown_0x2C[0x4];
    /* 0x30 */ struct VECTOR posRest; /* func_001D41F8: the wheel's position with no suspension travel */
    u8 unknown_0x40[0x10];
    /* 0x50 */ QW pos;           /* UpdateVehicleBounds (converted with ConvertAloPos, extends the bounds) */
};

/* one ammunition slot, 0xC bytes (RefSetVehicleAmmo, RefSetVehicleAmmoType, RefCAmmoVehicle go through the three functions) */
struct VEHICLEAMMO {
    /* 0x0 */ s32 cammo;         /* func_001D4D00 returns it, func_001D4D18 sets it, FVehicleGunHasAmmo and SpendVehicleGunAmmo use it */
    /* 0x4 */ s32 ammoType;      /* func_001D4CE0 sets it (RefSetVehicleAmmoType's second argument) */
    /* 0x8 */ f32 bias;          /* func_001D4CE0 sets it; func_001D22D0 adds it to a target's distance */
};

#ifdef __cplusplus
struct VEHICLE : PO {
#else
struct VEHICLE {
    u8 unknown_0x0[0x180]; /* a PO in C++ */
#endif
    /* 0x180 */ s32 state;       /* OnVehicleActive (2 is driven), SetVehicleState */
    /* 0x184 */ f32 tState;      /* SetVehicleState: the time of the change (the clock's t) */
    /* 0x188 */ s32 aiState;     /* SetVehicleAiState */
    /* 0x18C */ f32 tAiState;    /* SetVehicleAiState: the time of the change */
    /* 0x190 */ s32 cwheel;      /* AddVehicleWheel (at most 8), NotifyVehicleXpEnded, AddVehicleCustomXps, UpdateVehicleBounds */
    u8 unknown_0x194[0xC];
    /* 0x1A0 */ struct VEHICLEWHEEL awheel[8]; /* the same functions */
    u8 unknown_0x4A0[0x58];
    /* 0x4F8 */ s32 cgun;        /* AddVehicleGun, CloneVehicle, func_001D2240, func_001D3FA8, func_001D2150 (five agree) */
    /* 0x4FC */ struct VEHICLEGUN *apgun[8]; /* the same: the guns, at most 8 */
    /* 0x51C */ f32 speedMax;    /* InitVehicle sets it; func_001D2150 drives speedGoal to it while the button is held */
    u8 unknown_0x520[0x20];
    /* 0x540 */ f32 heading;     /* func_001D2150, UpdateVehicleAi */
    /* 0x544 */ f32 headingGoal; /* func_001D2150 (from the stick), UpdateVehicleAi, func_001D2490 (toward a point of the path) */
    u8 unknown_0x548[0x4];
    /* 0x54C */ f32 aim;         /* func_001D2150, UpdateVehicleAi */
    /* 0x550 */ f32 speedGoal;   /* func_001D2150, UpdateVehicleAi, func_001D2490 */
    u8 unknown_0x554[0x8];
    /* 0x55C */ s32 hpMax;       /* func_001D14C0 copies it to hp; UpdateVehicleHpBlot divides by it */
    /* 0x560 */ s32 hp;          /* func_001D14C0 */
    u8 unknown_0x564[0x4];
    /* 0x568 */ struct BLOT *pblot; /* SetVehicleState (a method): the vehicle's HUD blot: Select(-1) and func_00213B00 when the state leaves 0, Hide when it enters 0 */
    u8 unknown_0x56C[0x4];
    /* 0x570 */ struct SMA *psma; /* func_001D14C0 (snapped to its goal), SetVehicleState */
    /* 0x574 */ struct VEHICLEAMMO aammo[4]; /* func_001D4CE0, func_001D4D00, func_001D4D18, func_001D22D0 (index 4 and up unread) */
    u8 unknown_0x5A4[0x8];
    /* 0x5AC */ struct CRV *pcrv; /* the path it drives along: UpdateVehicleAi, func_001D2490 */
    /* 0x5B0 */ f32 sPath;       /* how far along it is: the same two */
    u8 unknown_0x5B4[0x4];
    /* 0x5B8 */ struct LO *ploChase; /* func_001D22D0 (the target it prefers) */
};

#endif
