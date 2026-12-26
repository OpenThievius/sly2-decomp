/* SPDX-License-Identifier: GPL-3.0-or-later */
/* SAFEPT, a safe point the player can be warped to (0x20 bytes). FindBestSafePoint fills one; WarpJtToSafePoint takes one, or finds
   the best when given none, and copies its two quadwords into the JT (jt.h field_0x490, field_0x4A0); WarpJtToPoint and the
   warp-JT sequence step of AddJsgContext_file build one on the stack, cleared with memset. */
#ifndef SLY2_SAFEPT_H
#define SLY2_SAFEPT_H
#include "types.h"
#include "lo.h" /* SLY2_SIZE_CHECK */

struct LO;
struct GEOM;
struct MEMBER;
struct JT;
struct SAFEPT {
    /* 0x00 */ struct LO *plo;         /* the object the point is on: WarpJtToSafePoint tests its class (FIsBasicDerivedFrom) */
    /* 0x04 */ struct MEMBER *pmember; /* AddJsgContext_file sets it from PmemberFromLo; WarpJtToSafePoint tests it against 0 */
    /* 0x08 */ struct GEOM *pgeom;     /* AddSafePointOnGeom; RemoveSafePoints drops the points of a geom */
    /* 0x0C */ f32 tStamp;             /* AddSafePointOnMember, AddSafePointOnGeom: the clock */
    union {
        /* 0x10 */ QW pos;             /* where the player lands */
        /* 0x10 */ f32 parameter;      /* AddSafePointOnMember: the place along the member */
    };
};
/* the safe points of a player, the latest first (JT::PvPart9E0()) */
struct SAFEPTLIST {
    /* 0x00 */ struct JT *pjt;         /* FindBestSafePoint */
    /* 0x04 */ s32 count;              /* AddSafePointOnMember, AddSafePointOnGeom: at most 0x20 */
    u8 unknown_0x8[0x8];
    /* 0x10 */ struct SAFEPT items[0x20];
};

#if defined(__mips__)
SLY2_SIZE_CHECK(SAFEPT, 0x20);
#endif
#endif
