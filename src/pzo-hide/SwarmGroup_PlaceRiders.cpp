// SPDX-License-Identifier: GPL-3.0-or-later
#include "types.h"
#include "pzo_hide.h"
extern "C" void SwarmGroup_LayoutBands(SWARM *, SWARMGROUP *);
struct CRV;
extern "C" f32 SMaxCrv(struct CRV *crv);
extern "C" void Swarm_SetRiderState(SWARM *, SWARMRIDER *, int);
extern "C" void SwarmGroup_PlaceRiders(SWARM *pswarm, SWARMGROUP *pgroup)
{
    int irider = 0;
    SwarmGroup_LayoutBands(pswarm, pgroup);
    float sCurve = SMaxCrv(pgroup->pcrv);
    for (SWARMRIDER *prider = (SWARMRIDER *)pgroup->dl.head; prider != 0; prider = (SWARMRIDER *)prider->dle.next) {
        prider->state = SWARMRIDERSTATE_Nil;
        Swarm_SetRiderState(pswarm, prider, SWARMRIDERSTATE_Ride);
        float count = (float)pgroup->alive;
        prider->v = 0;
        prider->s = (sCurve * ((float)irider + 0.5f)) / count;
        prider->hp = pgroup->hpRider;
        irider++;
    }
}
