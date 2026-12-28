/* SPDX-License-Identifier: GPL-3.0-or-later */
/* PLOARRAY, the growable array of object pointers that LoadSwObjectsFromBrx and LoadPloarrayFromBrx fill (InitPloarray 0x13F888,
   AppendPloarray 0x13F8A8). In retail it is a flat object: the vtable pointer at 0 (table 0x2CBE50, slot 1 AppendPloarray), then the
   capacity, the count and the array. On a host the objects are 8 bytes wide, so the array holds LO * and its size is a count times
   sizeof(LO *); a host object is built as the class (placement new in InitPloarray), never through the flat view. C++ only. */
#ifndef SLY2_PLOARRAY_H
#define SLY2_PLOARRAY_H
#include "lo.h"
#include "sly2.h"

/* what LoadSwObjectsFromBrx hands each new object to: slot 1 takes the objects (PLOARRAY's is AppendPloarray, CCloneSink's is 0x13FA30) */
class CPloSink {
public:
    virtual void Append(int cplo, LO **aplo) SLY2_HOST_TRAP
};

#ifdef __mips__
struct PLOARRAY {
    /* 0x0 */ void *field_0x0;      /* InitPloarray sets retail's 0x2CBE50 */
    /* 0x4 */ s32 cploMax;
    /* 0x8 */ s32 cplo;
    /* 0xC */ LO **aplo;
};
SLY2_SIZE_CHECK(PLOARRAY, 0x10);
#else
struct PLOARRAY;
extern "C" void AppendPloarray(PLOARRAY *pploarray, int cplo, LO **aplo);

struct PLOARRAY : CPloSink {
    s32 cploMax;
    s32 cplo;
    LO **aplo;
    PLOARRAY() : cploMax(0), cplo(0), aplo(0) {}
    virtual void Append(int cploNew, LO **aploNew) { AppendPloarray(this, cploNew, aploNew); }
};
#endif

#ifdef __cplusplus
/* Functions that several sources call. */
extern "C" {
PLOARRAY *InitPloarray(PLOARRAY *pploarray);
}
#endif

#endif
