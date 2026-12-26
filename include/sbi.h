/* SPDX-License-Identifier: GPL-3.0-or-later */
/* SBI, one place where a sphere meets a shape's BSP: CsbiIntersectSphereBsp (retail's mangled name carries the type) fills an array of them.
   The field names are ours. C and C++. */
#ifndef SLY2_SBI_H
#define SLY2_SBI_H
#include "types.h"

struct SBI {
    /* 0x00 */ QW pos;
    /* 0x10 */ QW normal;
    /* 0x20 */ s32 xpk;
    /* 0x24 */ s32 cookie;
};

#if defined(__mips__)
typedef char check_SBI_size[(sizeof(struct SBI) == 0x30) ? 1 : -1];
#endif
#endif
