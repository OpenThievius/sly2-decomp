/* SPDX-License-Identifier: GPL-3.0-or-later */
/* CARRYTHROW, the carry part a JT starts in place (JT::PvCarry() at 0x11B0; MURRAY::PvCarry() at 0x1910 is the second one): no
   vtable, a part of the player. CarryThrow_Init fills it, CarryThrow_Launch throws what it holds, CarryThrow_EnsureBlends and
   CarryThrow_SetState are its other functions, func_00220498 asks it about a target. Not CARRY (carry.h), the LO Murray holds.
   Fields are certain by their readers being the part's own functions.  */
#ifndef SLY2_CARRYTHROW_H
#define SLY2_CARRYTHROW_H
#include "sly2.h"
#include "lm.h"

struct JT;
struct SO;
struct LO;

union CARRYVECTOR { QW q; f32 f[4]; };

/* CARRYTHROW::state, set by CarryThrow_SetState */
enum CARRYTHROWS {
    CARRYTHROWS_Nil = -1,      /* carries nothing */
    CARRYTHROWS_Hold = 0,
    CARRYTHROWS_TurnRight = 1,
    CARRYTHROWS_TurnLeft = 2,
    CARRYTHROWS_PickUp = 3,
    CARRYTHROWS_Aim = 4,
    CARRYTHROWS_AimTurnRight = 5,
    CARRYTHROWS_AimTurnLeft = 6,
    CARRYTHROWS_Throw = 7
};

/* one point of the displayed arc */
struct ARCPOINT {
    /* 0x00 */ f32 t;
    /* 0x04 */ f32 fVisible;
    /* 0x08 */ s32 field_0x8;
    u8 unknown_0xC[0x4];
    /* 0x10 */ MATRIX4 mat;
};

/* the object that shows the arc (CARRYTHROW::ploDisplay) */
struct ARCDISPLAY {
    u8 unknown_0x0[0x154];
    /* 0x154 */ s32 field_0x154; /* CarryThrow_SetState sets 1 before it adds the object */
    /* 0x158 */ s32 cpoint;
    /* 0x15C */ ARCPOINT *apoint;
    /* 0x160 */ s32 field_0x160; /* CarryThrow_SetState clears it there too */
};

struct CARRYTHROW {
    /* 0x00 */ struct JT *pjtOwner; /* CarryThrow_Init stores it; CarryThrow_Launch passes it to the heading weight, CarryThrow_EnsureBlends to every blend */
    /* 0x04 */ s32 state;           /* CarryThrow_Init sets -1 (CarryThrow_SetState); func_00220498 tests -1 and 3 */
    /* 0x08 */ f32 tState;          /* CarryThrow_SetState: the clock when the state was entered */
    /* 0x0C */ struct LO *ploSource; /* CarryThrow_SetState: the carried object is put away when it has the same parent */
    /* 0x10 */ struct SO *pso;      /* the carried object: CarryThrow_Launch lets it go; func_00220498 compares it with its target */
    /* 0x14 */ f32 radTurnHold;     /* CarryThrow_Update: a held object farther off the heading than this turns the player; Init: 1.0 */
    /* 0x18 */ f32 radAimMax;       /* the same while aiming, and the heading at the ends of the aim blend; Init: 1.0 */
    /* 0x1C */ struct LM lmReach;   /* the distances the aim point may be from the player; Init: 500 to 1500 */
    /* 0x24 */ f32 dtArcMax;        /* the flight time the shown arc covers; Init: 1.5 */
    /* 0x28 */ f32 svAim;           /* the speed of the aim point; Init: 1000 */
    u8 unknown_0x2C[0x4];
    /* 0x30 */ union CARRYVECTOR omega; /* CarryThrow_Init sets (0, 0, 25); CarryThrow_Launch passes it through the heading weight to slot 36 of the carried object */
    union {
        /* 0x40 */ f32 agHold[6];   /* CarryThrow_SetState: the hold blend's weights, three words a segment */
    /* 0x40 */ u8 ablHold[0x18];   /* CarryThrow_EnsureBlends: the hold blend (EnsureAsegBlendDynamic fills it) */
    };
    /* 0x58 */ void *pasegblHold;  /* CarryThrow_EnsureBlends */
    /* 0x5C */ void *pasegTurnRight; /* CarryThrow_SetState: state 1 */
    /* 0x60 */ void *pasegTurnLeft;  /* state 2 */
    /* 0x64 */ void *pasegPickUp;    /* state 3 */
    union {
        /* 0x68 */ f32 agAim[12];  /* the aim blend's weights, three words a segment */
        /* 0x68 */ u8 ablAim[0x30]; /* CarryThrow_EnsureBlends */
    };
    /* 0x98 */ void *pasegblAim;   /* CarryThrow_EnsureBlends */
    /* 0x9C */ void *pasegAimTurnRight; /* CarryThrow_SetState: state 5 */
    /* 0xA0 */ void *pasegAimTurnLeft;  /* state 6 */
    union {
        /* 0xA4 */ f32 agThrow[6]; /* the throw blend's weights, the same way */
        /* 0xA4 */ u8 ablThrow[0x18]; /* CarryThrow_EnsureBlends */
    };
    /* 0xBC */ void *pasegblThrow; /* CarryThrow_EnsureBlends */
    /* 0xC0 */ union CARRYVECTOR vecAim;    /* CarryThrow_Init sets (1000, 0, 0) */
    /* 0xD0 */ union CARRYVECTOR vecLaunch; /* CarryThrow_Init sets (42, -73, -50) */
    union CARRYVECTOR cameraAnchor; /* func_00220388 uses this position for the camera goal */
    /* 0xF0 */ QW velocity;         /* CarryThrow_Launch passes it to slot 35 of the carried object */
    /* 0x100: the timed move of the aim point (cameraAnchor): CarryThrow_Update */
    /* 0x100 */ QW posAimStart;
    /* 0x110 */ QW posAimEnd;
    /* 0x120 */ f32 tAimStart;
    /* 0x124 */ f32 dtAim;
    /* 0x128 */ s32 fAimMoving;
    /* 0x12C */ struct LO *ploDisplay; /* CarryThrow_Launch removes it (slot 9) when set; an ARCDISPLAY */
    /* 0x130 */ f32 tArc;          /* the flight time of the arc now shown */
};

#if defined(__mips__)
typedef char check_CARRYTHROW_pso[((unsigned int)&((struct CARRYTHROW *)0)->pso == 0x10) ? 1 : -1];
typedef char check_CARRYTHROW_omega[((unsigned int)&((struct CARRYTHROW *)0)->omega == 0x30) ? 1 : -1];
typedef char check_CARRYTHROW_vecAim[((unsigned int)&((struct CARRYTHROW *)0)->vecAim == 0xC0) ? 1 : -1];
typedef char check_CARRYTHROW_vecLaunch[((unsigned int)&((struct CARRYTHROW *)0)->vecLaunch == 0xD0) ? 1 : -1];
typedef char check_CARRYTHROW_cameraAnchor[((unsigned int)&((struct CARRYTHROW *)0)->cameraAnchor == 0xE0) ? 1 : -1];
typedef char check_CARRYTHROW_velocity[((unsigned int)&((struct CARRYTHROW *)0)->velocity == 0xF0) ? 1 : -1];
typedef char check_CARRYTHROW_ploDisplay[((unsigned int)&((struct CARRYTHROW *)0)->ploDisplay == 0x12C) ? 1 : -1];
#endif
#endif
