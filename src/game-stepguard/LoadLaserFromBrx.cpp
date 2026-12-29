#include "sly2.h"
#include "alloc.h"
#include "laser.h"
#include "stackframe.h"
extern "C" void *AllocateZeroedBackMemory(ALLOCREQ *);
extern "C" void CSo_LoadFromBrx(SO *pso, BufferedStream *pbis);
extern "C" void *PvAllocSwCopyImpl__FiPv(ALLOCREQ *, void *);
extern "C" void LoadLaserFromBrx(LASER *laser, BufferedStream *bis)
{
    CSTACKFRAME frame;
    CStackFrame_Construct(&frame);
    ALLOCREQ req;
    ALLOCREQ *preq = &req;
    preq->cb = 64 * sizeof(BEAM);
    preq->cbAlign = 0x10;
    laser->abeam = (BEAM *)AllocateZeroedBackMemory(preq);
    CSo_LoadFromBrx(laser, bis);
    preq->cb = laser->cbeam * sizeof(BEAM);
    preq->cbAlign = 0x10;
    laser->abeam = (BEAM *)PvAllocSwCopyImpl__FiPv(preq, laser->abeam);
    CStackFrame_Destructor(&frame, 2);
}
