/* SPDX-License-Identifier: GPL-3.0-or-later */
/* The callbacks of the SDK's MPEG decoder: MPEGDEC (mpeg.h) seen as the table of callbacks it starts with, one entry per kind.
   sceMpegAddCallback fills an entry, GetMpegFieldPicture and GetMpegFramePicture call the one of kind 1. C and C++. */
#ifndef SLY2_MPEGCALLBACK_H
#define SLY2_MPEGCALLBACK_H
#include "types.h"
#include "mpeg.h"

/* what a callback is given; only the kind is written by the callers */
typedef struct sceMpegCbData {
    s32 type;
    u8 unknown_0x4[0x1C];
} sceMpegCbData;

typedef struct CallbackEntry {
    /* 0x0 */ s32 (*callback)(void *, sceMpegCbData *, s32);
    /* 0x4 */ s32 argument;
    /* 0x8 */ u32 globalPointer; /* the $gp of the code that registered it */
} CallbackEntry;

typedef struct CallbackTable {
    u8 unknown_0x0[0xC];
    /* 0xC */ CallbackEntry entries[1];
} CallbackTable;
#endif
