/* SPDX-License-Identifier: GPL-3.0-or-later */
/* What the float functions of the maths library hand to matherr when an argument is out of their range (acosf, asinf, atan2f, fmodf, logf,
   PowF, sqrtf). C and C++. */
#ifndef SLY2_MATHEXCEPTION_H
#define SLY2_MATHEXCEPTION_H
#include "types.h"

struct MATHEXCEPTION {
    /* 0x00 */ s32 type;
    /* 0x04 */ const char *name; /* the function's */
    /* 0x08 */ double firstArgument;
    /* 0x10 */ double secondArgument;
    /* 0x18 */ double returnValue; /* what the function returns; matherr may change it */
    /* 0x20 */ s32 errorNumber;
};
#endif
