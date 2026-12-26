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
    char frame[0x10];
    int reqStorage[2];
    CStackFrame_Construct(frame);
    int *req = reqStorage;
    req[0] = 0xE00;
    req[1] = 0x10;
    spawner->points = (GUARDSPAWNPOINT *)AllocateZeroedBackMemory(req);
    req[0] = 0x100;
    req[1] = 0x10;
    spawner->offsets = (QW *)AllocateBackMemory(req);
    req[0] = 0x20;
    req[1] = 0x10;
    spawner->aplo = (LO **)AllocateBackMemory(req);
    AddSpawnerOffset(spawner, g_2a2dd0);
    LoadLoFromBrx(spawner, bis);
    req[0] = spawner->count * 0x1C;
    req[1] = 0x10;
    spawner->points = (GUARDSPAWNPOINT *)PvAllocSwCopyImpl__FiPv(req, spawner->points);
    req[0] = spawner->offsetCount << 4;
    req[1] = 0x10;
    spawner->offsets = (QW *)PvAllocSwCopyImpl__FiPv(req, spawner->offsets);
    void *oldTemplates = spawner->aplo;
    req[0] = 0x20;
    req[1] = 0x10;
    spawner->aplo = (LO **)PvAllocSwCopyImpl__FiPv(req, oldTemplates);
    CStackFrame_Destructor(frame, 2);
}
