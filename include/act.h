/* SPDX-License-Identifier: GPL-3.0-or-later */
/* ACT, an actuator of an XF: a pooled object (PactNew 0x12E238 allocates it from the act slot heap, PactNewForXf 0x12DB50 fills the
   header, InsertXfAct links it) with its vtable pointer at 0x18. The header (0x00 to 0x1B) is common to every kind; a kind's own fields
   start at 0x1C: ACTASEG (kind 0, 0x2C bytes: ApplyAseg's, which an ASEGA lists; SeekAsega, SnapAsega walk the list), ACT1 (kind 1:
   PactNew sets 0x1C to 2), ACT2 (kind 2, 0x80 bytes: the look-at act, two quadratics and two ranges, read by LoadAloFromBrx), ACT4 (kind 4,
   0x28 bytes: the bank act, CreateXfActbank), ACTADJ (kind 5, 0x30 bytes: an adjusted act, CreateXfActadj), ACT9 (kind 9: a vector), ACTVAL
   (kind 8: SetActvalGoal copies its goals to the transform's posGoal and velGoal).
   palo, pxf, priority and xfk are written by PactNewForXf from its arguments: the roles of palo and priority come from the argument
   order of the Create* callers (uncertain); pxf is certain (GetActvalPositionGoal, func_0012DEF0 read it as the XF); ApplyAseg sets
   xfk to 5 or 7, PactNew kind 9 to 0x14. C and C++. */
#ifndef SLY2_ACT_H
#define SLY2_ACT_H
#include "xf.h"
#include "clq.h"

struct ALO;
struct LO;
struct ASEGA;
struct ASEGANIM;

struct ACT {
    /* 0x00 */ s32 kind;      /* PactNew */
    /* 0x04 */ struct ALO *palo; /* PactNewForXf */
    /* 0x08 */ struct XF *pxf; /* PactNewForXf */
    /* 0x0C */ s32 priority;  /* PactNewForXf; ApplyAseg copies ASEG::priorityAct */
    /* 0x10 */ struct ACT *pactNext; /* the next act on the transform (XF::pactFirst): func_00131B10 walks it; ActivateActadj and ReselectActadj make it an ACTADJ's pactBase */
    /* 0x14 */ s32 xfk;       /* PactNewForXf; ApplyAseg (5 or 7), PactNew kind 9 (0x14) */
    /* 0x18 */ void *vtable;  /* PactNew sets each kind's own (game data) */
};

/* one entry of an act's vtable (delta, index, function, as g++ 2.95 lays them out) */
struct ACTVTENTRY {
    s16 delta;
    s16 index;
    void (*fn)(void *);
};

/* the position-goal entry (slot 5): the same layout, its function takes the goal position and velocity to fill, either may be
   null (GetActPositionGoal, retail 0x12D4D8, is the base act's; func_0012D0D8 is ACT1's) */
struct ACTVTGOALENTRY {
    s16 delta;
    s16 index;
    void (*fn)(void *, float dt, QW *ppos, QW *pvel);
};

/* the clone entry (slot 6): its function takes the new act and the act to copy (PactClone) */
struct ACTVTCLONEENTRY {
    s16 delta;
    s16 index;
    void (*fn)(void *, struct ACT *pactSource, s32 arg0, s32 arg1);
};

/* the vtable an act points at: slot 1 (entry at 0x08: ActivateActadj calls it), slot 4 (entry at 0x20: SeekAsega and
   RefreshXfActSegment call it without arguments when the clock leaves the transform's range), slot 5 (entry at 0x28: the position
   goal; readers GetActadjPositionGoal, which forwards its own ppos and pvel, and PredictXfLocal, retail 0x230710, with two stack
   vectors) */
struct ACTVT {
    u8 unknown_0x0[0x8];
    /* 0x08 */ struct ACTVTENTRY slot1;
    /* 0x10 */ struct ACTVTENTRY slot2; /* reader: InsertXfAct, RemoveXfAct, ResortXfActList call it on the act that stops being the top one */
    /* 0x18 */ struct ACTVTENTRY slot3; /* reader: the same three call it on a top act that stays the top one */
    /* 0x20 */ struct ACTVTENTRY slot4;
    /* 0x28 */ struct ACTVTGOALENTRY slot5;
    /* 0x30 */ struct ACTVTCLONEENTRY slot6;
};

/* an act's virtual call, as g++ 2.95 makes one: the entry's function on the act moved by the entry's delta. Slot 1 starts the
   act (it becomes the top one), slot 2 stops it (ActivateActadj, DeactivateActadj, ReselectActadj) */
static inline void CallActvtEntry(struct ACT *pact, const struct ACTVTENTRY *pentry)
{
    pentry->fn((char *)pact + pentry->delta);
}
static inline void CallActSlot1(struct ACT *pact)
{
    CallActvtEntry(pact, &((struct ACTVT *)pact->vtable)->slot1);
}
static inline void CallActSlot2(struct ACT *pact)
{
    CallActvtEntry(pact, &((struct ACTVT *)pact->vtable)->slot2);
}
static inline void CallActSlot3(struct ACT *pact)
{
    CallActvtEntry(pact, &((struct ACTVT *)pact->vtable)->slot3);
}
static inline void CallActSlot4(struct ACT *pact)
{
    CallActvtEntry(pact, &((struct ACTVT *)pact->vtable)->slot4);
}
/* slot 5: the act's goal position and velocity, written through ppos and pvel (either may be null) */
static inline void GetActPositionGoalVirtual(struct ACT *pact, float dt, QW *ppos, QW *pvel)
{
    const struct ACTVTGOALENTRY *pentry = &((struct ACTVT *)pact->vtable)->slot5;
    pentry->fn((char *)pact + pentry->delta, dt, ppos, pvel);
}

struct ACTASEG {
    struct ACT act;
    /* 0x1C */ struct ASEGANIM *panim;      /* ApplyAseg stores the channel's curve here, or in panimAlt when its bit 31 is set */
    /* 0x20 */ struct ASEGANIM *panimAlt;
    /* 0x24 */ struct ASEGA *pasega;
    /* 0x28 */ struct ACTASEG *pactNext;
};

struct ACT1 {
    struct ACT act;
    union {
        s32 field_0x1C;           /* LoadAloFromBrx, PactNew, func_0012DC18 store a mode or value here */
        struct XF *pxfSource;     /* func_00186610 keeps the transform it mirrors here, func_00186640 puts it back */
    };
    /* 0x20 */ QW posTarget;       /* LoadAloFromBrx: the dof value at load time; func_0012DC18 sets it; func_0012D088 (slot 4)
                                      copies it to XF::posGoal, func_0012D0D8 (slot 5) returns it */
};

/* the look-at act (vtable D_002CA7E0: slot 2 func_0012D210, slot 4 GetActlaRotationGoal, retail 0x12D220). Within sLookat of its
   target object it turns the transform toward it, pan and tilt each a quadratic of the angle clamped to a range; farther away
   it holds posTarget. Member roles from GetActlaRotationGoal's code in retail (no matched source yet) unless noted */
struct ACT2 {
    struct ACT act;
    u8 unknown_0x1C[0x4];
    /* 0x20 */ QW posTarget;       /* LoadAloFromBrx: the dof value at load time; GetActlaRotationGoal makes it XF::posGoal while
                                      the target is beyond sLookat */
    /* 0x30 */ struct CLQ clqPan;  /* LoadAloFromBrx reads 12 bytes into each (ReadBufferedQuadratic), 8 into each range (ReadBufferedRange) */
    u8 unknown_0x3C[0x4];
    /* 0x40 */ struct CLQ clqTilt;
    u8 unknown_0x4C[0x4];
    /* 0x50 */ struct LM lmPan;    /* GetActlaRotationGoal clamps clqPan's value to it */
    /* 0x58 */ struct LM lmTilt;   /* and clqTilt's to this one */
    /* 0x60 */ f32 sLookat;        /* GetActlaRotationGoal: the distance to the target within which it looks at it */
    /* 0x64 */ s32 priorityLookat; /* GetActlaRotationGoal: the act's priority within sLookat */
    /* 0x68 */ s32 priorityRest;   /* GetActlaRotationGoal: the priority beyond it; LoadAloFromBrx starts the act with it */
    /* 0x6C */ s32 oidTarget;      /* LoadAloFromBrx; GetActlaRotationGoal finds the object with this id (-1: none) */
    /* 0x70 */ struct LO *ploTarget; /* readers: GetActlaRotationGoal caches the object found here; func_0012D210 clears it */
    /* 0x74 */ s32 fTracking;      /* readers: GetActlaRotationGoal sets it while it looks at the target (then it derives the
                                      goal velocity from the last goal) and clears it beyond sLookat; func_0012D210 clears it */
    u8 unknown_0x78[0x8];
};

/* the bank act (vtable D_002CA7A0). uBank and dtPredict are named after CreateXfActbank's parameters, which it stores here; LoadAloFromBrx
   reads both from the stream, func_001F8B58 rewrites them on an existing act */
struct ACT4 {
    struct ACT act;
    /* 0x1C */ f32 uBank;
    /* 0x20 */ f32 dtPredict;
    /* 0x24 */ struct XF *pxfBank; /* reader: GetActbankRotationGoal (slot 4, retail 0x12D508) caches here the first transform up
                                      the pxfParent chain whose word at 0x94 is 1, and reads its matrices and kind */
};

/* an adjusted act (kind 5: PactNew allocates 0x30 bytes and sets vtable D_002CA760, whose slots are ActivateActadj, DeactivateActadj,
   ReselectActadj, GetActadjGoal and GetActadjPositionGoal): it follows another act on the same transform and moves its goal by offset */
struct ACTADJ {
    struct ACT act;
    /* 0x1C */ struct ACT *pactBase; /* the act it adjusts: ActivateActadj and ReselectActadj set it from act.pactNext, DeactivateActadj
                                       clears it; GetActadjGoal and GetActadjPositionGoal call its goal slots */
    /* 0x20 */ QW offset;            /* added to the base act's goal position (GetActadjGoal, GetActadjPositionGoal); SetActadjOffset, retail
                                       0x12DA30, sets it and moves the transform's goals by the change */
};

/* an act that follows another one (kind 7: func_0012DD28 makes it, with xfk 0xE when both act on the same transform, else 0xD) */
struct ACTREF {
    struct ACT act;
    /* 0x1C */ struct ACT *pactRef;
};
/* an act that holds its transform relative to another one (kind 6: func_0012DDB0 creates it, func_0012DEF0 writes the goals) */
struct ACTREL {
    struct ACT act;
    /* 0x1C */ struct XF *pxfTarget;
    /* 0x20 */ struct MATRIX4 mat; /* the transform's place in pxfTarget's space */
};
struct ACT9 {
    struct ACT act;
    u8 unknown_0x1C[0x4];
    /* 0x20 */ struct VECTOR vec20; /* LoadAloFromBrx reads it with ReadVector */
};

struct ACTVAL {
    struct ACT act;
    /* 0x1C */ f32 tGoal;          /* the time the goal is reached: the jump code (StartJmpDirectionAseg_file) compares the clock with it */
    /* 0x20 */ QW posGoal;         /* SetActvalGoal */
    /* 0x30 */ QW velGoal;         /* SetActvalGoal; the jump code passes it back to SetActvalGoal */
};

/* CreateXfActbank (retail 0x12DCA0): a new bank act on the transform, inserted in its act list. The floats take $f12 and $f13 wherever
   they stand; their place after the ints is the one order that reproduces both callers, FireMissile and func_001F8B58 (the order of the
   arguments moves their scheduling) */
#ifdef __cplusplus
extern "C" struct ACT4 *CreateXfActbank(struct ALO *palo, struct XF *pxf, int priority, int xfk, float uBank, float dtPredict);
#else
struct ACT4 *CreateXfActbank(struct ALO *palo, struct XF *pxf, int priority, int xfk, float uBank, float dtPredict);
#endif

#if defined(__mips__)
typedef char check_ACT_size[(sizeof(struct ACT) == 0x1C) ? 1 : -1];
typedef char check_ACT2_size[(sizeof(struct ACT2) == 0x80) ? 1 : -1];
typedef char check_ACT2_ploTarget[((unsigned int)&((struct ACT2 *)0)->ploTarget == 0x70) ? 1 : -1];
typedef char check_ACT4_size[(sizeof(struct ACT4) == 0x28) ? 1 : -1];
typedef char check_ACTADJ_size[(sizeof(struct ACTADJ) == 0x30) ? 1 : -1];
typedef char check_ACTADJ_pactBase[((unsigned int)&((struct ACTADJ *)0)->pactBase == 0x1C) ? 1 : -1];
typedef char check_ACTADJ_offset[((unsigned int)&((struct ACTADJ *)0)->offset == 0x20) ? 1 : -1];
typedef char check_ACTASEG_size[(sizeof(struct ACTASEG) == 0x2C) ? 1 : -1];
typedef char check_ACTVAL_size[(sizeof(struct ACTVAL) == 0x40) ? 1 : -1];
typedef char check_ACTVT_slot4[((unsigned int)&((struct ACTVT *)0)->slot4 == 0x20) ? 1 : -1];
typedef char check_ACTVT_slot5[((unsigned int)&((struct ACTVT *)0)->slot5 == 0x28) ? 1 : -1];
#endif
#endif
