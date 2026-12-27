/* SPDX-License-Identifier: GPL-3.0-or-later */
/* SBI, one place where a sphere meets a shape's BSP: CsbiIntersectSphereBsp (retail's mangled name carries the type) fills an array of them.
   The field names are ours. C and C++. */
#ifndef SLY2_SBI_H
#define SLY2_SBI_H
#include "types.h"

struct GEOMSURF;
struct GEOMEDGE;

struct SBI {
    /* 0x00 */ QW pos;
    /* 0x10 */ QW normal;
    /* 0x20 */ s32 xpk;
    union {                                  /* 0x24: the feature that was hit, by xpk */
        /* 0x24 */ s32 cookie;               /* the word, as it goes on to PxpAdd */
        /* 0x24 */ struct GEOMSURF *psurf;   /* a face */
        /* 0x24 */ struct GEOMEDGE *pedge;   /* an edge */
        /* 0x24 */ QW *ppos;                 /* a vertex */
    };
};

#if defined(__mips__)
typedef char check_SBI_size[(sizeof(struct SBI) == 0x30) ? 1 : -1];
#endif
#endif
