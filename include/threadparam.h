/* SPDX-License-Identifier: GPL-3.0-or-later */
/* THREADPARAM, what the kernel's CreateThread reads: StartBackgroundJob and InitLoadingLogoThread clear it, then set the entry point, the stack
   and its size, the global pointer and the priority. C and C++. */
#ifndef SLY2_THREADPARAM_H
#define SLY2_THREADPARAM_H
#include "types.h"

struct THREADPARAM {
    /* 0x00 */ s32 status;       /* cleared by both */
    /* 0x04 */ void *entry;
    /* 0x08 */ void *stack;
    /* 0x0C */ s32 stackSize;
    /* 0x10 */ void *globalPointer;
    /* 0x14 */ s32 priority;
    u8 unknown_0x18[0x18];
};
#ifdef __mips__
typedef char check_THREADPARAM_size[(sizeof(struct THREADPARAM) == 0x30) ? 1 : -1];
#endif
#endif
