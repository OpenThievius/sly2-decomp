/* SPDX-License-Identifier: GPL-3.0-or-later */
/* DIRANIMS, the direction-animation set of a kind-3 ANIMREF (guard.h: 0xD0 bytes, pdata), and DIRANIM, the animation playing from it
   (0x40 bytes, pinst). LoadDirAnimSet finds the four animations and measures the way each one goes; StartDirAnim starts the second;
   SetDirAnimDirection picks one by the direction asked for. C++ only. */
#ifndef SLY2_DIRANIM_H
#define SLY2_DIRANIM_H
#include "types.h"

struct ALO;
struct ASEG;
struct ASEGA;

struct DIRCHOICE {
    union {
        /* 0x00 */ s32 oid;    /* UseGuardDirAnimations stores it; LoadDirAnimSet replaces it with the object */
        ASEG *paseg;
    };
    u8 unknown_0x4[0xC];
    /* 0x10 */ QW direction;   /* LoadDirAnimSet: how far the animation's root goes, per second */
    /* 0x20 */ f32 speed;      /* the length of direction */
    u8 unknown_0x24[0xC];
};

struct DIRANIMS {
    /* 0x00 */ DIRCHOICE achoice[4];
    /* 0xC0 */ s32 fLoaded;    /* LoadDirAnimSet */
    u8 unknown_0xC4[0xC];
};

struct DIRANIM {
    /* 0x00 */ s32 field_0x0;
    /* 0x04 */ s32 field_0x4;
    u8 unknown_0x8[0x4];
    /* 0x0C */ void *pvtable;
    /* 0x10 */ QW direction;
    /* 0x20 */ ALO *palo;
    /* 0x24 */ ASEGA *pasega;
    /* 0x28 */ DIRANIMS *pdiranims;
    /* 0x2C */ DIRCHOICE *pchoice; /* the one that plays */
    /* 0x30 */ u32 grfapl;
    /* 0x34 */ s32 fPrimary;       /* HandleDirAnimMessage: set on message 0x17D, cleared on 0x17E */
    /* 0x38 */ s32 fSecondary;     /* the same, 0x17F and 0x180 */
    u8 unknown_0x3C[0x4];
};

#if defined(__mips__)
typedef char check_DIRANIMS_size[(sizeof(struct DIRANIMS) == 0xD0) ? 1 : -1];
typedef char check_DIRANIM_size[(sizeof(struct DIRANIM) == 0x40) ? 1 : -1];
#endif
#endif
