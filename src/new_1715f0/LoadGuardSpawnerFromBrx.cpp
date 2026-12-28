#include "sly2.h"
#include "stackframe.h"
#include "guardspawner.h"
#include "alloc.h"
extern "C" QW g_2a2dd0;
extern "C" void *AllocateBackMemory(ALLOCREQ *request);
extern "C" void *AllocateZeroedBackMemory(ALLOCREQ *request);
extern "C" void *PvAllocSwCopyImpl__FiPv(ALLOCREQ *request, void *source);
extern "C" void AddSpawnerOffset(GUARDSPAWNER *, QW);
extern "C" void LoadLoFromBrx(LO *plo, BufferedStream *pbis);
extern "C" void LoadGuardSpawnerFromBrx(GUARDSPAWNER *spawner, void *bis)
{
    CSTACKFRAME frame;
    ALLOCREQ reqStorage;
    CStackFrame_Construct(&frame);
    ALLOCREQ *req = &reqStorage;
    req->cb = 128 * sizeof(GUARDSPAWNPOINT);
    req->cbAlign = 0x10;
    spawner->points = (GUARDSPAWNPOINT *)AllocateZeroedBackMemory(req);
    req->cb = 16 * sizeof(QW);
    req->cbAlign = 0x10;
    spawner->offsets = (QW *)AllocateBackMemory(req);
    req->cb = 8 * sizeof(LO *);
    req->cbAlign = 0x10;
    spawner->aplo = (LO **)AllocateBackMemory(req);
    AddSpawnerOffset(spawner, g_2a2dd0);
    LoadLoFromBrx(spawner, (BufferedStream *)bis);
    req->cb = spawner->count * sizeof(GUARDSPAWNPOINT);
    req->cbAlign = 0x10;
    spawner->points = (GUARDSPAWNPOINT *)PvAllocSwCopyImpl__FiPv(req, spawner->points);
    req->cb = spawner->offsetCount * sizeof(QW);
    req->cbAlign = 0x10;
    spawner->offsets = (QW *)PvAllocSwCopyImpl__FiPv(req, spawner->offsets);
    void *aploOld = spawner->aplo;
    req->cb = 8 * sizeof(LO *);
    req->cbAlign = 0x10;
    spawner->aplo = (LO **)PvAllocSwCopyImpl__FiPv(req, aploOld);
    CStackFrame_Destructor(&frame, 2);
}
