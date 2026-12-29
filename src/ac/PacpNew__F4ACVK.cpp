#include "sly2.h"
#include "alloc.h"
extern "C" void *AllocateZeroedFrontMemory(ALLOCREQ *);
extern "C" char D_002CA8A0;
extern "C" char g_vtableAcgb;
extern "C" char g_vtableExplo;

void *PacpNew__F4ACVK(int acvk)
{
    ALLOCREQ allocreq;
    void **pobject;
    switch (acvk) {
    case 0:
        allocreq.cb = 8;
        allocreq.cbAlign = 0x10;
        pobject = (void **)AllocateZeroedFrontMemory(&allocreq);
        *pobject = &D_002CA8A0;
        return pobject;
    case 1:
        allocreq.cb = 0xC;
        allocreq.cbAlign = 0x10;
        pobject = (void **)AllocateZeroedFrontMemory(&allocreq);
        *pobject = &g_vtableAcgb;
        return pobject;
    case 2:
        allocreq.cb = 0x14;
        allocreq.cbAlign = 0x10;
        pobject = (void **)AllocateZeroedFrontMemory(&allocreq);
        *pobject = &g_vtableExplo;
        return pobject;
    }
    return 0;
}
