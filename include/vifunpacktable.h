/* SPDX-License-Identifier: GPL-3.0-or-later */
/* VIFUNPACKTABLE: the shader list CqwUnpackShdPart and UnpackShdPartVector index (8-byte entries at 0x20; our names, from what the two read). */
#ifndef SLY2_VIFUNPACKTABLE_H
#define SLY2_VIFUNPACKTABLE_H
#include "types.h"

struct VIFUNPACKDATA {
    u8 unknown_0x0[0x30];
    /* 0x30 */ s128 qw; /* UnpackShdPartVector unpacks this quadword */
};

struct VIFUNPACKENTRY {
    /* 0x0 */ s32 count;          /* CqwUnpackShdPart passes it as AddVifUnpack's count */
    /* 0x4 */ VIFUNPACKDATA *pdata; /* CqwUnpackShdPart passes it on, UnpackShdPartVector reads 0x30 of it */
};

struct VIFUNPACKTABLE {
    u8 unknown_0x0[0x20];
    /* 0x20 */ VIFUNPACKENTRY *aentry; /* both functions index it */
};
#endif
