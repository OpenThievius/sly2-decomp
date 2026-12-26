#include "sly2.h"
#include "goals.h"
extern "C" void* func_00205438(void*, int);
extern "C" QW PosLoWorld(void*);
extern "C" QW func_001C1EC0(void*, QW);
extern "C" void func_0017E628(GOALFOLLOWROUTE* route)
{
    GOALJUMP* move = (GOALJUMP*)func_00205438(route->pstep, 0xAC);
    move->fTrackTarget = 1;
    char* waypoint = (char *)route->proute + (route->index * 0x20 + 0x60);
    move->posTarget = func_001C1EC0(waypoint, PosLoWorld(route->pstep));
    move->Activate();
}
