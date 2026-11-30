/* SPDX-License-Identifier: GPL-3.0-or-later */
/* ZPR, the allocator of the GS's local memory in blocks (BlendDisplayOnBufferMismatch_file.cpp: InitZpr, FlushZprPage, AllocZpr, 0x170548):
   a cursor in blocks (cur, which AllocZpr advances), eight free lists by size class (free[n] holds chunks of 2^(n-1) + 1 to 2^n blocks,
   ICeilLog2 of the size), and a pool of 128 chunks the lists link. A function that needs one on its stack (InitFonts, AllocSwBuffers)
   declares a ZPR, never a buffer of its size: it holds pointers, so a host's is larger than retail's 0x630 bytes. C and C++. */
#ifndef SLY2_ZPR_H
#define SLY2_ZPR_H
#include "types.h"

struct LO;

/* a run of free blocks [start, end), linked into the free list of its size class */
struct CHUNK {
    /* 0x0 */ s32 start;
    /* 0x4 */ s32 end;
    /* 0x8 */ struct CHUNK *next;
};

struct ZPR {
    /* 0x00 */ s32 field_0x0;           /* InitZpr stores the first block here and in cur */
    /* 0x04 */ s32 cur;                 /* the next unused block: FlushZprPage rounds it up to a page of 0x80, AllocZpr advances it */
    /* 0x08 */ struct LO *field_0x8;    /* InitZpr's third argument */
    /* 0x0C */ struct CHUNK *free[8];   /* free lists by size class */
    /* 0x2C */ s32 count;               /* chunks used from the pool */
    /* 0x30 */ struct CHUNK chunks[128];
};

#if defined(__mips__)
typedef char check_CHUNK_size[(sizeof(struct CHUNK) == 0xC) ? 1 : -1];
typedef char check_ZPR_size[(sizeof(struct ZPR) == 0x630) ? 1 : -1];
#endif
#endif
