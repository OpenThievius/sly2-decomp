/* SPDX-License-Identifier: GPL-3.0-or-later */
/* DRAWENTRY, a record of the frame's draw list: AddDrawEntry takes the next one of the 0x2000 at g_adrawentry (g_pdrawentryNext points at the first
   free one) and RenderGlobsetTree takes them itself; the list is sorted before it is drawn. The movie drawing functions fill it too. C and C++. */
#ifndef SLY2_DRAWENTRY_H
#define SLY2_DRAWENTRY_H
#include "types.h"

struct DRAWENTRY {
    /* 0x0 */ s32 kind;       /* RenderGlobsetTree: the render tree entry's record kind, 5 or 6 for a faded one; DrawBlipg: 0xC; 0x15: a VU1 packet */
    /* 0x4 */ f32 zSort;      /* RenderGlobsetTree: the squared distance to the camera; a blot: its order shifted left by 18, plus the character's place */
    /* 0x8 */ u32 *pqwPacket; /* RenderGlobsetTree, DrawBlipg: the DMA chain (a VU1 packet: its physical address); AddDrawEntry clears it and the next */
    /* 0xC */ s32 nExtra;     /* RenderGlobsetTree: a second chain's address (a blot: a second packet), or 0 */
};
#endif
