/* SPDX-License-Identifier: GPL-3.0-or-later */
/* BENTLEY, the player as Bentley: class 55 of retail's class table, 0x1880 bytes, derived from JT (include/jt.h). Its vtable
   (0x2CB230) holds InitBentley (7), PostBentleyLoad (15), HandleBentleyMessage (5), AdjustBentleyNewXp (55),
   FInvulnerableBentley (76), NBentleyActionCategory (85), SetBentleyMode (88), UseBentleyGadget (100) and others of its own.
   The name follows those functions. A field here is read or set by one of those methods (slot given) or by two other readers
   that agree. C++ only. */
#ifndef SLY2_BENTLEY_H
#define SLY2_BENTLEY_H
#include "jt.h"
#include "lookrig.h"

struct ASEG;
struct LO;
struct ACT;
struct LAUNCH;

/* One of the eight 0x20-byte entries of a plain blend: BuildPlainBlend (0x1A0300) walks eight, reads paseg and stores vel (the
   change of position over the segment's length), then passes the entries to EnsureAsegBlendDynamic with stride 0x20 and count 8.
   LoadBentleyFromBrx fills paseg (D_002BC390). */
struct BLENDENTRY {
    u8 unknown_0x0[0x4];
    /* 0x04 */ struct ASEG *paseg;
    u8 unknown_0x8[0x8];
    /* 0x10 */ QW vel;
};

/* One of Bentley's six gadget entries: InitBentley sets each gadget, UseBentleyGadget leases a clone from the pool. */
struct BENTLEYSLOT {
    /* 0x0 */ s32 gadget;
    /* 0x4 */ void *ppool;
    /* 0x8 */ struct LO *plo;
};

struct BENTLEY : JT {
    void *PvBlendState1() { return (char *)this + 0x1320; } /* the run blend InitBentley starts for state 1 (func_0020B840, 0x73): SetBentleyState resets its footsteps (ResetRunBlendFootsteps) */
    void *PvBlendState7() { return (char *)this + 0x1600; } /* the same for state 7 */
    void *PvLookRig() { return &lookrig; } /* UpdateBentleyAim, HandleBentleyMessage and SetBentleyAimState pass its address */
    /* The run blend for state 1 InitBentley starts at 0x1320 (func_0020B840, PostStepLoadRun): its fields flat, as jt.h does for
       JT's parts, until the run blend has a type of its own */
    u8 unknown_0x1320[0x4];
    /* 0x1324 */ struct ASEG *pasegRunState1; /* SetBentleyState (Bentley's own function) applies it in state 1 and reads its length */
    u8 unknown_0x1328[0xC];
    /* 0x1334 */ struct ASEG *pasegRunState1First; /* LoadBentleyFromBrx (14) through SetSoProperties and D_002BC390 (key 0x1A0); the
                                                      same slot of the other run blend as pasegRunState7First */
    u8 unknown_0x1338[0x3C];
    /* 0x1374 */ struct ASEG *pasegRunState1Second; /* LoadBentleyFromBrx (key 0x19E); SetBentleyState applies it in state 14, at 1.5 times
                                                       the speed, when pasegState14 is 0 (two readers) */
    u8 unknown_0x1378[0x58];
    /* 0x13D0 */ s32 state; /* the state: InitBentley (7) sets -1; AdjustBentleyNewXp (55), FInvulnerableBentley (76), NBentleyActionCategory (85), func_00135D80 (90), func_00135FF0 (94), func_00135E40 (98) */
    /* 0x13D4 */ f32 tState; /* when the state was set: UpdateBentleyActive (from UpdateBentley, slot 16) */
    u8 unknown_0x13D8[0x8];
    /* 0x13E0 */ BLENDENTRY aentryBlendA[8]; /* PostBentleyLoad (15) passes it to BuildPlainBlend; LoadBentleyFromBrx fills each paseg
                                                (keys 0x1BC to 0x1C3); UpdateBentley (16) reads the velocity of entry 1 */
    /* 0x14E0 */ struct ASEG *pasegBlendA; /* PostBentleyLoad: BuildPlainBlend's blended segment for aentryBlendA; SetBentleyState
                                              applies it in state 5 (two readers) */
    /* 0x14E4 */ struct ASEG *pasegGadget0; /* LoadBentleyFromBrx (key 0x20A); SetBentleyGadgetAnim applies it for gadget state 0 */
    /* 0x14E8 */ struct ASEG *pasegGadget2; /* LoadBentleyFromBrx (key 0x20B); SetBentleyGadgetAnim applies it for gadget state 2, or
                                               the segment of aentryBlendB[7] when it is 0 */
    u8 unknown_0x14EC[0x4];
    /* 0x14F0 */ BLENDENTRY aentryBlendB[8]; /* PostBentleyLoad passes it to BuildPlainBlend; LoadBentleyFromBrx fills each paseg (keys
                                                0x20C to 0x213); UpdateBentley reads the velocity of entry 1 */
    /* 0x15F0 */ struct ASEG *pasegBlendB; /* PostBentleyLoad: BuildPlainBlend's blended segment for aentryBlendB; SetBentleyGadgetAnim
                                              applies it for gadget state 1 (two readers) */
    u8 unknown_0x15F4[0xC];
    /* The run blend for state 7 at 0x1600, laid out as the one at 0x1320 */
    u8 unknown_0x1600[0x4];
    /* 0x1604 */ struct ASEG *pasegRunState7; /* SetBentleyState applies it in state 7 and reads its length */
    u8 unknown_0x1608[0xC];
    /* 0x1614 */ struct ASEG *pasegRunState7First; /* LoadBentleyFromBrx (key 0x1E9) */
    u8 unknown_0x1618[0x3C];
    /* 0x1654 */ struct ASEG *pasegRunState7Second; /* LoadBentleyFromBrx (key 0x1E8) */
    u8 unknown_0x1658[0x58];
    /* 0x16B0 */ s32 field_0x16B0; /* InitBentley sets -1 */
    /* 0x16B4 */ BENTLEYSLOT *pslotActive; /* UseBentleyGadget (100) sets it; HandleBentleyMessage (5) */
    /* 0x16B8 */ void *field_0x16B8; /* LoadBentleyFromBrx (key 0x215, flags 0x320) */
    /* 0x16BC */ s32 aimState; /* the aim state: InitBentley (7) sets -1; UpdateBentleyAim, SetBentleyAimState (bentleyview.h) */
    /* 0x16C0 */ f32 tAim; /* SetBentleyAimState (Bentley's own function, bentleyview.h) stores the clock time when aimState changes */
    /* 0x16C4 */ void *field_0x16C4; /* LoadBentleyFromBrx (key 0x22E) */
    /* 0x16C8 */ void *field_0x16C8; /* LoadBentleyFromBrx (key 0x22F) */
    /* 0x16CC */ s32 field_0x16CC; /* HandleBentleyMessage (5) compares the sender of message 9 with it before ThrowBentleyBomb (a method of the class: one reader) */
    /* 0x16D0 */ struct LO *ploExplosion; /* LoadBentleyFromBrx (key 0xFC); SetBentleyState adds, explodes and removes it when leaving
                                             state 2 (two readers) */
    /* 0x16D4 */ struct LO *ploExplosionAttach; /* LoadBentleyFromBrx (key 0xFD); SetBentleyState uses it instead of ploExplosion when
                                                   leaving state 2 for state 3 with attach kind 3 or 4 (two readers) */
    /* 0x16D8 */ s32 field_0x16D8; /* ThrowBentleyBomb: the pool selector, 0 or 1 (Bentley's own function: one reader) */
    /* 0x16DC */ s32 field_0x16DC; /* ThrowBentleyBomb: pool for selector 0; LoadBentleyFromBrx (key 0x247, flags 0x100) */
    /* 0x16E0 */ s32 field_0x16E0; /* ThrowBentleyBomb: pool for selector 1; LoadBentleyFromBrx (key 0x248, flags 0x100) */
    /* 0x16E4 */ struct LAUNCH *field_0x16E4; /* ThrowBentleyBomb: the launcher whose target it sets; LoadBentleyFromBrx (key 0x249) */
    u8 unknown_0x16E8[0x8];
    /* 0x16F0 */ QW posTarget; /* the bomb target: CalcBentleyBombTarget and ThrowBentleyBomb (two readers) */
    /* 0x1700 */ f32 field_0x1700; /* ThrowBentleyBomb sets it from a constant (Bentley's own function: one reader) */
    u8 unknown_0x1704[0xC];
    /* 0x1710 */ LOOKRIG lookrig; /* the look rig (lookrig.h): PostBentleyLoad passes it to InitLookRig; UpdateBentleyAim reads its state;
                                     LoadBentleyFromBrx fills words of its entries and its palo (keys 0x230 to 0x23B, 0x244); its
                                     quadword makes it 0xF0 bytes, up to field_0x1800 */
    /* 0x1800 */ s32 field_0x1800; /* InitBentley sets -1 */
    /* 0x1804 */ f32 tField1800; /* func_00136530 (Bentley's own function) stores the clock time when field_0x1800 changes */
    /* 0x1808 */ struct ASEG *apasegField1800[2]; /* LoadBentleyFromBrx (keys 0x1DF, 0x1E0); func_00136530 applies the one field_0x1800
                                                     indexes (two readers) */
    /* 0x1810 */ struct ACT *pactLinear; /* func_00136530 starts it on pxfLinear for field_0x1800 0 and retracts it when that ends */
    /* 0x1814 */ struct ACT *pactAngular; /* the same on pxfAngular */
    /* 0x1818 */ s32 field_0x1818; /* FBentleyCanUseGadget (99) tests it and field_0x181C, which GCC merges into one doubleword load */
    /* 0x181C */ s32 field_0x181C; /* SetBentleyState (state 0 picks its animation by it), UpdateBentleyAim (two readers agree) */
    /* 0x1820 */ struct ASEG *pasegState0; /* LoadBentleyFromBrx (key 0x137); SetBentleyState applies it in state 0 when field_0x181C
                                              is set (two readers) */
    /* 0x1824 */ BENTLEYSLOT aslot[6]; /* InitBentley sets each gadget; HandleBentleyMessage (5) walks them */
    /* 0x186C */ struct LO *ploGadget; /* HandleBentleyMessage (5) leases it */
    /* 0x1870 */ s32 field_0x1870; /* InitBentley sets 5 */
    /* 0x1874 */ s32 field_0x1874; /* UseBentleyGadget (100) */
    /* 0x1878 */ struct ASEG *pasegState14; /* LoadBentleyFromBrx (key 0x24C); SetBentleyState applies it in state 14 (two readers) */
    u8 unknown_0x187C[0x4];
};

#if defined(__mips__)
SLY2_SIZE_CHECK(BENTLEYSLOT, 0xC);
SLY2_SIZE_CHECK(BLENDENTRY, 0x20);
SLY2_SIZE_CHECK(LOOKRIG, 0xF0);
SLY2_SIZE_CHECK(BENTLEY, 0x1880);
SLY2_OFFSET_CHECK(BENTLEY, state, 0x13D0);
SLY2_OFFSET_CHECK(BENTLEY, tState, 0x13D4);
SLY2_OFFSET_CHECK(BENTLEY, field_0x16B0, 0x16B0);
SLY2_OFFSET_CHECK(BENTLEY, pslotActive, 0x16B4);
SLY2_OFFSET_CHECK(BENTLEY, aimState, 0x16BC);
SLY2_OFFSET_CHECK(BENTLEY, field_0x16CC, 0x16CC);
SLY2_OFFSET_CHECK(BENTLEY, pasegRunState1, 0x1324);
SLY2_OFFSET_CHECK(BENTLEY, pasegRunState1Second, 0x1374);
SLY2_OFFSET_CHECK(BENTLEY, aentryBlendA, 0x13E0);
SLY2_OFFSET_CHECK(BENTLEY, pasegBlendA, 0x14E0);
SLY2_OFFSET_CHECK(BENTLEY, aentryBlendB, 0x14F0);
SLY2_OFFSET_CHECK(BENTLEY, pasegBlendB, 0x15F0);
SLY2_OFFSET_CHECK(BENTLEY, pasegRunState7, 0x1604);
SLY2_OFFSET_CHECK(BENTLEY, pasegRunState7Second, 0x1654);
SLY2_OFFSET_CHECK(BENTLEY, tAim, 0x16C0);
SLY2_OFFSET_CHECK(BENTLEY, ploExplosion, 0x16D0);
SLY2_OFFSET_CHECK(BENTLEY, posTarget, 0x16F0);
SLY2_OFFSET_CHECK(BENTLEY, lookrig, 0x1710);
SLY2_OFFSET_CHECK(BENTLEY, field_0x1800, 0x1800);
SLY2_OFFSET_CHECK(BENTLEY, apasegField1800, 0x1808);
SLY2_OFFSET_CHECK(BENTLEY, pactAngular, 0x1814);
SLY2_OFFSET_CHECK(BENTLEY, field_0x181C, 0x181C);
SLY2_OFFSET_CHECK(BENTLEY, pasegState0, 0x1820);
SLY2_OFFSET_CHECK(BENTLEY, aslot, 0x1824);
SLY2_OFFSET_CHECK(BENTLEY, ploGadget, 0x186C);
SLY2_OFFSET_CHECK(BENTLEY, field_0x1870, 0x1870);
SLY2_OFFSET_CHECK(BENTLEY, field_0x1874, 0x1874);
SLY2_OFFSET_CHECK(BENTLEY, pasegState14, 0x1878);
#endif
#endif
