/* SPDX-License-Identifier: GPL-3.0-or-later */
/* PO, a playable object: class 50 of retail's class table (0x2BAAE8), 0x180 bytes, derived from SO (include/so.h). Its vtable
   adds slots 76 to 81 and holds InitPo (7), HandlePoMessage (5), LoadPoFromBrx (14), ClonePo (41). The name follows those
   functions (source: their recovered names) and Sly 1's PO (sly1 include/po.h, CC0). A field is read by a function certain to hold
   a PO (or a class derived from it). C++ only. */
#ifndef SLY2_PO_H
#define SLY2_PO_H
#include "so.h"

struct JOY;
struct TN;
#define CID_PO 0x32 /* PO's class in the class table (FIsBasicDerivedFrom) */
/* 0x10 bytes: the empty record CpmagnetFindSwCollectors hands out when nothing has the focus (D_002C0D18) is four zero words, and
   FCheckDprizeMagnet (func_001C5B20) reads the object at 0xC */
struct PO;
struct MAGNET {
    /* 0x0 */ s32 field_0x0; /* InitPo (PO slot 7) sets it to 1; FCheckDprizeMagnet collects nothing while it is 0 */
    u8 unknown_0x4[0x4];
    /* 0x8 */ float radius;  /* FCheckDprizeMagnet: a prize nearer the object than this is collected (distance squared against radius squared) */
    /* 0xC */ struct PO *ppo; /* the collecting object: InitPo (slot 7) and ClonePo (slot 41) store the PO itself here;
                                 FCheckDprizeMagnet skips the record when it is null and measures from its PosLoWorld */
};

struct PO : SO {
    virtual int FInvulnerable(int grf); /* 76: FInvulnerablePo, FInvulnerableJt, FInvulnerableBentley, FInvulnerableMurray; UpdateGuardDamage passes the damage's flags */
    virtual int NAlertLevel();          /* 77: func_001C3ED0 (PO), NGuardAlertLevel (STEPGUARD); NNextSensorState reads it */
    virtual void OnActive(int fActive); /* 78: OnPoActive, JT_OnPoActive; SetSwFocusBase passes 1 or 0 */
    virtual void SetPlayable(int vjoym); /* 79: SetPoPlayable; SetPoPlayable's caller passes 0 */
    virtual int FIsAvailable();         /* 80: func_001C41B8, JT_FIsPoAvailable; SetDprizeCharmDprizes tests the result */
    virtual void Slot81(int first, int second); /* 81: func_001C4228 takes two ints and posts splice event 12 with their addresses; SetDprizeCharmDprizes passes the heal range */
    /* 0x150 */ struct JOY *pjoy;      /* the controller: UpdateLookRig, which calls JT slot 99 on the object */
    /* 0x154 */ u32 grfbtnForced;   /* buttons added to the pressed set: UpdateVjoy ORs it into the VJOY's grfbtn (the VJOY's 0x7C is the PO
                                       SetPoPlayable constructs it with) */
    u8 unknown_0x158[0x4];
    /* 0x15C */ struct MAGNET magnet;   /* the collector record CpmagnetFindSwCollectors hands out the address of (FCheckDprizeMagnet reads a radius and geoms from it) */
    /* 0x16C */ struct TN *ptn;        /* reader: OnPoActive, func_001C4130 (both PO methods/certain) */
    /* 0x170 */ f32 tRipple;         /* WakeSoWater: the time of the last ripple */
    /* 0x174 */ struct AMB *pamb;      /* reader: HandlePoMessage (PO slot 5) stops it on message 5 and clears the reference */
    u8 unknown_0x178[0x8];
};

#if defined(__mips__)
SLY2_SIZE_CHECK(PO, 0x180);
SLY2_OFFSET_CHECK(PO, pjoy, 0x150);
SLY2_OFFSET_CHECK(PO, ptn, 0x16C);
SLY2_OFFSET_CHECK(PO, magnet, 0x15C);
SLY2_OFFSET_CHECK(PO, grfbtnForced, 0x154);
SLY2_SIZE_CHECK(MAGNET, 0x10);
SLY2_OFFSET_CHECK(MAGNET, radius, 0x8);
SLY2_OFFSET_CHECK(MAGNET, ppo, 0xC);
SLY2_OFFSET_CHECK(PO, pamb, 0x174);
#endif
#endif
