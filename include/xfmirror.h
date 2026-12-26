/* SPDX-License-Identifier: GPL-3.0-or-later */
/* XFMIRROR, the record of a transform that follows another one (XF::pxfmirror, xf.h): LoadXfMirrors reads them, UpdateXfMirror moves the
   mirror, CSo_Clone copies them. C and C++. */
#ifndef SLY2_XFMIRROR_H
#define SLY2_XFMIRROR_H
#include "types.h"

struct XF;

struct XFMIRROR {
    /* 0x0 */ struct XF *pxfSource; /* the transform mirrored */
    /* 0x4 */ struct XF *pxfTarget; /* the mirror: its pxfParent's space is the target */
    /* 0x8 */ s32 fPosition;        /* update the position */
    /* 0xC */ s32 fRotation;        /* update the rotation */
};
#endif
