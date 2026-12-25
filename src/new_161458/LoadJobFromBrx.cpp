#include "sly2.h"
#include "alloc.h"
#include "job.h"
#include "stackframe.h"
struct CBIS;
extern "C" void LoadLoFromBrx(JOB *, CBIS *);
extern "C" void *AllocateBackMemory(ALLOCREQ *);
extern "C" void *PvAllocSwCopyImpl__FiPv(ALLOCREQ *, void *);
extern "C" void SkipBufferedBlock(CBIS *);
void LoadJobFromBrx(JOB *job, CBIS *stream)
{
    char frame[16];
    ALLOCREQ req;
    int align = 0x10;
    int size80 = 0x80;
    CStackFrame_Construct(frame);
    ALLOCREQ *preq = &req;
    preq->cb = 0x200;
    preq->cbAlign = align;
    job->atoggle = AllocateBackMemory(preq);
    preq->cb = 0x300;
    preq->cbAlign = align;
    job->aanim = AllocateBackMemory(preq);
    preq->cb = size80;
    preq->cbAlign = align;
    job->aevFail = (s32 *)AllocateBackMemory(preq);
    preq->cb = size80;
    preq->cbAlign = align;
    job->aevComplete = (s32 *)AllocateBackMemory(preq);
    LoadLoFromBrx(job, stream);
    preq->cb = job->ctoggle << 4;
    preq->cbAlign = align;
    job->atoggle = PvAllocSwCopyImpl__FiPv(preq, job->atoggle);
    preq->cb = job->canim * 0x18;
    preq->cbAlign = align;
    job->aanim = PvAllocSwCopyImpl__FiPv(preq, job->aanim);
    preq->cb = job->cevFail << 2;
    preq->cbAlign = align;
    job->aevFail = (s32 *)PvAllocSwCopyImpl__FiPv(preq, job->aevFail);
    preq->cb = job->cevComplete << 2;
    preq->cbAlign = align;
    job->aevComplete = (s32 *)PvAllocSwCopyImpl__FiPv(preq, job->aevComplete);
    SkipBufferedBlock(stream);
    CStackFrame_Destructor(frame, 2);
}
