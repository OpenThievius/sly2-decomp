/* SPDX-License-Identifier: GPL-3.0-or-later */
/* FOCUSOWNER, the object whose script options PtnfnFromTn and GetTnOffsetScale serve: the first gives the record at 0x118 the options' offsets
   are in, the second reads one word of it. Neither class is recovered. C and C++. */
#ifndef SLY2_FOCUSOWNER_H
#define SLY2_FOCUSOWNER_H
#include "types.h"

struct FOCUS {
    u8 unknown_0x0[0x70];
    /* 0x70 */ f32 ratio; /* GetTnOffsetScale */
};

struct FOCUSOWNER {
    u8 unknown_0x0[0x118];
    /* 0x118 */ struct FOCUS *pfocus;
};
#endif
