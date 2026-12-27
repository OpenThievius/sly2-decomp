/* SPDX-License-Identifier: GPL-3.0-or-later */
/* STUCK, a hit mark: an effect (rip.h's RIP) held on what was hit. AttachHitMarkEffect makes one, DrawHitMarkEffect draws it where the
   object has carried it. C++ only. */
#ifndef SLY2_HITMARK_H
#define SLY2_HITMARK_H
#include "rip.h"

struct STUCK : RIP {
    /* 0xF0 */ struct XF *anchor; /* the transform its position and rotation are given in */
};
#endif
