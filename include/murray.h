/* SPDX-License-Identifier: GPL-3.0-or-later */
/* MURRAY, the player as Murray: class 54 of retail's class table, 0x1B00 bytes, derived from JT (include/jt.h). Its vtable
   (0x2D44C8) holds InitMurray (7), LoadMurrayFromBrx (14), PostMurrayLoad (15), GetMurrayCpdefi (50), PresetMurrayAccel (70),
   FInvulnerableMurray (76), NMurrayIgnoreIntersection (61), NotifyMurrayCarried (87), SetMurrayMode (88), SetMurrayAnimBase (90),
   UseMurrayGadget (100) and others of its own. The name follows those functions. A field here is read or set by one of those
   methods (slot given) or by two other readers that agree. C++ only. */
#ifndef SLY2_MURRAY_H
#define SLY2_MURRAY_H
#include "jt.h"

struct IKLIMB;
struct ASEGA;
struct ASEG;

/* MURRAY::state (JT + 0x13D0) */
enum MURRAYS {
    MURRAYS_Stand = 0,
    MURRAYS_Run = 1,
    MURRAYS_Jump = 2,
    MURRAYS_Flop = 3,
    MURRAYS_Lift = 4,
    MURRAYS_Carry = 5,
    MURRAYS_Mash = 6,
    MURRAYS_ThrowAim = 7,
    MURRAYS_Throw = 8,
    MURRAYS_Attack = 11,
    MURRAYS_Attach = 13,
    MURRAYS_Zap = 14,
    MURRAYS_CarryThrow = 15,
    MURRAYS_Pipe = 20
};

#define CID_MURRAY 0x36 /* MURRAY's class in the class table */

struct MURRAY : JT {
    void *PvCarry() { return (char *)this + 0x1910; } /* Murray's carry part, CarryThrow_Init's second one (JT::PvCarry is the first, at 0x11B0): InitMurray, PostMurrayLoad, GetMurrayCpdefi, HandleMurrayMessage, UpdateMurrayActive and NMurrayIgnoreIntersection pass its address */
    u8 runBlendA[0xB0]; /* reader: InitMurray (7) starts a run blend part here (InitRunBlend); SetMurrayCarryState passes it to ResetRunBlendFootsteps */
    /* 0x13D0 */ s32 state; /* the state: InitMurray (7) sets -1; GetMurrayCpdefi (50), PresetMurrayAccel (70), FInvulnerableMurray (76), NMurrayActionCategory (85), SetMurrayAnimBase (90), FMurrayOnFoot (94), PredictMurrayLead (96) */
    /* 0x13D4 */ f32 tState; /* SetMurrayState stores the clock time when it changes state */
    /* 0x13D8 */ s32 field_0x13D8; /* InitMurray sets -1; NMurrayActionCategory (85) */
    /* 0x13DC */ f32 field_0x13DC; /* UpdateMurrayFlop */
    /* The ASEG pointers below are filled by LoadMurrayFromBrx (14) through SetSoProperties and the list g_asopropertyMurray (an object found by
       its oid, flags 0x300) and applied by SetMurrayState (ApplyAsegToHandle) for the state named: two readers agree */
    /* 0x13E0 */ struct ASEG *pasegState3; /* SetMurrayState, state 3 (key 0x1A1); pasegState3Gadget replaces it when field_0x13E8 is set */
    /* 0x13E4 */ struct XP *field_0x13E4; /* the contacts SetMurrayFlopState hands on and frees; UpdateMurrayFlop tests it */
    /* 0x13E8 */ s32 field_0x13E8; /* UseMurrayGadget (100) sets 1 */
    /* 0x13EC */ struct SO *field_0x13EC; /* UpdateMurrayActive (from UpdateMurray, slot 16) */
    /* 0x13F0 */ struct LO *ploCarried; /* what Murray carries: SetMurrayMode (88), SetMurrayAnimBase (90), NotifyMurrayCarried (87) */
    /* 0x13F4 */ s32 field_0x13F4; /* SetMurrayLiftState sets it, DetachMurrayObject clears it */
    /* 0x13F8 */ s32 field_0x13F8; /* as 0x13F4 */
    /* 0x13FC */ s32 field_0x13FC; /* as 0x13F4 */
    /* 0x1400 */ s32 field_0x1400; /* as 0x13F4 */
    /* 0x1404 */ s32 field_0x1404; /* SetMurrayLiftState saves the carried object's linear transform kind, DetachMurrayObject restores it */
    /* 0x1408 */ s32 field_0x1408; /* as 0x1404, angular */
    /* 0x140C */ struct ASEG *pasegThrowAim; /* SetMurrayState, state 7 (ChooseMurrayThrowTarget; key 0x1EA); pasegThrowAimGadget replaces it */
    /* 0x1410 */ f32 field_0x1410; /* InitMurray sets 1500 */
    /* 0x1414 */ f32 field_0x1414; /* InitMurray sets 3500 */
    u8 unknown_0x1418[0x8];
    /* 0x1420 */ QW posThrowTarget; /* StartMurrayThrow stores the world position of the target; SetMurrayState (state 7) and
                                       ThrowMurrayObject read it (three readers) */
    /* 0x1430 */ struct SO *psoDropped; /* NMurrayIgnoreIntersection (61) tests it; DetachMurrayObject sets it to what it lets go */
    /* 0x1434 */ f32 field_0x1434; /* InitMurray sets -60 */
    /* 0x1438 */ struct ASEG *pasegThrow; /* SetMurrayState, state 8 (key 0x1EC); UpdateMurrayCarry enters state 8 only when it is set;
                                            pasegThrowGadget replaces it when field_0x143C is set */
    /* 0x143C */ s32 field_0x143C; /* UseMurrayGadget (100) sets 1 */
    /* 0x1440 */ struct ASEG *pasegLiftFirst;  /* SetMurrayState, state 4 when field_0x144C is 0 (key 0x1C4) */
    /* 0x1444 */ struct ASEG *pasegLiftSecond; /* SetMurrayState, state 4 when field_0x144C is 1 (key 0x1C5) */
    /* 0x1448 */ s32 field_0x1448; /* UpdateMurrayLift, SetMurrayLiftState (two readers) */
    /* 0x144C */ s32 field_0x144C; /* InitMurray sets -1 */
    /* 0x1450 */ s32 field_0x1450; /* InitMurray sets -1 */
    /* 0x1454 */ f32 field_0x1454; /* SetMurrayLiftState: time of the last state change */
    /* 0x1458 */ s32 iapasegByIndex; /* InitMurray sets -1; SetMurrayAnimBase (90) indexes apasegByIndex with it in state 5 */
    /* 0x145C */ f32 tCarryStateChange; /* SetMurrayCarryState stores the clock time when iapasegByIndex changes */
    u8 runBlendCarry[0xB0]; /* a RUNBLEND (runblend.h); reader: InitMurray (7); UpdateMurrayCarry passes it to SetRunBlendU and UpdateRunBlendFootsteps */
    /* 0x1510 */ struct SM *psmCarry; /* SetMurrayCarryState, state 0 */
    u8 unknown_0x1514[0x8];
    /* 0x151C */ struct ASEG *pasegCarryState2; /* SetMurrayCarryState, state 2 */
    /* 0x1520 */ struct SM *psmState6; /* SetMurrayState, state 6 */
    /* 0x1524 */ f32 tMashLeft; /* UpdateMurrayMash counts it down by the frame time; HandleMurrayMessage (10) sets it from the table of the mash level */
    /* 0x1528 */ f32 field_0x1528; /* UpdateMurrayMash copies tMashLeft into it; HandleMurrayMessage (10) sets it with tMashLeft */
    /* 0x152C */ s32 cMashLeft; /* UpdateMurrayMash counts it down and tests <= 0; HandleMurrayMessage (10) sets it from tMashLeft */
    /* 0x1530 */ struct SMA *psmaPartner; /* StartMurrayMash sets it, ReleaseMurrayObject (in the mash state, 6) reads it */
    /* 0x1534 */ s32 iMashLevel; /* StartMurrayMash; HandleMurrayMessage (5) */
    u8 unknown_0x1538[0x8];
    u8 runBlendC[0xB0]; /* reader: InitMurray (7) starts a run blend part here */
    /* 0x15F0 */ void *field_0x15F0; /* LoadMurrayFromBrx (14) */
    /* 0x15F4 */ void *field_0x15F4; /* LoadMurrayFromBrx */
    /* 0x15F8 */ void *field_0x15F8; /* LoadMurrayFromBrx */
    /* 0x15FC */ void *field_0x15FC; /* LoadMurrayFromBrx */
    /* 0x1600 */ s32 field_0x1600; /* DetachMurrayObject */
    /* 0x1604 */ s32 field_0x1604; /* SetMurrayLiftState, DetachMurrayObject */
    /* 0x1608 */ s32 field_0x1608; /* DetachMurrayObject */
    /* 0x160C */ s32 field_0x160C; /* SetMurrayLiftState, DetachMurrayObject */
    /* 0x1610 */ struct IKLIMB *pikLimbA; /* LoadMurrayFromBrx allocates it and calls InitIkLimb */
    /* 0x1614 */ struct IKLIMB *pikLimbB; /* LoadMurrayFromBrx, as pikLimbA */
    /* 0x1618 */ s32 field_0x1618; /* SetMurrayLiftState, DetachMurrayObject */
    /* 0x161C */ s32 field_0x161C; /* as 0x1618 */
    /* 0x1620 */ s32 field_0x1620; /* as 0x1618 */
    /* 0x1624 */ s32 field_0x1624; /* as 0x1618 */
    u8 unknown_0x1628[0x8];
    u8 runBlendD[0xB0]; /* reader: InitMurray (7) starts a run blend part here; SetMurrayFocusState, state 1 */
    /* 0x16E0 */ struct SM *psmFocus; /* SetMurrayFocusState, state 0 */
    u8 unknown_0x16E4[0xC];
    /* 0x16F0 */ u8 blendFocus[0x100]; /* UpdateMurrayFocus (SolvePlainBlendWeights); MoveMurrayAttack reads the quadwords at 0x1700 and 0x1720 */
    /* 0x17F0 */ struct ASEG *pasegFocusState2; /* SetMurrayFocusState, state 2 */
    /* 0x17F4 */ s32 field_0x17F4; /* InitMurray sets -1 */
    /* 0x17F8 */ f32 tFocusChange; /* SetMurrayFocusState stores the clock time when field_0x17F4 changes */
    union {
        struct {
    /* 0x17FC */ void *field_0x17FC; /* StartMurrayAttackA, StartMurrayAttackB compare the fade's aseg with it */
    /* 0x1800 */ void *field_0x1800; /* LoadMurrayFromBrx's property list (key 0x1A9); SetMurrayAttackState indexes the words from 0x17FC
                                        by the attack state */
    /* 0x1804 */ void *field_0x1804; /* as 0x17FC; StartMurrayAttackB tests it */
    /* 0x1808 */ void *field_0x1808; /* StartMurrayAttackB tests it */
    /* 0x180C */ void *field_0x180C; /* as 0x1800 (key 0xC4) */
        };
        /* 0x17FC */ struct ASEG *apasegAttack[5]; /* the same words: SetMurrayAttackState indexes them by the attack state */
    };
    /* 0x1810 */ s32 field_0x1810; /* InitMurray sets -1 */
    /* 0x1814 */ f32 tAttackState; /* SetMurrayAttackState stores the clock time when field_0x1810 changes */
    /* 0x1818 */ s32 field_0x1818; /* HandleMurrayMessage (5) sets 1 on animation event 0x240 */
    /* 0x181C */ s32 field_0x181C; /* UpdateMurrayAttack: attack latched flag */
    /* 0x1820 */ s32 fCanChain; /* HandleMurrayMessage (5) sets 1 on animation event 0x242; FMurrayAttackCanChain returns it */
    u8 unknown_0x1824[0xC];
    /* 0x1830 */ QW field_0x1830; /* PredictMurrayLead (96) */
    /* 0x1840 */ s32 field_0x1840; /* InitMurray sets -1 */
    /* 0x1844 */ f32 field_0x1844; /* UpdateMurrayCharge compares the clock time with it in states 1 and 2 of field_0x1840: the time that state began */
    /* 0x1848 */ struct LO *field_0x1848; /* LoadMurrayFromBrx's property list (key 0x1B8) */
    /* 0x184C */ struct LO *field_0x184C; /* LoadMurrayFromBrx's property list (key 0x1B9) */
    union {
        struct {
            u8 unknown_0x1850[0xB0];
            /* 0x1900 */ struct JUMPER *jumper; /* UpdateMurrayCharge hands it to FJumperDone and UpdateJumper; SetMurrayChargeState starts it */
        };
        u8 part1850[0xB8]; /* reader: InitMurray (7) passes its address to InitJumpAnim */
    };
    /* 0x1908 */ s32 field_0x1908; /* AdjustMurrayNewXp sets it; UpdateMurrayCharge tests it (two readers) */
    /* 0x190C */ struct ASEGA *field_0x190C; /* StartMurrayAttackA, StartMurrayAttackB read the aseg at its +0x14 */
    /* Murray's carry part at 0x1910 (carrythrow.h CARRYTHROW, 0x130 bytes: InitMurray passes PvCarry() to CarryThrow_Init, PostMurrayLoad to
       CarryThrow_EnsureBlends, so the part's own fields are certain); the words that are not CARRYTHROW's come from LoadMurrayFromBrx's
       property list (an object found by its oid) */
    /* 0x1910 */ struct JT *pjtCarryThrowMurray; /* CARRYTHROW::pjtOwner: CarryThrow_Init stores its argument */
    /* 0x1914 */ s32 stateCarry; /* in Murray's carry part at 0x1910 (state at +4, CarryThrow_SetState); func_00136530 (Bentley) tests it against 7 */
    u8 unknown_0x1918[0x4];
    /* 0x191C */ struct SO *psoCarry; /* in the carry part (+0xC): func_00136530 (Bentley) asks it for a transform (SO slot 32) */
    /* 0x1920 */ struct SO *psoCarriedMurray; /* CARRYTHROW::pso: CarryThrow_Launch lets it go */
    /* 0x1924 */ f32 field_0x1924; /* CARRYTHROW::field_0x14: CarryThrow_Init sets 1 */
    /* 0x1928 */ f32 field_0x1928; /* CARRYTHROW::field_0x18: CarryThrow_Init sets 1 */
    /* 0x192C */ f32 field_0x192C; /* CARRYTHROW::field_0x1C: CarryThrow_Init sets 500 */
    /* 0x1930 */ f32 field_0x1930; /* CARRYTHROW::field_0x20: CarryThrow_Init sets 1500 */
    /* 0x1934 */ f32 field_0x1934; /* CARRYTHROW::field_0x24: CarryThrow_Init sets 1.5 */
    /* 0x1938 */ f32 field_0x1938; /* CARRYTHROW::field_0x28: CarryThrow_Init sets 1000 */
    u8 unknown_0x193C[0x4];
    /* 0x1940 */ QW omegaCarryMurray; /* CARRYTHROW::omega: CarryThrow_Init sets (0, 0, 25), CarryThrow_Launch */
    /* 0x1950 */ u8 ablCarryHoldMurray[0x18]; /* CARRYTHROW::ablHold: CarryThrow_EnsureBlends (the property list fills words at +0x4 and +0x10) */
    /* 0x1968 */ void *pasegblCarryHoldMurray; /* CARRYTHROW::pasegblHold: CarryThrow_EnsureBlends */
    /* 0x196C */ struct LO *field_0x196C; /* property list (key 0x1D3) */
    /* 0x1970 */ struct LO *field_0x1970; /* property list (key 0x1D4) */
    /* 0x1974 */ struct ASEG *pasegCarryThrow; /* property list (key 0x1D5); UpdateJmpBodyState looks a label up in it (TFindAsegLabel) */
    /* 0x1978 */ u8 ablCarryAimMurray[0x30]; /* CARRYTHROW::ablAim: CarryThrow_EnsureBlends (the property list fills words at +0x4, +0x10, +0x1C, +0x28) */
    /* 0x19A8 */ void *pasegblCarryAimMurray; /* CARRYTHROW::pasegblAim: CarryThrow_EnsureBlends */
    /* 0x19AC */ struct LO *field_0x19AC; /* property list (key 0x1DA) */
    /* 0x19B0 */ struct LO *field_0x19B0; /* property list (key 0x1DB) */
    /* 0x19B4 */ u8 ablCarryThrowMurray[0x18]; /* CARRYTHROW::ablThrow: CarryThrow_EnsureBlends (the property list fills words at +0x4 and +0x10) */
    /* 0x19CC */ void *pasegblCarryThrowMurray; /* CARRYTHROW::pasegblThrow: CarryThrow_EnsureBlends */
    /* 0x19D0 */ QW vecCarryAimMurray; /* CARRYTHROW::vecAim: CarryThrow_Init sets (1000, 0, 0) */
    /* 0x19E0 */ QW vecCarryLaunchMurray; /* CARRYTHROW::vecLaunch: CarryThrow_Init sets (42, -73, -50) */
    /* 0x19F0 */ QW vecCarryCameraAnchorMurray; /* CARRYTHROW::cameraAnchor: UpdateSeqnodeVjoy and FSeqnodeRecordDone compare it with the aim move's end */
    /* 0x1A00 */ QW velocityCarryMurray; /* CARRYTHROW::velocity: CarryThrow_Launch */
    u8 unknown_0x1A10[0x10];
    /* 0x1A20 */ QW posCarryAimEndMurray; /* CARRYTHROW::posAimEnd: the same two readers */
    u8 unknown_0x1A30[0xC];
    /* 0x1A3C */ struct LO *ploCarryDisplayMurray; /* CARRYTHROW::ploDisplay: CarryThrow_Launch removes it; property list (key 0x24A) */
    u8 unknown_0x1A40[0x10];
    /* 0x1A50 */ struct ASEG *field_0x1A50; /* property list; SetMurrayState applies it in the branch on state 2 */
    /* 0x1A54 */ struct ASEG *field_0x1A54; /* as 0x1A50, when JT field 0x4C8 is 3 or 4 */
    /* 0x1A58 */ void *apasegState[0x16]; /* SetMurrayAnimBase (90) binds the entry state indexes; the count is the room left before apasegByIndex */
    /* 0x1AB0 */ void *apasegByIndex[3]; /* SetMurrayAnimBase (90) */
    /* 0x1ABC */ void *pasegCarry; /* SetMurrayAnimBase (90), in state 2 while carrying */
    /* 0x1AC0 */ s32 field_0x1AC0; /* GoalMurrayHold_Deactivate and UpdateMurrayCharge (two readers) */
    /* 0x1AC4 */ struct ASEG *field_0x1AC4; /* UseMurrayGadget (100) copies it to JT field_0x130C */
    /* 0x1AC8 */ f32 field_0x1AC8; /* InitMurray sets -60 */
    /* 0x1ACC */ s32 field_0x1ACC; /* PostMurrayLoad (15) */
    /* 0x1AD0 */ struct LO *ploA;    /* PlayMurrayEffectA (called from a script step with g_2f7900, the Murray InitMurray stores): moves it to a position unless its grfo bit 60 is set */
    /* 0x1AD4 */ struct ASEG *pasegA; /* PlayMurrayEffectA applies it to ploA */
    /* 0x1AD8 */ struct LO *ploB;     /* PlayMurrayEffectB (called with g_2f7900 too): the same move through slot 29, unless bit 60 is set */
    /* 0x1ADC */ struct ASEG *pasegB; /* PlayMurrayEffectB applies it to ploB */
    /* 0x1AE0 */ struct ASEG *pasegThrowAimGadget; /* SetMurrayState, state 7 when set and gadget 0x11 is acquired (property list) */
    /* 0x1AE4 */ struct ASEG *pasegThrowGadget;    /* SetMurrayState, state 8 when set and field_0x143C is set (property list) */
    /* 0x1AE8 */ struct ASEG *pasegState3Gadget;   /* SetMurrayState, state 3 when set and field_0x13E8 is set (property list) */
    /* 0x1AEC */ struct ASEG *pasegState21;        /* SetMurrayState, state 21 (property list) */
    /* 0x1AF0 */ struct LO *field_0x1AF0;          /* property list only */
    u8 unknown_0x1AF4[0xC];
};

#if defined(__mips__)
SLY2_SIZE_CHECK(MURRAY, 0x1B00);
SLY2_OFFSET_CHECK(MURRAY, state, 0x13D0);
SLY2_OFFSET_CHECK(MURRAY, field_0x13DC, 0x13DC);
SLY2_OFFSET_CHECK(MURRAY, field_0x13E4, 0x13E4);
SLY2_OFFSET_CHECK(MURRAY, field_0x13F4, 0x13F4);
SLY2_OFFSET_CHECK(MURRAY, field_0x13F8, 0x13F8);
SLY2_OFFSET_CHECK(MURRAY, field_0x13FC, 0x13FC);
SLY2_OFFSET_CHECK(MURRAY, field_0x1400, 0x1400);
SLY2_OFFSET_CHECK(MURRAY, field_0x1404, 0x1404);
SLY2_OFFSET_CHECK(MURRAY, field_0x1408, 0x1408);
SLY2_OFFSET_CHECK(MURRAY, field_0x1454, 0x1454);
SLY2_OFFSET_CHECK(MURRAY, field_0x1600, 0x1600);
SLY2_OFFSET_CHECK(MURRAY, field_0x1604, 0x1604);
SLY2_OFFSET_CHECK(MURRAY, field_0x1608, 0x1608);
SLY2_OFFSET_CHECK(MURRAY, field_0x160C, 0x160C);
SLY2_OFFSET_CHECK(MURRAY, field_0x1618, 0x1618);
SLY2_OFFSET_CHECK(MURRAY, field_0x161C, 0x161C);
SLY2_OFFSET_CHECK(MURRAY, field_0x1620, 0x1620);
SLY2_OFFSET_CHECK(MURRAY, field_0x1624, 0x1624);
SLY2_OFFSET_CHECK(MURRAY, field_0x17FC, 0x17FC);
SLY2_OFFSET_CHECK(MURRAY, field_0x1804, 0x1804);
SLY2_OFFSET_CHECK(MURRAY, field_0x1808, 0x1808);
SLY2_OFFSET_CHECK(MURRAY, field_0x1908, 0x1908);
SLY2_OFFSET_CHECK(MURRAY, field_0x190C, 0x190C);
SLY2_OFFSET_CHECK(MURRAY, stateCarry, 0x1914);
SLY2_OFFSET_CHECK(MURRAY, psoCarry, 0x191C);
SLY2_OFFSET_CHECK(MURRAY, field_0x13D8, 0x13D8);
SLY2_OFFSET_CHECK(MURRAY, field_0x13E8, 0x13E8);
SLY2_OFFSET_CHECK(MURRAY, field_0x13EC, 0x13EC);
SLY2_OFFSET_CHECK(MURRAY, ploCarried, 0x13F0);
SLY2_OFFSET_CHECK(MURRAY, field_0x1410, 0x1410);
SLY2_OFFSET_CHECK(MURRAY, field_0x1414, 0x1414);
SLY2_OFFSET_CHECK(MURRAY, psoDropped, 0x1430);
SLY2_OFFSET_CHECK(MURRAY, field_0x1434, 0x1434);
SLY2_OFFSET_CHECK(MURRAY, field_0x143C, 0x143C);
SLY2_OFFSET_CHECK(MURRAY, field_0x1448, 0x1448);
SLY2_OFFSET_CHECK(MURRAY, field_0x144C, 0x144C);
SLY2_OFFSET_CHECK(MURRAY, field_0x1450, 0x1450);
SLY2_OFFSET_CHECK(MURRAY, iapasegByIndex, 0x1458);
SLY2_OFFSET_CHECK(MURRAY, psmaPartner, 0x1530);
SLY2_OFFSET_CHECK(MURRAY, iMashLevel, 0x1534);
SLY2_OFFSET_CHECK(MURRAY, field_0x15F0, 0x15F0);
SLY2_OFFSET_CHECK(MURRAY, field_0x15F4, 0x15F4);
SLY2_OFFSET_CHECK(MURRAY, field_0x15F8, 0x15F8);
SLY2_OFFSET_CHECK(MURRAY, field_0x15FC, 0x15FC);
SLY2_OFFSET_CHECK(MURRAY, pikLimbA, 0x1610);
SLY2_OFFSET_CHECK(MURRAY, pikLimbB, 0x1614);
SLY2_OFFSET_CHECK(MURRAY, field_0x17F4, 0x17F4);
SLY2_OFFSET_CHECK(MURRAY, field_0x1810, 0x1810);
SLY2_OFFSET_CHECK(MURRAY, field_0x181C, 0x181C);
SLY2_OFFSET_CHECK(MURRAY, tMashLeft, 0x1524);
SLY2_OFFSET_CHECK(MURRAY, field_0x1528, 0x1528);
SLY2_OFFSET_CHECK(MURRAY, cMashLeft, 0x152C);
SLY2_OFFSET_CHECK(MURRAY, field_0x1818, 0x1818);
SLY2_OFFSET_CHECK(MURRAY, fCanChain, 0x1820);
SLY2_OFFSET_CHECK(MURRAY, field_0x1830, 0x1830);
SLY2_OFFSET_CHECK(MURRAY, field_0x1840, 0x1840);
SLY2_OFFSET_CHECK(MURRAY, apasegState, 0x1A58);
SLY2_OFFSET_CHECK(MURRAY, apasegByIndex, 0x1AB0);
SLY2_OFFSET_CHECK(MURRAY, pasegCarry, 0x1ABC);
SLY2_OFFSET_CHECK(MURRAY, ploA, 0x1AD0);
SLY2_OFFSET_CHECK(MURRAY, pasegA, 0x1AD4);
SLY2_OFFSET_CHECK(MURRAY, ploB, 0x1AD8);
SLY2_OFFSET_CHECK(MURRAY, pasegB, 0x1ADC);
SLY2_OFFSET_CHECK(MURRAY, field_0x1AC0, 0x1AC0);
SLY2_OFFSET_CHECK(MURRAY, field_0x1AC4, 0x1AC4);
SLY2_OFFSET_CHECK(MURRAY, field_0x1AC8, 0x1AC8);
SLY2_OFFSET_CHECK(MURRAY, field_0x1ACC, 0x1ACC);
SLY2_OFFSET_CHECK(MURRAY, tState, 0x13D4);
SLY2_OFFSET_CHECK(MURRAY, pasegState3, 0x13E0);
SLY2_OFFSET_CHECK(MURRAY, pasegThrowAim, 0x140C);
SLY2_OFFSET_CHECK(MURRAY, posThrowTarget, 0x1420);
SLY2_OFFSET_CHECK(MURRAY, pasegThrow, 0x1438);
SLY2_OFFSET_CHECK(MURRAY, pasegLiftFirst, 0x1440);
SLY2_OFFSET_CHECK(MURRAY, pasegLiftSecond, 0x1444);
SLY2_OFFSET_CHECK(MURRAY, tCarryStateChange, 0x145C);
SLY2_OFFSET_CHECK(MURRAY, field_0x1800, 0x1800);
SLY2_OFFSET_CHECK(MURRAY, field_0x180C, 0x180C);
SLY2_OFFSET_CHECK(MURRAY, tAttackState, 0x1814);
SLY2_OFFSET_CHECK(MURRAY, field_0x1844, 0x1844);
SLY2_OFFSET_CHECK(MURRAY, field_0x1848, 0x1848);
SLY2_OFFSET_CHECK(MURRAY, field_0x184C, 0x184C);
SLY2_OFFSET_CHECK(MURRAY, pjtCarryThrowMurray, 0x1910);
SLY2_OFFSET_CHECK(MURRAY, psoCarriedMurray, 0x1920);
SLY2_OFFSET_CHECK(MURRAY, field_0x1924, 0x1924);
SLY2_OFFSET_CHECK(MURRAY, field_0x1938, 0x1938);
SLY2_OFFSET_CHECK(MURRAY, omegaCarryMurray, 0x1940);
SLY2_OFFSET_CHECK(MURRAY, ablCarryHoldMurray, 0x1950);
SLY2_OFFSET_CHECK(MURRAY, pasegblCarryHoldMurray, 0x1968);
SLY2_OFFSET_CHECK(MURRAY, field_0x196C, 0x196C);
SLY2_OFFSET_CHECK(MURRAY, field_0x1970, 0x1970);
SLY2_OFFSET_CHECK(MURRAY, pasegCarryThrow, 0x1974);
SLY2_OFFSET_CHECK(MURRAY, ablCarryAimMurray, 0x1978);
SLY2_OFFSET_CHECK(MURRAY, pasegblCarryAimMurray, 0x19A8);
SLY2_OFFSET_CHECK(MURRAY, field_0x19AC, 0x19AC);
SLY2_OFFSET_CHECK(MURRAY, field_0x19B0, 0x19B0);
SLY2_OFFSET_CHECK(MURRAY, ablCarryThrowMurray, 0x19B4);
SLY2_OFFSET_CHECK(MURRAY, pasegblCarryThrowMurray, 0x19CC);
SLY2_OFFSET_CHECK(MURRAY, vecCarryAimMurray, 0x19D0);
SLY2_OFFSET_CHECK(MURRAY, vecCarryLaunchMurray, 0x19E0);
SLY2_OFFSET_CHECK(MURRAY, velocityCarryMurray, 0x1A00);
SLY2_OFFSET_CHECK(MURRAY, ploCarryDisplayMurray, 0x1A3C);
SLY2_OFFSET_CHECK(MURRAY, field_0x1A50, 0x1A50);
SLY2_OFFSET_CHECK(MURRAY, field_0x1A54, 0x1A54);
SLY2_OFFSET_CHECK(MURRAY, pasegThrowAimGadget, 0x1AE0);
SLY2_OFFSET_CHECK(MURRAY, pasegThrowGadget, 0x1AE4);
SLY2_OFFSET_CHECK(MURRAY, pasegState3Gadget, 0x1AE8);
SLY2_OFFSET_CHECK(MURRAY, pasegState21, 0x1AEC);
SLY2_OFFSET_CHECK(MURRAY, field_0x1AF0, 0x1AF0);
#endif

#ifdef __cplusplus
/* Functions that several sources call. */
extern "C" {
int FMurrayTryGrabGuard(MURRAY *pmurray);
void SetMurrayAttackState(MURRAY *murray, int attack);
void SetMurrayCarryState(MURRAY *m, int carrys);
void StartMurrayAttackA(MURRAY *pmurray);
void StartMurrayAttackB(MURRAY *pmurray);
void SetMurrayFocusState(MURRAY *m, int focus);
}
#endif

#ifdef __cplusplus
/* Functions that several sources call. */
extern "C" {
void DetachMurrayObject(MURRAY *pmurray);
void SetMurrayChargeState(MURRAY *pmurray, int state);
}
#endif

#endif
