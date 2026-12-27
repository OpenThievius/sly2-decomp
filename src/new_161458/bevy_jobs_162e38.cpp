#include "sw.h"
#include "job.h"
extern "C" {
extern SW B_003DD490;
int FSwLoadBusy(struct SW *psw);
void *PdescHubOfCurrentEpisode();
void RequestTransition(SW *sw, void *level, int spawnId, int spawnParentId, unsigned flags, int blotId);
void bevy_jobs_162e38(JOB *pjob) {
    B_003DD490.pjobPending = pjob;
    if (FSwLoadBusy(&B_003DD490) == 0 && B_003DD490.pwarpActive == 0) {
        RequestTransition(&B_003DD490, PdescHubOfCurrentEpisode(), OID_SPAWN_DEFAULT, -1, 0, -1);
    }
}
}
