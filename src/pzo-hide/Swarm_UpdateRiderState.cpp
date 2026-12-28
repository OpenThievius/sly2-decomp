#include "sly2.h"
#include "clock.h"
#include "pzo_hide.h"
extern "C" float D_FLT_002BE884;
extern "C" void Swarm_SetRiderState(SWARM *swarm, SWARMRIDER *rider, int state);

extern "C" void Swarm_UpdateRiderState(SWARM *pswarm, void *prider)
{
    SWARMRIDER *rider = (SWARMRIDER *)prider;
    int state;
    do {
        state = rider->state;
        if (state == SWARMRIDERSTATE_Hit) {
            if (g_2dded0.t - rider->tState > D_FLT_002BE884)
                Swarm_SetRiderState(pswarm, rider, SWARMRIDERSTATE_Ride);
        }
    } while (rider->state != state);
}
