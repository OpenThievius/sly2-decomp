/* SPDX-License-Identifier: GPL-3.0-or-later */
/* The world's two small pools of 12-byte records, SW::adcb and SW::aoptset (sw.h; the C view swview.h has them too):
   DCB, an object callback (PdcbAllocSw hands one out; an LO's pdcb is the head of its chain: PdcbAllocLo links one in,
   FlushLoDeferredCallbacks runs them), and OPTSET, an entry of the option-set pool (PoptsetAllocSw hands one out; func_0013E818 fills it,
   below). C and C++. */
#ifndef SLY2_DCB_H
#define SLY2_DCB_H
#include "types.h"

struct LO;

struct DCB {
    /* 0x0 */ void (*pfn)(struct LO *plo, void *pv);
    /* 0x4 */ void *pv;
    /* 0x8 */ struct DCB *pdcbNext;
};

/* An option-set entry takes one of two forms that share the oid, both filled by LoadOptionFromBrx: the store form (grf 0x80: the oid
   and the offset of the object field, run by DcbSetOptionPlo) and the call form (grf 0x100: the oid and the setter as a PMF from 0x4,
   run by DcbCallOptionPlo), which on the PS2 fills the word at 0x8 too. On a host a PMF is 16 bytes and 8-aligned: the host entry holds
   both forms, the offset at 0x4 and the PMF at 0x8 (DcbCallOptionPlo's host ARGS), so PoptsetAllocSw steps by a size that fits the call
   form. OPTSET_SIZE is the entry's size for the pool's allocation (LoadSwFromBrx: 0x400 entries). */
#ifdef __mips__
struct OPTSET {
    /* 0x0 */ s32 oid;
    /* 0x4 */ s32 ib;
    u8 unknown_0x8[0x4];
};
#define OPTSET_SIZE 0xC
typedef char check_OPTSET_size[(sizeof(struct OPTSET) == OPTSET_SIZE) ? 1 : -1];
#else
#include "pmf.h"
struct OPTSET {
    s32 oid;
    s32 ib;  /* the store form */
    PMF pmf; /* the call form */
};
#define OPTSET_SIZE ((int)sizeof(struct OPTSET))
#endif
#endif
