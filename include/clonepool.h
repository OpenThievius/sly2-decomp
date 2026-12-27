/* SPDX-License-Identifier: GPL-3.0-or-later */
/* CLONEPOOL: the clone pool object of src/new_1c90d0 (ClonePool_AddLoGrfEntry slot 24, ClonePool_RemoveLoGrfEntry slot 23, and the
   lease functions PloLeaseCloneObject, PleaseFindBest, NGradeLease, ... that take it). An LO (an XFM: func_001CA788, its Init, starts it with InitXfm) with the clone set it leases from
   at 0xE0 (cloneset.h: its cpalo objects per clone, its apalo, its axf of leases). Names are ours, from what those functions do.
   C++ only. */
#ifndef SLY2_CLONEPOOL_H
#define SLY2_CLONEPOOL_H
#include "cloneset.h"
#include "xfm.h"

/* CLONEOPTION::kind values that are not the id of an object in the clone's scope */
#define CLONEOPTION_POOL 5 /* the pool itself: the frame and options are applied as the pool is read */
#define CLONEOPTION_SCOPE 6 /* the object of the lease's scope */

/* one of a pool's options, 0x18 bytes (CLONEPOOL::aoption): func_001C9B08 reads each from the stream (S32 kind, S16 class id, a splice
   block's frame, then a U16 byte count and that many bytes), func_001CA7B8 clones each frame */
struct CLONEOPTION {
    /* 0x00 */ s32 kind;            /* the id of the object the option is for, or a CLONEOPTION_ value */
    /* 0x04 */ s32 cid;             /* func_001C9B08: the class the pool must derive from (FIsBasicDerivedFrom) */
    /* 0x08 */ struct CFrame *pframe; /* func_001C9B08 (PframeFromSpliceBlock), func_001CA7B8 (PframeClone) */
    /* 0x0C */ s32 cb;              /* func_001C9B08: bytes of pv */
    /* 0x10 */ void *pv;            /* func_001C9B08: the option's bytes, allocated and read from the stream */
    /* 0x14 */ struct LO *plo;      /* ReleaseLease: the object the option was applied to (PleaseAcquire stores it) */
};

struct CLONEPOOL : XFM {
    /* 0xE0 */ CLONESET *set;      /* every lease function reads it: the set's cpalo, apalo, cclone, icloneFree, axf */
    /* 0xE4 */ s32 fixed;          /* ClonePool_AddLoGrfEntry (queues its callback while 0), NGradeLease's caller PleaseFindBest */
    /* 0xE8 */ CLONELEASE *head;   /* the lease the pool holds now: PleaseFindBest, PloLeased, func_001CB360 (walks it), ClonePool_RemoveLoGrfEntry */
    /* 0xEC */ s32 coption;        /* func_001C9B08 (a U8 from the stream), func_001CA7B8 */
    /* 0xF0 */ CLONEOPTION *aoption; /* func_001C9B08 allocates coption of them, func_001CA7B8 copies them on write */
};

#if defined(__mips__)
SLY2_OFFSET_CHECK(CLONEPOOL, set, 0xE0);
SLY2_OFFSET_CHECK(CLONEPOOL, head, 0xE8);
SLY2_OFFSET_CHECK(CLONEPOOL, coption, 0xEC);
SLY2_OFFSET_CHECK(CLONEPOOL, aoption, 0xF0);
SLY2_SIZE_CHECK(CLONEOPTION, 0x18);
#endif
#endif
