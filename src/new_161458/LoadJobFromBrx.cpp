#include "sly2.h"
#include "alloc.h"
#include "job.h"
#include "stackframe.h"
#include "tasktoggle.h"
extern "C" void LoadLoFromBrx(LO *plo, BufferedStream *pbis);
extern "C" void *AllocateBackMemory(ALLOCREQ *);
extern "C" void *PvAllocSwCopyImpl__FiPv(ALLOCREQ *, void *);
extern "C" void SkipBufferedBlock(void *stream);
extern "C" void LoadJobFromBrx(JOB *job, BufferedStream *stream)
{
    char frame[16];
    ALLOCREQ req;
    CStackFrame_Construct(frame);
    ALLOCREQ *preq = &req;
    preq->cb = JOB_ENTRY_MAX * sizeof(TASKTOGGLE);
    preq->cbAlign = 0x10;
    job->atoggle = (TASKTOGGLE *)AllocateBackMemory(preq);
    preq->cb = JOB_ENTRY_MAX * sizeof(ANIMREC);
    preq->cbAlign = 0x10;
    job->aanim = (ANIMREC *)AllocateBackMemory(preq);
    preq->cb = JOB_ENTRY_MAX * sizeof(s32);
    preq->cbAlign = 0x10;
    job->aevFail = (s32 *)AllocateBackMemory(preq);
    preq->cb = JOB_ENTRY_MAX * sizeof(s32);
    preq->cbAlign = 0x10;
    job->aevComplete = (s32 *)AllocateBackMemory(preq);
    LoadLoFromBrx(job, stream);
    preq->cb = job->ctoggle * sizeof(TASKTOGGLE);
    preq->cbAlign = 0x10;
    job->atoggle = (TASKTOGGLE *)PvAllocSwCopyImpl__FiPv(preq, job->atoggle);
    preq->cb = job->canim * sizeof(ANIMREC);
    preq->cbAlign = 0x10;
    job->aanim = (ANIMREC *)PvAllocSwCopyImpl__FiPv(preq, job->aanim);
    preq->cb = job->cevFail * sizeof(s32);
    preq->cbAlign = 0x10;
    job->aevFail = (s32 *)PvAllocSwCopyImpl__FiPv(preq, job->aevFail);
    preq->cb = job->cevComplete * sizeof(s32);
    preq->cbAlign = 0x10;
    job->aevComplete = (s32 *)PvAllocSwCopyImpl__FiPv(preq, job->aevComplete);
    SkipBufferedBlock(stream);
    CStackFrame_Destructor(frame, 2);
}
