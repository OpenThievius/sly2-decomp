/* SPDX-License-Identifier: GPL-3.0-or-later */
/* BSPZONE, a convex-volume zone: class 0x105 of CploFindSwObjectsByClass, an XFM (xfm.h, 0xE0 bytes) with a point-in-BSP test and an
   inside state. InitBspzone starts it, LoadBspzoneFromBrx loads it, CheckBspzonePoint tests a point against it and SetBspzoneState changes its
   state; the camera manager ranks the zones the camera may be in (UpdateCmBspzone, CompareBspzones) and follows the first one
   (bevy_camera_cm_14e148). Two files read it: the two agree on 0xE0, 0x110 and 0x114. C++ only. */
#ifndef SLY2_BSPZONE_H
#define SLY2_BSPZONE_H
#include "types.h"
#include "xfm.h"

#define CID_BSPZONE 0x105 /* BSPZONE's class (CploFindSwObjectsByClass) */

struct CBSP;

struct BSPC {
    u8 unknown_0x0[0xC];
    /* 0xC */ struct CBSP *pcbsp;  /* CheckBspzonePoint asks it whether a point is inside */
};

struct BSPZONE : XFM {
    /* 0xE0 */ u32 grf;            /* LoadBspzoneFromBrx reads it from the file (U32Read); bevy_camera_cm_14e148 copies it into CM::field_0x14 */
    /* 0xE4 */ s32 field_0xE4;     /* CompareBspzones: the second key, larger first (LoadBspzoneFromBrx skips it: a gap there) */
    /* 0xE8 */ struct BSPC bspc;   /* LoadBspzoneFromBrx reads it (ReadBspc against geom) */
    /* 0xF8 */ u8 geom[0x18];      /* LoadBspzoneFromBrx reads it (ReadGeom); the size is the gap up to state */
    /* 0x110 */ s32 state;         /* InitBspzone sets -1; SetBspzoneState sets 0 or 1 (inside); CompareBspzones's first key (larger first),
                                      UpdateCmBspzone takes the first zone only when it is 1 */
    /* 0x114 */ f32 tState;        /* the clock time of the last change of state; CompareBspzones's third key (smaller first) */
    u8 unknown_0x118[0x8];         /* 0x120 bytes: CompareBspzones's last key is the pointers' difference, divided by 0x120 */
};

#if defined(__mips__)
SLY2_SIZE_CHECK(BSPZONE, 0x120);
SLY2_OFFSET_CHECK(BSPZONE, state, 0x110);
#endif
#endif
