/* SPDX-License-Identifier: GPL-3.0-or-later */
/* CLONEPOOL: the clone pool object of src/new_1c90d0 (ClonePool_AddLoGrfEntry slot 24, ClonePool_RemoveLoGrfEntry slot 23, and the
   lease functions PloLeaseCloneObject, PleaseFindBest, NGradeLease, ... that take it). An LO (an XFM: ClonePool_Init, its Init, starts it with InitXfm) with the clone set it leases from
   at 0xE0 (cloneset.h: its cpalo objects per clone, its apalo, its axf of leases). Names are ours, from what those functions do.
   C++ only. */
#ifndef SLY2_CLONEPOOL_H
#define SLY2_CLONEPOOL_H
#include "cloneset.h"
#include "xfm.h"

/* CLONEOPTION::kind values that are not the id of an object in the clone's scope */
#define CLONEOPTION_POOL 5 /* the pool itself: the frame and options are applied as the pool is read */
#define CLONEOPTION_SCOPE 6 /* the object of the lease's scope */

/* one of a pool's options, 0x18 bytes (CLONEPOOL::aoption): LoadCloneObjectFromBrx reads each from the stream (S32 kind, S16 class id, a splice
   block's frame, then a U16 byte count and that many bytes), ClonePool_Clone clones each frame */
struct CLONEOPTION {
    /* 0x00 */ s32 kind;            /* the id of the object the option is for, or a CLONEOPTION_ value */
    /* 0x04 */ s32 cid;             /* LoadCloneObjectFromBrx: the class the pool must derive from (FIsBasicDerivedFrom) */
    /* 0x08 */ struct CFrame *pframe; /* LoadCloneObjectFromBrx (PframeFromSpliceBlock), ClonePool_Clone (PframeClone) */
    /* 0x0C */ s32 cb;              /* LoadCloneObjectFromBrx: bytes of pv */
    /* 0x10 */ void *pv;            /* LoadCloneObjectFromBrx: the option's bytes, allocated and read from the stream */
    /* 0x14 */ struct LO *plo;      /* ReleaseLease: the object the option was applied to (PleaseAcquire stores it) */
};

struct CLONEPOOL : XFM {
    /* 0xE0 */ CLONESET *set;      /* every lease function reads it: the set's cpalo, apalo, cclone, icloneFree, axf */
    /* 0xE4 */ s32 fixed;          /* ClonePool_AddLoGrfEntry (queues its callback while 0), NGradeLease's caller PleaseFindBest */
    /* 0xE8 */ CLONELEASE *head;   /* the lease the pool holds now: PleaseFindBest, PloLeased, RefClonePoolLeasedObjects (walks it), ClonePool_RemoveLoGrfEntry */
    /* 0xEC */ s32 coption;        /* LoadCloneObjectFromBrx (a U8 from the stream), ClonePool_Clone */
    /* 0xF0 */ CLONEOPTION *aoption; /* LoadCloneObjectFromBrx allocates coption of them, ClonePool_Clone copies them on write */
};

#if defined(__mips__)
SLY2_OFFSET_CHECK(CLONEPOOL, set, 0xE0);
SLY2_OFFSET_CHECK(CLONEPOOL, head, 0xE8);
SLY2_OFFSET_CHECK(CLONEPOOL, coption, 0xEC);
SLY2_OFFSET_CHECK(CLONEPOOL, aoption, 0xF0);
SLY2_SIZE_CHECK(CLONEOPTION, 0x18);
#endif
#endif
