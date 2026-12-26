#include "sly2.h"
#include "so.h"
#include "phys.h"
extern QW g_2a2dd0;
QW GetSoDvGravity(SO *pso)
{
    if (!pso->pphys) return g_2a2dd0;
    return pso->pphys->dvGravity;
}
