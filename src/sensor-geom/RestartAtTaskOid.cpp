// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
struct SW;
#include "job.h"
#include "jobmgr.h"
extern SW B_003DD490;
extern JOBMGR B_002DEB30;
extern "C" TASK *PloFindSwObject_thunk(SW *, int, int, int);
extern "C" void SetSwRestartTask(SW *, TASK *);
extern "C" void RestartAtTask(TASK *);
extern "C" void RequestTransition(SW *sw, void *level, int spawnId, int spawnParentId, unsigned flags, int blotId);
extern "C" void RestartAtTaskOid(void *unused, void *level, int oid)
{
    TASK *task = PloFindSwObject_thunk(&B_003DD490, 0x105, oid, 0);
    if (task) {
        SetSwRestartTask(&B_003DD490, task);
        RestartAtTask(task);
    } else {
        B_002DEB30.oidJob = -1;
        B_002DEB30.oidTask = -1;
        B_002DEB30.oidRestart = oid;
        RequestTransition(&B_003DD490, level, OID_SPAWN_DEFAULT, -1, 8, -1);
    }
}
