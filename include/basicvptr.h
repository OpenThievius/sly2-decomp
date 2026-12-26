/* SPDX-License-Identifier: GPL-3.0-or-later */
/* BASICVPTR, a BASIC (lo.h) as the code that builds one sees it: retail's constructors store the class's table by hand. C and C++. */
#ifndef SLY2_BASICVPTR_H
#define SLY2_BASICVPTR_H
#include "types.h"

struct BASICVPTR {
    /* 0x0 */ s32 pframe;   /* BASIC::pframe, psidebag: the constructors clear them */
    /* 0x4 */ s32 psidebag;
    u8 unknown_0x8[0x4];
    /* 0xC */ void *vtable;
};
#endif
