/* SPDX-License-Identifier: GPL-3.0-or-later */
/* XF, a transform node: what SO::pxfLinear, pxfAngular and pxfRoot point at and what the *Xf* functions take
  . Not in the class table (no vtable). The first 0x80 bytes keep the Sly 1 decompilation's
   layout and names (source: sly1 include/alo.h XF, CC0): GetSoCpdefi reads the world matrix at 0x40 and the world position at
   0x70, and UpdateXfmMatWorld, TranslateSoToPos read 0x40 as one matrix too. From 0x80 on Sly 2 differs from Sly 1; a field
   there is read by two functions that reach an XF through SO or take one by name. C and C++.

   Sly 1 splits each matrix into MATRIX3 + VECTOR (mat 0x00, pos 0x30, matWorld 0x40, posWorld 0x70). Sly 2's readers treat each
   as one 4x4 MATRIX4 whose row 3 is the position: TranslateSoToPos copies the world matrix with quadword moves and writes row 3
   of mat with element 15 set to 1, UpdateXfmMatWorld multiplies matWorld as a MATRIX4, and GetActvalPositionGoal and
   GetSoCpdefi read rows 3 (0x30, 0x70) as quadwords. So both are MATRIX4 here; pos and posWorld are mat.row[3] and
   matWorld.row[3]. */
#ifndef SLY2_XF_H
#define SLY2_XF_H
#include "sly2.h"

struct ACT;
struct XFMIRROR;

struct XF {
    /* 0x00 */ struct MATRIX4 mat;      /* row 3: the position */
    /* 0x40 */ struct MATRIX4 matWorld; /* row 3: the world position */
    /* 0x80 to 0x8C: two values and a pointer to each; SetAcrcXfSegment sets them (0, 1.0, &tMin, &tMax), CloneXfmXfRef
       re-points 0x88 and 0x8C at the copy's own 0x80 and 0x84 when it clones an XF (0x100-byte pool entries). */
    /* 0x80 */ f32 tMin;               /* SetAcrcXfSegment (0), SeekAsega, SetAsegblIpasegDominant: a float range with tMax */
    /* 0x84 */ f32 tMax;               /* SetAcrcXfSegment (1.0), SeekAsega, SetAsegblIpasegDominant */
    /* 0x88 */ f32 *ptMin;             /* SetAcrcXfSegment points it at tMin; SeekAsega reads the value it points at */
    /* 0x8C */ f32 *ptMax;             /* SetAcrcXfSegment points it at tMax; SetAsegblIpasegDominant redirects both */
    /* 0x90 */ struct ACT *pactFirst;  /* the acts on this transform: InsertXfAct, RemoveXfAct, ResortXfActList, XfRef_PactUpdate */
    /* 0x94 */ s32 dof;                /* PchnFindAseg (an XF from SO's slot 51), DemoteAsegaXfActs */
    /* 0x98 */ s16 kind;               /* SetSoVelocityLocal, SetSoAngularVelocityLocal, ProjectSoTransform, SolveSwGroups (FXfKind* tests) */
    /* 0x9A */ s16 sub;                /* SleepXf */
    /* 0x9C */ s32 id;                 /* DemoteAsegaXfActs */
    /* 0xA0 */ struct XF *pxfParent;   /* TranslateSoToPos, Carry_PutDown, SetSoVelocityLocal, SetSoAngularVelocityLocal */
    /* 0xA4 */ s32 generation;         /* TranslateSoToPos, UpdateXfmMatWorld */
    /* 0xA8: by kind. A moving XF keeps when it arrives (GetActvalPositionGoal reads it, Keypad_SetCellState sets it); a mirrored
       one keeps its mirror (LoadXfMirrors). All three reach a certain XF (ACT::pxf, SetXfKind's argument). */
    union {
        f32 tArrive;
        struct XFMIRROR *pxfmirror;
        struct XF *pxfSource;       /* LoadAloFromBrx: kinds 8 and 14 keep the transform they mirror (its position negated) */
    };
    /* 0xAC */ u16 limitLo;            /* thousandths: GetXfRefLimitLo, func_001F8870 read it (lhu, times 0.001), SetXfRefLimitLo, func_001F8898 store
                                          it and wake the XF; LoadAloFromBrx stores it (1000 when the record has none) */
    /* 0xAE */ u16 limitHi;            /* the same: GetXfRefLimitHi reads it, SetXfRefLimitHi stores it */
    /* 0xB0 */ QW vel;                 /* SetSoVelocityLocal, SetSoAngularVelocityLocal, ProjectSoTransform, GetActvalPositionGoal */
    /* 0xC0 */ QW posGoal;             /* GetActPositionGoal, GetActrelPositionGoal, Keypad_SetCellState */
    /* 0xD0 */ QW velGoal;             /* GetActPositionGoal, Keypad_SetCellState (a tangent there) */
    /* 0xE0 */ QW field_0xE0;          /* LoadAloFromBrx (set to the first goal), SnapAsega (a bezier control point after velGoal); the acr
                                          functions (SetAcrbXfSegment, SetAcrblXfSegment, SetAcrblAxisXfSegment) store a key's position here and compare
                                          posGoal with it */
    union {
        /* 0xF0 */ s32 accel[3];       /* ProjectSoTransform clears it for a dynamic kind (reached through SO::pxfLinear) */
        /* 0xF0 */ QW accelQ;          /* AddSoAcceleration, AddSoAngularAcceleration, AddSoImpulseAtPos add a quadword to it (lq/sq) */
    };
};
typedef struct XF XF;

#if defined(__mips__)
typedef char check_XF_matWorld[((unsigned int)&((struct XF *)0)->matWorld == 0x40) ? 1 : -1];
typedef char check_XF_field_0x80[((unsigned int)&((struct XF *)0)->tMin == 0x80) ? 1 : -1];
typedef char check_XF_pfield_0x84[((unsigned int)&((struct XF *)0)->ptMax == 0x8C) ? 1 : -1];
typedef char check_XF_pactFirst[((unsigned int)&((struct XF *)0)->pactFirst == 0x90) ? 1 : -1];
typedef char check_XF_kind[((unsigned int)&((struct XF *)0)->kind == 0x98) ? 1 : -1];
typedef char check_XF_pxfParent[((unsigned int)&((struct XF *)0)->pxfParent == 0xA0) ? 1 : -1];
typedef char check_XF_vel[((unsigned int)&((struct XF *)0)->vel == 0xB0) ? 1 : -1];
typedef char check_XF_tArrive[((unsigned int)&((struct XF *)0)->tArrive == 0xA8) ? 1 : -1];
typedef char check_XF_posGoal[((unsigned int)&((struct XF *)0)->posGoal == 0xC0) ? 1 : -1];
typedef char check_XF_size[(sizeof(struct XF) == 0x100) ? 1 : -1]; /* DemoteAsegaXfActs walks ALO::axf in steps of 0x100 */
typedef char check_XF_dof[((unsigned int)&((struct XF *)0)->dof == 0x94) ? 1 : -1];
typedef char check_XF_accel[((unsigned int)&((struct XF *)0)->accel == 0xF0) ? 1 : -1];
#endif
#endif
