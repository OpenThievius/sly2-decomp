/* SPDX-License-Identifier: GPL-3.0-or-later */
/* EOPID, an option record: what the Splice option `optid` of a class reads, writes and loads. Retail's records are 0x28 bytes, one after
   the other in .data from 0x2AC880 (src/data/brx.cpp); the classes' SPLOPT tables (splopt.h, src/rodata/start.cpp and spliceobj.cpp)
   point at them, PeopidFind returns one. Each reader names only what it reads, so the matched readers keep their own views under
   `__mips__`; this is the shared record their host branches and the host form of brx.cpp use:

   - RefGetPeopid (0x1FFD98): grf 1, a method: it keeps the plain function at 0x10 and the count at 0x18; grf 2: the value at the object
     plus the offset at 0x8; else it calls the PMF at 0x8 (the getter).
   - RefSetPeopid (0x200598): grf 0x10: the value at the object plus the offset at 0x10; else it calls the PMF at 0x10 (the setter).
   - LoadOptionFromBrx (0x13E818, not matched): grf 0x401 calls a plain function with the loaded arguments, the one at 0x8 with 0x400,
     else the one at 0x10, the count at 0x18; grf 0x90 stores at the object plus the offset at 0x18; else it calls the PMF at 0x10, or
     the one at 0x18 with grf 0x100.
   - All three: grf 0x2000 first calls the PMF at 0x20 with 1 and works on the object it returns.

   Retail stores an offset or a count in the low word of an 8-byte slot (the high word is 0) and a plain function the same way. A PMF is
   8 bytes on the PS2, so the record is 0x28 there; on a host a PMF is 16 bytes and the record is longer, and a virtual PMF (index not
   -1) names a retail vtable slot a host does not have: the host records name a plain-function thunk instead (brx.cpp). */
#ifndef SLY2_EOPID_H
#define SLY2_EOPID_H
#include "types.h"
#include "pmf.h"

typedef struct EOPID {
    /* 0x00 */ s32 otyp;     /* the value's type (OTYP): 0 bool, 1 float, 2 vector, 4 matrix, ...; 0x1000 an int, 0x2000 an object */
    /* 0x04 */ s32 grfeopid; /* the bits above */
    /* 0x08 */ union {
        PMF pmfGet;          /* RefGetPeopid calls it */
        s32 ibGet;           /* grf 2: RefGetPeopid reads the value at the object plus this */
        void (*pfnLoad)();   /* grf 0x401 with 0x400: LoadOptionFromBrx calls it (a RefCall function: object, count, arguments) */
    } get;
    /* 0x10 */ union {
        PMF pmfSet;          /* RefSetPeopid and LoadOptionFromBrx call it */
        s32 ibSet;           /* grf 0x10: RefSetPeopid writes the value at the object plus this */
        void (*pfnMethod)(); /* grf 1: the method RefGetPeopid hands on (a RefCall function), and LoadOptionFromBrx's without 0x400 */
    } set;
    /* 0x18 */ union {
        PMF pmfLoad;         /* grf 0x100: LoadOptionFromBrx calls it instead of the setter */
        s32 ibLoad;          /* grf 0x90: LoadOptionFromBrx stores the loaded value at the object plus this */
        s32 cArg;            /* grf 1 and 0x401: the method's argument count */
    } load;
    /* 0x20 */ PMF pmfTarget; /* grf 0x2000: called with 1, it returns the object the option is on */
} EOPID;

#ifdef __mips__
typedef char check_EOPID_size[(sizeof(EOPID) == 0x28) ? 1 : -1];
#else
/* A host calls a PMF record only when it is a plain function (index -1); a virtual one names a retail vtable slot and traps. The caller
   casts the function to its signature and passes the object plus delta: `((R (*)(void *, A))PfnFromPmf(&pmf))(PvThisFromPmf(&pmf, pv), a)`. */
static inline void (*PfnFromPmf(const PMF *ppmf))()
{
    if (ppmf->index != -1)
        __builtin_trap();
    return ppmf->pfn_or_delta2.pfn;
}
static inline void *PvThisFromPmf(const PMF *ppmf, void *pv) { return (char *)pv + ppmf->delta; }
/* grf 0x2000: the object the option is on, from the PMF at 0x20 called with 1. */
static inline void *PvTargetFromEopid(const EOPID *peopid, void *pv)
{
    return ((void *(*)(void *, int))PfnFromPmf(&peopid->pmfTarget))(PvThisFromPmf(&peopid->pmfTarget, pv), 1);
}
#endif

#endif
