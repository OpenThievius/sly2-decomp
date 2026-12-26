/* SPDX-License-Identifier: GPL-3.0-or-later */
/* The memory card library's side of its RPC, one client and one request block shared by its calls (sceMcInit, sceMcOpen, sceMcGetDir and
   the others). C and C++; the request block, C++ only. */
#ifndef SLY2_MCCLIENT_H
#define SLY2_MCCLIENT_H
#include "types.h"

struct MCCLIENT {
    u8 unknown_0x0[0x24];
    /* 0x24 */ s32 server; /* 0 until sceMcInit has bound the client: every call tests it */
    u8 unknown_0x28[0x1C];
};

#ifdef __cplusplus
struct MCCOMMAND {
    /* 0x00 */ s32 port;
    /* 0x04 */ s32 slot;
    union {
        /* 0x08 */ s32 flags;  /* sceMcOpen, sceMcDelete, sceMcGetEntSpace */
        /* 0x08 */ s32 offset; /* sceMcGetDir */
    };
    /* 0x0C */ s32 maxEntries; /* sceMcGetDir */
    /* 0x10 */ void *table;    /* sceMcGetDir */
    /* 0x14 */ char name[0x400];
};
#endif

#if defined(__mips__)
typedef char check_MCCLIENT_size[(sizeof(struct MCCLIENT) == 0x44) ? 1 : -1];
#endif
#endif
