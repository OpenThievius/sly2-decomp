#include "alloc.h"
#include "stackframe.h"
#include "goalpatrol.h"
extern "C" void *AllocateZeroedBackMemory(ALLOCREQ *);
extern "C" void *PvAllocSwCopyImpl__FiPv(ALLOCREQ *, void *);
extern "C" void LoadLoFromBrx(PATH *, void *);
extern "C" void LoadPathFromBrx(PATH *ppath, void *pbis)
{
    CSTACKFRAME frame;
    CStackFrame_Construct(&frame);
    ALLOCREQ req;
    ALLOCREQ *preq = &req;
    preq->cb = CPATHNODE_MAX * sizeof(PATHNODE);
    preq->cbAlign = 0x10;
    ppath->anode = (PATHNODE *)AllocateZeroedBackMemory(preq);
    LoadLoFromBrx(ppath, pbis);
    preq->cb = ppath->cnode * sizeof(PATHNODE);
    preq->cbAlign = 0x10;
    ppath->anode = (PATHNODE *)PvAllocSwCopyImpl__FiPv(preq, ppath->anode);
    CStackFrame_Destructor(&frame, 2);
}
