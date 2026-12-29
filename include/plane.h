/* SPDX-License-Identifier: GPL-3.0-or-later */
/* PLANE, a plane as one quadword, and PLANELIST, the planes that hold Sly on a surface: Spire_ClearPlaneList clears the count, Spire_AddEdgePlanes adds
   the planes of the edges near him and PosPushOutOfPlanes pushes a velocity out of them. UpdateJtSurfaceWalk keeps one on its stack. The
   names are ours. C and C++. */
#ifndef SLY2_PLANE_H
#define SLY2_PLANE_H
#include "types.h"
#include "vec.h"

union PLANE {
    QW normal;           /* the unit normal, the distance along it in w (SetPlane writes the normal, then w) */
    struct VECTOR parts;
};
struct PLANELIST {
    /* 0x00 */ s32 cplane;
    u8 unknown_0x4[0xC];
    /* 0x10 */ union PLANE aplane[8]; /* UpdateJtSurfaceWalk has room for eight */
};

#if defined(__mips__)
typedef char check_PLANELIST_size[(sizeof(struct PLANELIST) == 0x90) ? 1 : -1];
#endif
#endif
