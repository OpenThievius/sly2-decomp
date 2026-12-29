// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
struct SW;
#include "job.h"
#include "jobmgr.h"
extern SW g_sw;
extern JOBMGR g_jobmgr;
extern "C" LO *PloFindSwObject_thunk(SW *psw, int grffso, int oid, LO *ploContext);
extern "C" void SetSwRestartTask(SW *, TASK *);
extern "C" void RestartAtTask(TASK *);
extern "C" void RequestTransition(SW *sw, void *level, int spawnId, int spawnParentId, unsigned flags, int blotId);
extern "C" void RestartAtTaskOid(void *unused, void *level, int oid)
{
    TASK *task = (TASK *)PloFindSwObject_thunk(&g_sw, 0x105, oid, 0);
    if (task) {
        SetSwRestartTask(&g_sw, task);
        RestartAtTask(task);
    } else {
        g_jobmgr.oidJob = -1;
        g_jobmgr.oidTask = -1;
        g_jobmgr.oidRestart = oid;
        RequestTransition(&g_sw, level, OID_SPAWN_DEFAULT, -1, 8, -1);
    }
}
