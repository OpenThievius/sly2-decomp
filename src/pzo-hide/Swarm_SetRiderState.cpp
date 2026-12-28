// SPDX-License-Identifier: GPL-3.0-or-later
#include "pzo_hide.h"
struct JOBMGR;

extern "C" void RemoveDlEntry(DL *pdl, void *pv);
extern "C" void AppendDlEntry(DL *pdl, void *pv);
extern "C" void bevy_camera_follow_activity(JOBMGR *mgr, int event, void *arg);
extern "C" char g_jobmgr[];

extern "C" void Swarm_SetRiderState(SWARM *swarm, SWARMRIDER *rider, int state)
{
    if (state != rider->state) {
        rider->state = state;
        rider->tState = g_2dded0.t;
        if (state == SWARMRIDERSTATE_Dead) {
            SWARMGROUP *group = rider->group;
            group->alive--;
            RemoveDlEntry(&group->dl, rider);
            AppendDlEntry(&swarm->dlDead, rider);
            if (group->alive == 0)
                bevy_camera_follow_activity((JOBMGR *)g_jobmgr, 0x3A, swarm);
            SwarmGroup_LayoutBands(swarm, group);
        }
    }
}
