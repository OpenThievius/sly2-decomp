/* SPDX-License-Identifier: GPL-3.0-or-later */
/* SLY, the player as Sly: class 53 of retail's class table, 0x2060 bytes, derived from JT (include/jt.h); NewSly is its factory and
   its vtable (0x2D2E98) holds InitSly (7), LoadSlyFromBrx (14), UpdateJtBounds (49), SetSlyHide (87), UseSlyGadget (100) and
   others of its own. The name follows those functions. A field here is read or set by one of those methods (slot given). C++ only. */
#ifndef SLY2_SLY_H
#define SLY2_SLY_H
#include "jt.h"

#define CID_SLY 0x35 /* SLY's class in the class table */

struct PART;
struct XF;
struct ACTADJ;
struct SM;
struct SMA;
/* the object AddJtHangBodyReaction pushes its reaction into: +4 is the body it passes to AddSoAcceleration */
struct HANGBODY {
    u8 unknown_0x0[0x4];
    /* 0x4 */ struct SO *pso;
};
struct TARGET;
struct ASEG;
struct ASEGBL;
struct ASEGA;
struct ALO;

/* a sweep's blend and its blended segment: ChooseJtSweepTarget sets the blend and reblends the segment */
struct BL {
    f32 aw[6];
};
struct SWEEP {
    BL bl;
    struct ASEGBL *pasegbl;
};

/* SLY::jtcs values of the cane swings: 0xC to 0x17, in pairs */
#define JTCS_CANE_SWING_FIRST 0xC
#define JTCS_CANE_ALTERNATE 0x16 /* the alternate swing's pair */

struct SLY : JT {
    /* The parts InitSly starts in place (their layouts are local to the part's own functions): InitSly passes each its own address,
       AdjustSlyNewXp passes the one at 0x1FF0 on (func_001374E0) */
    void *PvPart1320() { return (char *)this + 0x1320; }
    void *PvPart1C30() { return (char *)this + 0x1C30; }
    void *PvPart1FF0() { return (char *)this + 0x1FF0; }
    u8 unknown_0x1320[0x4];
    /* 0x1324 */ struct ASEG *field_0x1324;  /* SetJtState (state 1) */
    u8 unknown_0x1328[0xA8];
    /* 0x13D0 */ u8 blendA[0x100]; /* PostSlyLoad (15): BuildPlainBlend's second argument, with the word at 0x14D0; bevy_player_input_from_pad_cm passes
                                      both to SetJtGoalVelocityFromStick */
    /* 0x14D0 */ void *field_0x14D0; /* bevy_player_input_from_pad_cm */
    /* 0x14D4 */ struct ASEG *apasegHide[2]; /* SetJtJtcs (states 10, 11) */
    u8 unknown_0x14DC[0x38];
    /* 0x1514 */ s32 field_0x1514;            /* SetJtState clears it on entering state 0 */
    u8 unknown_0x1518[0x8];
    /* 0x1520 */ u8 xmgLeft[0x100];  /* an XMG (xmg.h) each, then words with no reader: bevy_player_p5_states_18bce0, UpdateJtStand */
    /* 0x1620 */ u8 xmgRight[0x100];
    /* 0x1720 */ void *apasegJts[0x2C]; /* BindJtStepAseg (slot 90) binds the entry jts indexes, entry 0 when it is empty; the count is the room
                                           left before the carry state InitSly starts at 0x17D0, not a measured one */
    /* 0x17D0 */ u8 carry[0x30]; /* the carry state: Carry_SetState */
    /* 0x1800 */ struct ASEG *pasegCarry; /* SetJtJtcs (state 0) */
    /* 0x1804 */ struct PART *field_0x1804; /* PostSlyLoad (15) copies apartHide[1] here, just before starting the carry state */
    u8 unknown_0x1808[0x4C];
    /* 0x1854 */ struct LO *field_0x1854; /* StartAttach (case 6 stores its target); guess, one reader */
    /* 0x1858 */ f32 sTarget; /* the arc length that goes with the pipe or hang target at 0x1854: bevy_player_p5_states_18bce0 */
    u8 unknown_0x185C[0x24];
    /* 0x1880 */ s32 cbounds; /* UpdateJtBounds (slot 49) */
    u8 unknown_0x1884[0xC];
    /* 0x1890 */ QW abounds[3]; /* UpdateJtBounds extends the bounds by each of the first cbounds; at most 3, ptarget follows */
    /* 0x18C0 */ struct TARGET *ptarget; /* the cane's target: FFaceSlyAimTarget (slot 92) faces it, ChooseJtSweepTarget sets it */
    /* 0x18C4 */ struct LO *ploJtcs; /* the object of the jtcs state (was pjtcsinfo; c8 settled it from its readers): an LO, GetJtHangHeading
                                       calls its PmatWorld (LO slot 31), GetSlyFollowPos its PosLoWorld, HandleSlyMessage compares it with a
                                       message's sender, AddSafePointOnMember reads its member at 0x100, UpdateJmpBodyState stores the jump's
                                       JMPASEGA (jmp.h: an LO) here; SetJtJtcs (not landed) reads a word at its 0x130 */
    /* 0x18C8 */ s32 jts; /* the state: NSlyActionCategory (85), FAllowBinocSly (94), BindJtStepAseg (90), JT_FInvulnerable (76), GetSlyCpdefi (50) */
    /* 0x18CC */ f32 tJts; /* UpdateJtStateTransitions: when the state was entered */
    /* 0x18D0 */ s32 field_0x18D0; /* bevy_player_input_from_pad_cm */
    /* 0x18D4 */ f32 field_0x18D4; /* AdjustSlyNewXp (slot 55) compares the clock with it in state 5 */
    /* 0x18D8 */ s32 jtcs; /* SetJtJtcs */
    /* 0x18DC */ f32 tJtcs; /* SetJtJtcs */
    /* 0x18E0 */ struct ASEGA *pasegaJtcs; /* SetJtJtcs: ApplyAsegToHandle's handle */
    /* 0x18E4 */ s32 field_0x18E4;
    /* 0x18E8 */ s32 field_0x18E8; /* reader: UpdateJtCaneInput (a Sly method) tests it in the cane's charge state */
    /* 0x18EC */ s32 field_0x18EC;
    /* 0x18F0 */ s32 field_0x18F0; /* UpdateJmpBodyState (state 21, after testing class 0x35) saves it around SetJmpState and restores it;
                                      StartNextSeqnodeRecord (AddJsgContext_file) sets it from a record argument after the class 0x35 test (two readers) */
    /* 0x18F4 */ f32 tHangStick;   /* UpdateJtActiveHang: when the stick last pointed along or against the heading; SetJtState sets the clock */
    /* 0x18F8 */ s32 jthsStick;    /* UpdateJtActiveHang: the hang state the held stick already caused (0 or 2), or -1; SetJtState sets -1 */
    /* 0x18FC */ s32 fHangReverse; /* UpdateJtActiveHang: the player hangs facing the other way */
    /* 0x1900 */ struct HANGBODY *phangbody; /* AddJtHangBodyReaction (slot 105) */
    u8 unknown_0x1904[0xC];
    /* 0x1910 */ QW field_0x1910; /* PresetJtAccelHang passes it to AddSoAcceleration while the hang state runs */
    u8 unknown_0x1920[0x10];
    /* 0x1930 */ QW accelHang;               /* AddJtHangBodyReaction: AddSoAcceleration's vector */
    /* 0x1940 */ QW accelAngularHang;        /* AddJtHangBodyReaction: AddSoAngularAcceleration's vector */
    /* 0x1950 */ struct SM *field_0x1950;     /* SetJtState (substate 3) */
    u8 unknown_0x1954[0xC];
    /* 0x1960 */ QW posHangOffset; /* UpdateJtHangPose smooths this toward zero */
    /* 0x1970 */ f32 awSwing[9]; /* PostSlyLoad passes it to PostJtLoadSwing, which blends 3 segments on it (EnsureAsegBlendDynamic; 3 weights
                                    a segment, as in BL and at 0x1F60 and 0x2014) */
    /* 0x1994 */ struct ASEGBL *pasegblSwing; /* PostJtLoadSwing stores the blended segment here (PostSlyLoad passes its address) */
    /* 0x1998 */ f32 uSwingForward; /* UpdateJtActiveHang: smoothed share of the forward swing in the blend */
    /* 0x199C */ f32 uSwing;        /* UpdateJtActiveHang: smoothed share of either swing in the blend */
    /* 0x19A0 */ struct PART *apartHide[3]; /* SetSlyHide (87) */
    /* 0x19AC */ f32 rBounds; /* UpdateJtBounds */
    /* 0x19B0 */ f32 tJtcsNext; /* SetJtJtcs */
    u8 unknown_0x19B4[0xC];
    /* 0x19C0 to 0x19E0: transforms PostSlyLoad (15) finds in Sly's own XF pool with PxfFindSo (its pool walks 0x100-byte XFs and
       matches the oid at 0x9C and the kind at 0x94: oid and kind given) */
    /* 0x19C0 */ struct XF *pxfCane; /* oid 0xC, kind 6 (was paloCane: PxfFindSo returns an XF); SetJtJtcs reads its world position
                                        (0x70), PostSlyLoad passes it to CreateXfActadj and CreateXfAct1 */
    /* 0x19C4 */ struct XF *field_0x19C4; /* oid 0xC, kind 1: PostSlyLoad builds alookat[2] on it */
    /* 0x19C8 */ struct XF *field_0x19C8; /* oid 0xD, kind 1: PostSlyLoad builds alookat[1] on it */
    /* 0x19CC */ struct XF *field_0x19CC; /* oid 0x1D, kind 6: PostSlyLoad */
    /* 0x19D0 */ struct XF *field_0x19D0; /* oid 0x1C, kind 6: PostSlyLoad */
    /* 0x19D4 */ struct XF *field_0x19D4; /* oid 0x12, kind 1: PostSlyLoad builds alookat[4] on it; UpdateJtStand passes it to RebuildJtXmg
                                             with alookat[4] (two readers) */
    /* 0x19D8 */ struct XF *field_0x19D8; /* oid 0x13, kind 1: PostSlyLoad builds alookat[3] on it; UpdateJtStand, with alookat[3] */
    /* 0x19DC */ struct XF *field_0x19DC; /* oid 0x19, kind 6: PostSlyLoad; UpdateJtStand passes it to RebuildJtXmg with 0x19D4 */
    /* 0x19E0 */ struct XF *field_0x19E0; /* oid 0x18, kind 6: PostSlyLoad; UpdateJtStand passes it to RebuildJtXmg with 0x19D8 */
    /* 0x19E4 */ struct ACTADJ *alookat[5]; /* PostSlyLoad sets each from CreateXfActadj; SetJtLookats adds or removes each by bits 0 to 4
                                               of its mask; UpdateJtStand passes [3] and [4] to RebuildJtXmg and FMatchJtXmg as ACTADJs */
    /* 0x19F8 */ struct ACTADJ *plookatBit6; /* PostSlyLoad (CreateXfActadj on pxfCane); SetJtLookats, bit 6 */
    /* 0x19FC */ struct ACTADJ *plookatBit5; /* PostSlyLoad (CreateXfActadj on apartHide[0]'s word 0x58); SetJtLookats, bit 5 */
    /* 0x1A00 */ void *field_0x1A00; /* PostSlyLoad stores CreateXfAct1's act on pxfCane and removes it from the transform (RemoveXfAct);
                                        UpdateJtHangPose passes it to SetAct1Target */
    /* 0x1A04 */ SWEEP asweep[4]; /* SetJtJtcs (states 4 to 7) */
    /* 0x1A74 */ struct ASEG *pasegJtcs8;
    /* 0x1A78 */ struct ASEG *pasegJtcs9;
    /* 0x1A7C */ struct ASEG *field_0x1A7C;   /* SetJtState (state 9) */
    /* 0x1A80 */ struct ASEG *field_0x1A80;   /* SetJtState (state 13) */
    /* 0x1A84 */ struct ASEG *pasegThrow; /* PresetSlyAccel (slot 70) and UpdateJtStateTransitions, state 14: TFindAsegLabel looks for label 0x16D in it */
    /* 0x1A88 */ void *field_0x1A88; /* SetJtJtcs: HideSoGeom */
    u8 unknown_0x1A8C[0x4];
    /* 0x1A90 */ s32 field_0x1A90;            /* SetJtState passes it to ShowSoGeom on leaving state 9 */
    u8 unknown_0x1A94[0x10];
    /* 0x1AA4 */ f32 field_0x1AA4; /* GetSlyCpdefi (50) */
    /* 0x1AA8 */ struct LO *field_0x1AA8;     /* SetJtState: sent an empty message as the jump state is left */
    /* 0x1AAC */ struct LO *field_0x1AAC;     /* the same, while attachKind is 3 or 4 */
    u8 unknown_0x1AB0[0x10];
    /* 0x1AC0 */ u8 blendB[0x100]; /* PostSlyLoad: BuildPlainBlend's second argument, with the word at 0x1BC0; bevy_player_input_from_pad_cm
                                      passes both to SetJtGoalVelocityFromStick */
    /* 0x1BC0 */ void *field_0x1BC0; /* bevy_player_input_from_pad_cm */
    /* 0x1BC4 */ struct SM *field_0x1BC4;     /* SetJtState (substate 4) */
    /* 0x1BC8 */ struct ASEG *pasegLook; /* CaptureJtLookPose finds label 0x167 in it and samples it there; SetJtState applies it */
    /* 0x1BCC */ sptr field_0x1BCC; /* HandleSlyMessage (Sly slot 5): the object SpewGuardQueuedPrize found, stored before func_001424E0 starts the attachment */
    u8 unknown_0x1BD0[0x4];
    /* 0x1BD4 */ s32 field_0x1BD4; /* HandleSlyMessage: tested with field_0x10DC before the search */
    /* 0x1BD8 */ f32 tLookLabel; /* UpdateJtFocusLook: the local time of the look animation's label */
    /* 0x1BDC */ f32 tLook;      /* UpdateJtFocusLook: the last time the look was in reach; the offsets fade from it */
    /* 0x1BE0 */ QW posLookPart; /* CaptureJtLookPose: where the animation has apartHide[1] at its label, in his own frame */
    /* 0x1BF0 */ QW posLookReach; /* UpdateJtFocusLook */
    /* 0x1C00 */ QW posLookCane;  /* UpdateJtFocusLook */
    /* 0x1C10 */ QW eulLookCane;  /* UpdateJtFocusLook */
    /* 0x1C20 */ QW posLookLocal; /* UpdateJtFocusLook */
    /* 0x1C30 */ u8 runC[0x4];    /* PvPart1C30: SetAttachSubstate passes it to ResetRunBlendFootsteps */
    /* 0x1C34 */ struct ASEG *pasegRunC; /* SetAttachSubstate (attach kind 2, substate 4) */
    u8 unknown_0x1C38[0xA8];
    /* 0x1CE0 */ struct ASEG *apasegJtcs[15]; /* SetJtJtcs (states 12 to 21 from 0, 22 and 23 at 13 and 14) */
    /* 0x1D1C */ void *field_0x1D1C; /* bevy_player_input_from_pad_cm */
    /* 0x1D20 */ struct ALO *field_0x1D20; /* PostSlyLoad: PsmaApplySm's root object */
    /* 0x1D24 */ struct SM *field_0x1D24;  /* PostSlyLoad: PsmaApplySm's state machine, when set */
    /* 0x1D28 */ struct SMA *field_0x1D28; /* PostSlyLoad stores PsmaApplySm's result; SetJmpBodyState tests it and passes it to SetSmaGoal
                                              (two readers) */
    /* 0x1D2C */ s32 field_0x1D2C; /* bevy_player_input_from_pad_cm */
    /* 0x1D30 */ s32 field_0x1D30; /* bevy_player_p13_18df50 sets it; func_00188F20, func_0018A8C8, func_0018D760 and func_0018C250 read it
                                      (slyview.h) */
    /* 0x1D34 */ struct ASEG *field_0x1D34;   /* SetJtState (state 17) */
    u8 unknown_0x1D38[0x8];
    /* 0x1D40 */ s32 field_0x1D40; /* UpdateJtBinocInput: at 7 fewer buttons leave the binoculars */
    u8 unknown_0x1D44[0xCC];
    /* 0x1E10 */ u8 blendC[0x100]; /* PostSlyLoad: BuildPlainBlend's second argument, with the word at 0x1F10 */
    /* 0x1F10 */ void *field_0x1F10; /* PostSlyLoad: BuildPlainBlend's third argument with blendC (as field_0x14D0 with blendA,
                                        field_0x1BC0 with blendB); UpdateJtSurfaceWalk reads a word at its 0x78 */
    /* 0x1F14 */ struct SM *field_0x1F14;     /* SetJtState (substate 10) */
    /* 0x1F18 */ struct LO *field_0x1F18; /* InsertTargetCandidate excludes this player target */
    /* 0x1F1C */ s32 ifaceSurface; /* the face of the surface he walks on: SetJtState, UpdateJtSurfaceWalk */
    u8 unknown_0x1F20[0x10];
    /* 0x1F30 */ VECTOR aposSurfaceCheck[3]; /* UpdateJtSurfaceWalk: three points in his own frame put onto the surface */
    /* 0x1F60 */ f32 field_0x1F60[12]; /* PostSlyLoad: EnsureAsegBlendDynamic's blend for 4 segments (3 weights a segment) */
    /* 0x1F90 */ struct ASEGBL *field_0x1F90; /* PostSlyLoad: EnsureAsegBlendDynamic's blended segment for the blend at 0x1F60;
                                                 UpdateJtRide reblends it (ReblendAsegbl) */
    /* 0x1F94 */ f32 uRide;   /* UpdateJtRide: the stick's side in the ride's space, -1 to 1; UpdateJtStateTransitions aims the launch by it */
    /* 0x1F98 */ f32 uLaunch; /* UpdateJtRide: how far the stick is pushed; UpdateJtStateTransitions scales the launch velocity by it */
    u8 unknown_0x1F9C[0x4];
    /* 0x1FA0 */ QW rideOffset; /* SetJtRideOffset (slyview.h) */
    union {
        /* 0x1FB0 */ GADGETSLOT aslotSly[4]; /* the four gadget slots (0xC bytes each, JT::aslot's layout): func_0018D6F8 maps gadgets 0x1A, 0x25, 0x26 and 0x29 to them; HandleSlyMessage (Sly slot 5) reads each slot's plo and passes the slot to SetGadgetSlotLo */
        struct {
            /* 0x1FB0 */ s32 field_0x1FB0; /* InitSly (slot 7) sets 0x1A; four records of 0xC bytes follow, their first word set by it */
            u8 unknown_0x1FB4[0x8];
            /* 0x1FBC */ s32 field_0x1FBC; /* InitSly sets 0x25 */
            u8 unknown_0x1FC0[0x8];
            /* 0x1FC8 */ s32 field_0x1FC8; /* InitSly sets 0x26 */
            u8 unknown_0x1FCC[0x8];
            /* 0x1FD4 */ s32 field_0x1FD4; /* InitSly sets 0x29 */
            u8 unknown_0x1FD8[0x8];
        };
    };
    /* 0x1FE0 */ struct ASEG *field_0x1FE0; /* UseSlyGadget (100) */
    /* 0x1FE4 */ struct ASEG *field_0x1FE4; /* UseSlyGadget (100) */
    /* 0x1FE8 */ struct ASEG *field_0x1FE8;   /* SetJtState (substate 9) */
    u8 unknown_0x1FEC[0x24];
    /* 0x2010 */ void *field_0x2010; /* a clone pool: HandleJtMessage leases from it for gadget 23, FJtAllowsGadget asks FCanLease */
    /* 0x2014 */ f32 field_0x2014; /* bevy_player_input_from_pad_cm */
    u8 unknown_0x2018[0x8];
    /* 0x2020 */ f32 field_0x2020; /* bevy_player_input_from_pad_cm */
    u8 unknown_0x2024[0x8];
    /* 0x202C */ f32 field_0x202C; /* bevy_player_input_from_pad_cm */
    u8 unknown_0x2030[0x8];
    /* 0x2038 */ void *field_0x2038; /* bevy_player_input_from_pad_cm */
    u8 unknown_0x203C[0x8];
    /* 0x2044 */ void *pemitter; /* UseSlyGadget (100): VirtualRefPtr_Assign takes its address, with the emitter of a time gadget */
    /* 0x2048 */ void *field_0x2048; /* ConstructSly clears it with pemitter; SetAttachSubstate assigns it a new emitter
                                        (VirtualRefPtr_Assign) and clears it the same way */
    /* 0x204C */ s32 field_0x204C; /* UseSlyGadget (100) */
    /* 0x2050 */ struct ASEG *field_0x2050;   /* SetJtState (state 16) */
    u8 unknown_0x2054[0xC];
};

#if defined(__mips__)
SLY2_SIZE_CHECK(SLY, 0x2060);
SLY2_OFFSET_CHECK(SLY, cbounds, 0x1880);
SLY2_OFFSET_CHECK(SLY, abounds, 0x1890);
SLY2_OFFSET_CHECK(SLY, apasegJts, 0x1720);
SLY2_OFFSET_CHECK(SLY, ptarget, 0x18C0);
SLY2_OFFSET_CHECK(SLY, jts, 0x18C8);
SLY2_OFFSET_CHECK(SLY, apartHide, 0x19A0);
SLY2_OFFSET_CHECK(SLY, rBounds, 0x19AC);
SLY2_OFFSET_CHECK(SLY, phangbody, 0x1900);
SLY2_OFFSET_CHECK(SLY, accelHang, 0x1930);
SLY2_OFFSET_CHECK(SLY, accelAngularHang, 0x1940);
SLY2_OFFSET_CHECK(SLY, field_0x1AA4, 0x1AA4);
SLY2_OFFSET_CHECK(SLY, field_0x1FE0, 0x1FE0);
SLY2_OFFSET_CHECK(SLY, field_0x1FE4, 0x1FE4);
SLY2_OFFSET_CHECK(SLY, field_0x2010, 0x2010);
SLY2_OFFSET_CHECK(SLY, field_0x204C, 0x204C);
SLY2_OFFSET_CHECK(SLY, pemitter, 0x2044);
SLY2_OFFSET_CHECK(SLY, field_0x14D0, 0x14D0);
SLY2_OFFSET_CHECK(SLY, field_0x18D0, 0x18D0);
SLY2_OFFSET_CHECK(SLY, field_0x1BC0, 0x1BC0);
SLY2_OFFSET_CHECK(SLY, tJts, 0x18CC);
SLY2_OFFSET_CHECK(SLY, pasegThrow, 0x1A84);
SLY2_OFFSET_CHECK(SLY, tLookLabel, 0x1BD8);
SLY2_OFFSET_CHECK(SLY, posLookReach, 0x1BF0);
SLY2_OFFSET_CHECK(SLY, pasegRunC, 0x1C34);
SLY2_OFFSET_CHECK(SLY, uRide, 0x1F94);
SLY2_OFFSET_CHECK(SLY, field_0x1D1C, 0x1D1C);
SLY2_OFFSET_CHECK(SLY, field_0x1D2C, 0x1D2C);
SLY2_OFFSET_CHECK(SLY, field_0x2014, 0x2014);
SLY2_OFFSET_CHECK(SLY, field_0x2020, 0x2020);
SLY2_OFFSET_CHECK(SLY, field_0x202C, 0x202C);
SLY2_OFFSET_CHECK(SLY, field_0x2038, 0x2038);
SLY2_OFFSET_CHECK(SLY, field_0x18F0, 0x18F0);
SLY2_OFFSET_CHECK(SLY, blendA, 0x13D0);
SLY2_OFFSET_CHECK(SLY, pxfCane, 0x19C0);
SLY2_OFFSET_CHECK(SLY, field_0x19E0, 0x19E0);
SLY2_OFFSET_CHECK(SLY, alookat, 0x19E4);
SLY2_OFFSET_CHECK(SLY, plookatBit5, 0x19FC);
SLY2_OFFSET_CHECK(SLY, field_0x1A00, 0x1A00);
SLY2_OFFSET_CHECK(SLY, asweep, 0x1A04);
SLY2_OFFSET_CHECK(SLY, blendB, 0x1AC0);
SLY2_OFFSET_CHECK(SLY, field_0x1D28, 0x1D28);
SLY2_OFFSET_CHECK(SLY, field_0x1D30, 0x1D30);
SLY2_OFFSET_CHECK(SLY, blendC, 0x1E10);
SLY2_OFFSET_CHECK(SLY, field_0x1F90, 0x1F90);
SLY2_OFFSET_CHECK(SLY, rideOffset, 0x1FA0);
SLY2_OFFSET_CHECK(SLY, aslotSly, 0x1FB0);
SLY2_OFFSET_CHECK(SLY, field_0x2048, 0x2048);
SLY2_OFFSET_CHECK(SLY, field_0x1804, 0x1804);
SLY2_OFFSET_CHECK(SLY, awSwing, 0x1970);
SLY2_OFFSET_CHECK(SLY, pasegblSwing, 0x1994);
SLY2_OFFSET_CHECK(SLY, field_0x1F10, 0x1F10);
SLY2_OFFSET_CHECK(SLY, field_0x1F60, 0x1F60);
#endif

#ifdef __cplusplus
/* Functions that several sources call. */
struct GADGETSLOT;

extern "C" {
int FCheckJtCaneSide(SLY *psly);
void UpdateJtHangPose(SLY *sly);
GADGETSLOT *func_0018D6F8(SLY *psly, int gadget);
}
#endif

#endif
