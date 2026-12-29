/* SPDX-License-Identifier: GPL-3.0-or-later */
/* RO, the 0x30-byte render options block an SO points at (SO::field_0x134, counted) and the render functions pass down; RenderSoAll copies it
   whole. C and C++. */
#ifndef SLY2_RO_H
#define SLY2_RO_H
#include "types.h"

struct RO {
    union {
        s32 field_0x0;
        struct SO *psoOwner;       /* the object UpdateSoRo made it for */
    };
    /* 0x04 */ QW *ppos;           /* where the object is, in the space of the matrix given */
    /* 0x08 */ s32 count;          /* the objects that share it: ReleaseSoRoHierarchy frees it on the last */
    /* 0x0C */ s32 field_0xC;      /* RefreshSoRenderOptions: brought up to the world's field_0x3D60 after BuildObjectLightPacket */
    /* 0x10 */ f32 uLight;         /* 0: no lights */
    /* 0x14 */ s32 cqwLight;
    /* 0x18 */ u32 *pwLight;
    /* 0x1C */ f32 radiusShadow;   /* 0: no shadow */
    /* 0x20 */ f32 sShadow;        /* how far behind the object the shadow reaches */
    /* 0x24 */ u32 *pwShadow;
    /* 0x28 */ s32 cqwShadow;
    /* 0x2C */ u32 *pwShadowStart;
};
#ifdef __mips__
typedef char check_RO_size[(sizeof(struct RO) == 0x30) ? 1 : -1];
#endif
#endif
