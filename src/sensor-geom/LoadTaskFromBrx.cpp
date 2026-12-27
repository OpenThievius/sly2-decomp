// SPDX-License-Identifier: GPL-3.0-or-later
#include "stackframe.h"
struct BufferedStream;
#include "alloc.h"
#include "job.h"
#include "tasktoggle.h"
extern "C" {
struct LO;
void LoadLoFromBrx(LO *plo, BufferedStream *pbis);
void *AllocateBackMemory(ALLOCREQ *);
void *AllocateZeroedFrontMemory(ALLOCREQ *);
void *PvAllocSwCopyImpl__FiPv(ALLOCREQ *, void *);
void *PvAllocSwImpl__Fi(ALLOCREQ *);
int ReadBufferedS32(BufferedStream *);
int ReadBufferedU8(BufferedStream *);
void SkipBufferedBlock(void *stream);
}

// Sets the request's alignment through the pointer the allocator is then given.
static inline ALLOCREQ *Aligned(ALLOCREQ *request)
{
    request->cbAlign = 0x10;
    return request;
}

extern "C" void LoadTaskFromBrx(TASK *task, BufferedStream *stream)
{
    CSTACKFRAME frame;
    ALLOCREQ req;
    CStackFrame_Construct(&frame);
    req.cb = JOB_ENTRY_MAX * sizeof(TASKTOGGLE);
    task->atoggle = (TASKTOGGLE *)AllocateBackMemory(Aligned(&req));
    req.cb = JOB_ENTRY_MAX * sizeof(ANIMREC);
    task->aanim = (ANIMREC *)AllocateBackMemory(Aligned(&req));
    LoadLoFromBrx(task, stream);
    req.cb = task->ctoggle * sizeof(TASKTOGGLE);
    task->atoggle = (TASKTOGGLE *)PvAllocSwCopyImpl__FiPv(Aligned(&req), task->atoggle);
    req.cb = task->canim * sizeof(ANIMREC);
    task->aanim = (ANIMREC *)PvAllocSwCopyImpl__FiPv(Aligned(&req), task->aanim);
    int cprereq = ReadBufferedU8(stream);
    task->cprereq = cprereq;
    req.cb = cprereq * sizeof(TASK *);
    task->aprereq = (TASK **)AllocateZeroedFrontMemory(Aligned(&req));
    req.cb = task->cprereq * sizeof(s32);
    task->aoidPrereq = (s32 *)PvAllocSwImpl__Fi(Aligned(&req));
    for (int i = 0; i < task->cprereq; i++) {
        task->aoidPrereq[i] = ReadBufferedS32(stream);
    }
    int cdep = ReadBufferedU8(stream);
    task->cdep = cdep;
    req.cb = cdep * sizeof(TASK *);
    task->adep = (TASK **)AllocateZeroedFrontMemory(Aligned(&req));
    req.cb = task->cdep * sizeof(s32);
    task->aoidDep = (s32 *)PvAllocSwImpl__Fi(Aligned(&req));
    for (int i = 0; i < task->cdep; i++) {
        task->aoidDep[i] = ReadBufferedS32(stream);
    }
    SkipBufferedBlock(stream);
    CStackFrame_Destructor(&frame, 2);
}
