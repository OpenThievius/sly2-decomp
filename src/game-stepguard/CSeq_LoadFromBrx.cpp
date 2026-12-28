#include "alloc.h"
#include "jsg.h"
#include "stackframe.h"
extern "C" {
void *AllocateBackMemory(ALLOCREQ *);
void *PvAllocSwImpl__Fi(ALLOCREQ *);
void CopyAb__FPvT0Ui(void *, void *, unsigned);
void LoadLoFromBrx(LO *plo, BufferedStream *pbis);
}

extern "C" void CSeq_LoadFromBrx(JSG *pjsg, BufferedStream *pbis)
{
    CSTACKFRAME frame;
    CStackFrame_Construct(&frame);
    ALLOCREQ req;
    ALLOCREQ *preq = &req;
    preq->cb = CJSGE_LOAD_MAX * CB_JSGE;
    preq->cbAlign = 0x10;
    pjsg->ajsge = AllocateBackMemory(preq);
    AddJsgContext(pjsg, -1);
    pjsg->fPendingCut = 1;
    LoadLoFromBrx(pjsg, pbis);

    void *ajsgeLoad = pjsg->ajsge;
    int capacity = pjsg->cjsgeMax;
    if (pjsg->cjsge >= capacity)
        capacity = pjsg->cjsge;
    pjsg->cjsgeMax = capacity + 1;
    preq->cb = (capacity + 1) * CB_JSGE;
    preq->cbAlign = 0x10;
    void *ajsge = PvAllocSwImpl__Fi(preq);
    pjsg->ajsge = ajsge;
    CopyAb__FPvT0Ui(ajsge, ajsgeLoad, pjsg->cjsge * CB_JSGE);
    CStackFrame_Destructor(&frame, 2);
}
