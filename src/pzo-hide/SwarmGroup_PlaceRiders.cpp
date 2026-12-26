#include "types.h"
#include "pzo_hide.h"
// SPDX-License-Identifier: GPL-3.0-or-later
extern "C" void SwarmGroup_LayoutBands(SWARM *, SWARMGROUP *);
extern "C" float SMaxCrv(CRV *);
extern "C" void Swarm_SetRiderState(SWARM *, SWARMRIDER *, int);
void SwarmGroup_PlaceRiders(SWARM *pswarm, SWARMGROUP *pgroup)
{
    int irider = 0;
    SwarmGroup_LayoutBands(pswarm, pgroup);
    float sCurve = SMaxCrv(pgroup->pcrv);
    for (SWARMRIDER *prider = (SWARMRIDER *)pgroup->dl.head; prider != 0; prider = (SWARMRIDER *)prider->dle.next) {
        prider->state = -1;
        Swarm_SetRiderState(pswarm, prider, 0);
        float count = (float)pgroup->alive;
        prider->v = 0;
        prider->s = (sCurve * ((float)irider + 0.5f)) / count;
        prider->hp = pgroup->hpRider;
        irider++;
    }
}
