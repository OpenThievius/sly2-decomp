/* SPDX-License-Identifier: GPL-3.0-or-later */
/* JMP, the player's jump part (InitJt starts it in place at JT + 0x2C0: JT::PvJmp). One header for InitJmp (0x195950) and the
   source file of 0x195FB8-0x199400, which hold its functions. The fields are those these functions read or set; InitJmp is the
   part's own constructor, so the fields it sets are certain. C++ only. */
#ifndef SLY2_JMP_H
#define SLY2_JMP_H
#include "sly2.h"
#include "jt.h"
#include "act.h"

/* what JMP::pasega points at, as the jump code reads it: an LO (grfo at 0x28) with words at 0x10C and 0x124 and a kind at 0x17C
   (SetJmpBodyState takes it; retail also stores it in JT words other code reads as an ASEGA *). Its class is not settled. */
struct JMPASEGA { u8 unknown_0x0[0x28]; u64 grfo; u8 unknown_0x30[0x10C - 0x30]; s32 field_0x10C; u8 unknown_0x110[0x124 - 0x110]; s32 field_0x124; u8 unknown_0x128[0x17C - 0x128]; s32 kind; };

struct GEOM;
struct TN;

struct LANDING { LO *plo; s32 field_0x4; s32 field_0x8; };

struct SURFACEACT { u8 unknown_0x0[0x148]; unsigned long flags; };

/* what JT::psoSurface points at, as AddAttachSafePoint and UpdateJmpBodyState read it */
struct SURFACE { u8 unknown_0x0[0x40]; int unk40; u8 unknown_0x44[8]; SURFACEACT *act; u8 unknown_0x50[0x10]; QW pos; u8 unknown_0x70[0x18]; float unk88; };

struct JMP {
    /* 0x00 */ JT *pjt;       /* InitJmp (its argument) */
    /* 0x04 */ s32 kind;      /* InitJmp sets -1 */
    /* 0x08 */ s32 field_0x8;
    /* 0x0C */ JMPASEGA *pasega;
    /* 0x10 */ f32 field_0x10; /* JtbsChooseJtLanding: where on the curve it lands, as the curve's u */
    /* 0x14 */ f32 field_0x14; /* the same as the length along it (or the angle around a handle point) */
    /* 0x18 */ f32 tLaunch;   /* bevy_player_p18_gadget_glide_force: the clock time the quadratic g_clqJmpGlideScale is measured from */
    /* 0x1C */ s32 state;     /* InitJmp sets -1 */
    /* 0x20 */ float tState;
    /* 0x24 */ s32 field_0x24;
    /* 0x28 */ s32 field_0x28;
    /* 0x2C */ s32 pending;
    /* 0x30 */ s32 fStarted;
    /* 0x34 */ f32 gain;      /* bevy_player_p18_gadget_glide_force: the scale of the air force when kind is not 12 */
    /* 0x38 */ f32 field_0x38; /* SetJmpState sets it with gain, by the kind of jump */
    /* 0x3C */ f32 field_0x3C; /* SetJmpState: the height the jump starts at */
    /* 0x40 */ s32 field_0x40;
    /* 0x44 */ f32 field_0x44; /* SetJmpState sets the three to the clock's time */
    /* 0x48 */ f32 field_0x48;
    /* 0x4C */ f32 field_0x4C;
    u8 unknown_0x50[0xA0 - 0x50];
    /* 0xA0 */ QW velWish;    /* bevy_player_p18_gadget_glide_force: turned into the frame the jump moves along */
    /* 0xB0 */ f32 field_0xB0; /* SetJmpState, kind 8: the launch velocity's heading, 1 and its height */
    /* 0xB4 */ f32 field_0xB4;
    /* 0xB8 */ f32 field_0xB8;
    /* 0xBC */ s32 field_0xBC; /* GAdjustJtLandingScore adds a bonus to the landing equal to it; SetJmpBodyState clears it in state -1 */
    /* 0xC0 */ void *field_0xC0; /* PasegJmpBase returns it, outside states 11 to 13 and 17 */
    /* 0xC4 */ void *field_0xC4; /* the same, in state 17 */
    /* 0xC8 */ struct GEOM *pgeomEdge; /* the shape whose edge the jump holds: UpdateJmpActive hands it to FCheckJtEdgeGrab */
    u8 unknown_0xCC[4];
    /* 0xD0 */ QW posEdge;
    /* 0xE0 */ QW dirEdge;
    /* 0xF0 */ QW vecF0;      /* InitJmp copies the constants at 0x2BF740 here */
    /* 0x100 */ s32 field_0x100; /* what field_0x104 points at: 1 a vertex, 2 a face, 3 an edge (FCheckJtEdgeGrab) */
    /* 0x104 */ void *field_0x104; /* that vertex, face or edge of pgeomEdge */
    /* 0x108 */ f32 field_0x108; /* InitJmp sets -60.0 */
    /* 0x10C */ f32 field_0x10C; /* -50.0 */
    /* 0x110 */ f32 field_0x110; /* 75.0 */
    /* 0x114 */ f32 field_0x114; /* 50.0 */
    /* 0x118 */ f32 field_0x118; /* -150.0 */
    /* 0x11C */ f32 field_0x11C; /* 75.0 */
    /* 0x120 */ void *apasegA[5]; /* StartJmpDirectionAseg: the direction animations, picked by field_0x8 (state 2 uses apasegB) */
    /* 0x134 */ void *apasegB[5]; /* StartJmpDirectionAseg; UpdateJmpBodyState applies entry 0 on its own */
    /* 0x148 */ void *field_0x148; /* SetJmpBodyState: the animation of states 9, 10 and 18, and of kind 13 */
    /* 0x14C */ void *field_0x14C; /* of state 16 */
    u8 unknown_0x150[4];
    /* 0x154 */ void *pasegEdge; /* of state 17, on an edge */
    /* 0x158 */ void *field_0x158; /* of kind 14, outside states 2 and 3 */
    /* 0x15C */ void *field_0x15C; /* of kind 14, in states 2 and 3 */
    u8 unknown_0x160[0x164 - 0x160];
    /* 0x164 */ f32 field_0x164; /* InitJmp sets 1.0 */
    /* 0x168 */ f32 field_0x168; /* SetJmpState, kind 9: the character's field_0x260 before it changes the gravity ratio */
    /* 0x16C */ s32 field_0x16C;
    /* 0x170 */ struct TN *field_0x170; /* bevy_player_p18_gadget_glide_steer moves the player from the tunnel at field_0x16C into this one while he falls */
    /* 0x174 */ s32 field_0x174; /* SetJmpState, kind 9, sets 1 */
    /* 0x178 */ void *pasegGlideStart; /* SetJmpBodyState: the animation of state 19 */
    /* 0x17C */ f32 uIdle;    /* 0x17C to 0x1AC: the weights of pasegblGlide (state 20): at rest, left, right, forward and back */
    u8 unknown_0x180[8];
    /* 0x188 */ f32 uLeft;
    u8 unknown_0x18C[8];
    /* 0x194 */ f32 uRight;
    u8 unknown_0x198[8];
    /* 0x1A0 */ f32 uForward;
    u8 unknown_0x1A4[8];
    /* 0x1AC */ f32 uBack;
    u8 unknown_0x1B0[8];
    /* 0x1B8 */ void *pasegblGlide; /* the blended animation of state 20 */
    /* 0x1BC */ struct TN *ptnGlide; /* the tunnel states 19 and 20 put the player in */
    /* 0x1C0 */ f32 dxGlide;  /* bevy_player_p18_gadget_glide_force, state 20: the local x speed to smooth toward */
    /* 0x1C4 */ f32 dzGlide;  /* the same for z */
    /* 0x1C8 */ void *pasegState22; /* SetJmpBodyState: the animation of state 22 */
    u8 unknown_0x1CC[0x1D0 - 0x1CC];
    /* 0x1D0 */ LANDING landing;
    u8 unknown_0x1DC[0x1F0 - 0x1DC];
    /* 0x1F0 */ ACTVAL *pactval;
};
#endif
