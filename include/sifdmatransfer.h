/* SPDX-License-Identifier: GPL-3.0-or-later */
/* SIFDMATRANSFER, one transfer from the EE's memory to the IOP's as sceSifSetDma takes them, in an array. C and C++. */
#ifndef SLY2_SIFDMATRANSFER_H
#define SLY2_SIFDMATRANSFER_H
#include "types.h"
typedef struct SIFDMATRANSFER {
    /* 0x0 */ void *source;
    /* 0x4 */ void *destination; /* in the IOP's memory */
    /* 0x8 */ s32 size;
    /* 0xC */ s32 attributes;    /* 0x44 for a command packet (_sceSifSendCmd, func_00239198), 0 for data */
} SIFDMATRANSFER;
#endif
