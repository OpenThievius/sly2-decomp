#include "alloc.h"
#include "stackframe.h"
#include "goalpatrol.h"
extern "C" void *AllocateZeroedBackMemory(ALLOCREQ *);
extern "C" void *PvAllocSwCopyImpl__FiPv(ALLOCREQ *, void *);
extern "C" void LoadLoFromBrx(PATH *, void *);
void func_0014A008(PATH *path, void *bis)
{
    char frame[16];
    CStackFrame_Construct(frame);
    ALLOCREQ req;
    ALLOCREQ *preq = &req;
    int align = 0x10;
    preq->cb = 0xC00;
    preq->cbAlign = align;
    path->anode = (PATHNODE *)AllocateZeroedBackMemory(preq);
    LoadLoFromBrx(path, bis);
    preq->cb = path->cnode * 0xC;
    preq->cbAlign = align;
    path->anode = (PATHNODE *)PvAllocSwCopyImpl__FiPv(preq, path->anode);
    CStackFrame_Destructor(frame, 2);
}
