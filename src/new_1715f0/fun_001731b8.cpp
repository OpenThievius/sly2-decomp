#include "sly2.h"
#include "stackframe.h"
#include "guardspawner.h"
extern "C" QW g_2a2dd0;
extern "C" void *AllocateBackMemory(void *);
extern "C" void *AllocateZeroedBackMemory(void *);
extern "C" void *PvAllocSwCopyImpl__FiPv(void *, void *);
extern "C" void AddSpawnerOffset(GUARDSPAWNER *, QW);
extern "C" void LoadLoFromBrx(GUARDSPAWNER *, void *);
extern "C" void func_001731B8(GUARDSPAWNER *spawner, void *bis)
{
    CSTACKFRAME frame;
    int reqStorage[2];
    CStackFrame_Construct(&frame);
    int *req = reqStorage;
    req[0] = 128 * sizeof(GUARDSPAWNPOINT);
    req[1] = 0x10;
    spawner->points = (GUARDSPAWNPOINT *)AllocateZeroedBackMemory(req);
    req[0] = 16 * sizeof(QW);
    req[1] = 0x10;
    spawner->offsets = (QW *)AllocateBackMemory(req);
    req[0] = 8 * sizeof(LO *);
    req[1] = 0x10;
    spawner->aplo = (LO **)AllocateBackMemory(req);
    AddSpawnerOffset(spawner, g_2a2dd0);
    LoadLoFromBrx(spawner, bis);
    req[0] = spawner->count * sizeof(GUARDSPAWNPOINT);
    req[1] = 0x10;
    spawner->points = (GUARDSPAWNPOINT *)PvAllocSwCopyImpl__FiPv(req, spawner->points);
    req[0] = spawner->offsetCount * sizeof(QW);
    req[1] = 0x10;
    spawner->offsets = (QW *)PvAllocSwCopyImpl__FiPv(req, spawner->offsets);
    void *aploOld = spawner->aplo;
    req[0] = 8 * sizeof(LO *);
    req[1] = 0x10;
    spawner->aplo = (LO **)PvAllocSwCopyImpl__FiPv(req, aploOld);
    CStackFrame_Destructor(&frame, 2);
}
