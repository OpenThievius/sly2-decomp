#include "sw.h"
#include "job.h"
extern "C" {
extern SW g_sw;
int FSwLoadBusy(struct SW *psw);
void *PdescHubOfCurrentEpisode();
void RequestTransition(SW *sw, void *level, int spawnId, int spawnParentId, unsigned flags, int blotId);
void bevy_jobs_162e38(JOB *pjob) {
    g_sw.pjobPending = pjob;
    if (FSwLoadBusy(&g_sw) == 0 && g_sw.pwarpActive == 0) {
        RequestTransition(&g_sw, PdescHubOfCurrentEpisode(), OID_SPAWN_DEFAULT, -1, 0, -1);
    }
}
}
