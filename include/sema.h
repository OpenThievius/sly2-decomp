/* SPDX-License-Identifier: GPL-3.0-or-later */
/* The parameters of the kernel's CreateSema (the option word is a name in most callers). C and C++. */
#ifndef SLY2_SEMA_H
#define SLY2_SEMA_H
#include "types.h"

typedef struct SEMAPARAM {
    /* 0x00 */ s32 count;
    /* 0x04 */ s32 maxCount;
    /* 0x08 */ s32 initCount;
    /* 0x0C */ s32 waitThreads;
    /* 0x10 */ s32 attributes;
    /* 0x14 */ const char *option;
} SEMAPARAM;

#endif
