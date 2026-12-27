#include "sly2.h"
#include "pzo_hide.h"
struct SO;
extern "C" void UpdateSoBounds(SO *pso);
struct CRV;
extern "C" void GetCrvBounds(CRV *pcrv, QW *pposMin, QW *pposMax);
extern "C" void ExtendSoBounds(void*, QW, float);
extern "C" void Swarm_UpdateBounds(SWARM* swarm)
{
    UpdateSoBounds(swarm);
    for (int i = 0; i < swarm->cgroup; i++) {
        SWARMGROUP* group = &swarm->agroup[i];
        QW posMin;
        QW posMax;
        GetCrvBounds(group->pcrv, &posMin, &posMax);
        ExtendSoBounds(swarm, posMin, group->gap);
        ExtendSoBounds(swarm, posMax, group->gap);
    }
}
