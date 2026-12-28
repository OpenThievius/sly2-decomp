/* SPDX-License-Identifier: GPL-3.0-or-later */
/* VEHICLE, a drivable vehicle (retail's InitVehicle, SetVehicleState, AddVehicleWheel ... and the Ref bindings that call them):
   a PO (include/po.h) whose own fields start at 0x180. Only the fields the readers named below use are declared; the rest are
   sized gaps. In C the PO part is a plain gap. C and C++. */
#ifndef SLY2_VEHICLE_H
#define SLY2_VEHICLE_H
#include "types.h"
#include "bytes8.h"
#include "sly2.h"
#include "clq.h"
#include "lm.h"
#ifdef __cplusplus
#include "po.h"
#endif

struct LO;
struct CRV;
struct SM;
struct SMA;
struct BLOT;
struct AMB;
struct VEHICLEGUN;
struct PATHZONE;
struct AMB;

/* VEHICLE::state */
enum VEHICLESTATE {
    VEHICLESTATE_None = -1,
    VEHICLESTATE_Parked = 0,
    VEHICLESTATE_Ai = 1,
    VEHICLESTATE_Driven = 2,
    VEHICLESTATE_Destroyed = 3
};

/* VEHICLE::aiState */
enum VEHICLEAI {
    VEHICLEAI_Off = -1,
    VEHICLEAI_Decide = 0,
    VEHICLEAI_Attack = 1,
    VEHICLEAI_Collect = 2, /* drives to an ammunition pickup */
    VEHICLEAI_Flee = 3
};

/* one of the vehicle's wheels, 0x60 bytes (AddVehicleWheel fills the next one from a script's arguments) */
struct VEHICLEWHEEL {
    /* 0x00 */ s32 oid;          /* AddVehicleWheel (the script's object id) */
    /* 0x04 */ struct XF *pxf;    /* RenderVehicleSelf: the frame the wheel is drawn with */
    /* 0x08 */ void *pxps;       /* the head of the wheel's contact list: AddVehicleCustomXps and NotifyVehicleXpEnded pass its address
                                  (DiscardSoXpsWith walks and unlinks it) */
    /* 0x0C */ f32 uX;           /* PostVehicleLoad: posRest.x over the widest wheel's x */
    /* 0x10 */ f32 uY;           /* PostVehicleLoad: posRest.y over the widest wheel's y */
    /* 0x14 */ f32 radSteer;     /* RenderVehicleSelf */
    /* 0x18 */ f32 dradSpin;     /* RenderVehicleSelf */
    /* 0x1C */ f32 radSpin;      /* RenderVehicleSelf */
    /* 0x20 */ f32 radius;       /* AddVehicleWheel (the script's radius), UpdateVehicleBounds (extends the bounds by it) */
#ifdef __cplusplus
    union {
        /* 0x24 */ struct BYTES8 field_0x24; /* AddVehicleWheel copies the script's eight bytes */
        /* 0x24 */ struct LM lmTravel;  /* the same: AddVehicleGravityAcceleration (0x1D2E18), the suspension's travel */
    };
#else
    /* 0x24 */ struct BYTES8 field_0x24; /* AddVehicleWheel copies the script's eight bytes */
#endif
    u8 unknown_0x2C[0x4];
    /* 0x30 */ struct VECTOR posRest; /* RenderVehicleSelf: the wheel's position with no suspension travel */
    /* 0x40 */ struct VECTOR posTop; /* PostVehicleLoad: posRest moved up by lmTravel.gMax */
    /* 0x50 */ QW pos;           /* UpdateVehicleBounds (converted with ConvertAloPos, extends the bounds) */
};

/* one of the vehicle's axles, 0x14 bytes */
struct VEHICLEAXLE {
    /* 0x00 */ s32 oid;          /* PostVehicleLoad */
    /* 0x04 */ struct XF *pxf;   /* PostVehicleLoad: the frame it finds for oid */
    /* 0x08 */ void *pact;       /* PostVehicleLoad: CreateXfAct1's result */
#ifdef __cplusplus
    union {
        /* 0x0C */ struct BYTES8 field_0xC; /* AddVehicleAxle copies the script's eight bytes */
        /* 0x0C */ struct LM lmTurn;        /* the same: UpdateVehicle limits the axle's angle to it */
    };
#else
    /* 0x0C */ struct BYTES8 field_0xC; /* AddVehicleAxle copies the script's eight bytes */
#endif
};

/* one ammunition slot, 0xC bytes (RefSetVehicleAmmo, RefSetVehicleAmmoType, RefCAmmoVehicle go through the three functions) */
struct VEHICLEAMMO {
    /* 0x0 */ s32 cammo;         /* CAmmoVehicle returns it, SetVehicleAmmo sets it, FVehicleGunHasAmmo and SpendVehicleGunAmmo use it */
    /* 0x4 */ s32 cammoMax;      /* SetVehicleAmmoType sets it (RefSetVehicleAmmoType's second argument); CollectVehicleAmmo fills cammo up to it */
    /* 0x8 */ f32 bias;          /* SetVehicleAmmoType sets it; PloFindVehicleAmmoPickup adds it to a target's distance */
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
    /* 0x4A0 */ f32 sWheelbase;  /* AddVehicleGravityAcceleration (0x1D2E18): the arm of the yaw limit; PostVehicleLoad sets it to the wheels' extent in x */
    /* 0x4A4 */ s32 caxle;       /* PostVehicleLoad */
    /* 0x4A8 */ struct VEHICLEAXLE aaxle[4]; /* PostVehicleLoad */
    /* 0x4F8 */ s32 cgun;        /* AddVehicleGun, CloneVehicle, PgunFindActiveVehicleGun, PgunFindVehicleGun, UpdateVehicleInput (five agree) */
    /* 0x4FC */ struct VEHICLEGUN *apgun[8]; /* the same: the guns, at most 8 */
    /* 0x51C */ f32 speedMax;    /* InitVehicle sets it; UpdateVehicleInput drives speedGoal to it while the button is held */
    /* 0x520 */ struct CLQ clqAccel;    /* AddVehicleGravityAcceleration (0x1D2E18): the engine's acceleration by the fraction of speedMax */
    u8 unknown_0x52C[0x4];
    /* 0x530 */ struct LM lmAccel;      /* the same: the limits of that acceleration */
    /* 0x538 */ f32 accelBrake;  /* the same: the acceleration against the direction of travel */
    /* 0x53C */ f32 gripLateral; /* the same: scales the wheels' summed impulse into the grip */
    /* 0x540 */ f32 heading;     /* UpdateVehicleInput, UpdateVehicleAi */
    /* 0x544 */ f32 headingGoal; /* UpdateVehicleInput (from the stick), UpdateVehicleAi, SteerVehicleAlongPath (toward a point of the path) */
    /* 0x548 */ f32 uSteer;     /* UpdateVehicle: how hard it steers toward headingGoal */
    /* 0x54C */ f32 aim;         /* UpdateVehicleInput, UpdateVehicleAi */
    /* 0x550 */ f32 speedGoal;   /* UpdateVehicleInput, UpdateVehicleAi, SteerVehicleAlongPath */
    /* 0x554 */ f32 dradYawGoal; /* AddVehicleGravityAcceleration (0x1D2E18): the yaw rate it steers to */
    /* 0x558 */ f32 uSpeedGoal;  /* the same: the fraction of speedGoal it drives to */
    /* 0x55C */ s32 hpMax;       /* ResetVehicle copies it to hp; UpdateVehicleHpBlot divides by it */
    /* 0x560 */ s32 hp;          /* ResetVehicle */
    /* 0x564 */ s32 fHpInverted; /* UpdateVehicleHpBlot: the blot shows the damage taken instead of the health left */
    /* 0x568 */ struct BLOT *pblot; /* SetVehicleState (a method): the vehicle's HUD blot: Select(-1) and PlayBlotSpriteLabel when the state leaves 0, Hide when it enters 0 */
    /* 0x56C */ struct SM *psm;  /* PostVehicleLoad: the state machine psma runs */
    /* 0x570 */ struct SMA *psma; /* ResetVehicle (snapped to its goal), SetVehicleState */
    /* 0x574 */ struct VEHICLEAMMO aammo[3]; /* SetVehicleAmmoType, CAmmoVehicle, SetVehicleAmmo, PloFindVehicleAmmoPickup */
    /* 0x598 */ struct AMB *pamb; /* the engine's sound while it is driven: SetVehicleState, UpdateVehicle */
    /* 0x59C */ s32 sfxid;       /* SetVehicleState: the sound pamb plays, -1 for none */
    /* 0x5A0 */ f32 uVolume;     /* UpdateVehicle: pamb's volume, eased toward the speed */
    /* 0x5A4 */ struct LO *ploTarget; /* UpdateVehicleAi: what it hunts; UpdateVehicle aims the guns at it */
    /* 0x5A8 */ struct PATHZONE *ppathzone; /* UpdateVehicleAi: where it finds its path */
    /* 0x5AC */ struct CRV *pcrv; /* the path it drives along: UpdateVehicleAi, SteerVehicleAlongPath */
    /* 0x5B0 */ f32 sPath;       /* how far along it is: the same two */
    /* 0x5B4 */ f32 tFireNext;   /* UpdateVehicleAi: the earliest time of its next shot */
    /* 0x5B8 */ struct LO *ploChase; /* PloFindVehicleAmmoPickup (the target it prefers) */
    /* 0x5BC */ struct VEHICLEGUN *pgunActive; /* UpdateVehicleAi: the gun it fights with (PgunFindActiveVehicleGun) */
    /* 0x5C0 */ f32 tUprightLast; /* AddVehicleGravityAcceleration (0x1D2E18): it rights the vehicle when this is more than 3 s ago */
};

#endif
