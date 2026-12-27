// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "alloc.h"
#include "cref.h"
#include "sw.h"
#include "gamesave.h"
#include "job.h"
#include "causescope.h"
#include "cstackframe.h"
#include "jobmgr.h"
extern "C" {
extern int B_002DEB28;
extern JOBMGR B_002DEB30;
extern SAVE B_002E65E0;
extern SW B_003DD490;
void CollectTaskPrerequisites(TASK *, int, int *, TASK **);
int FTaskRunning(TASK *);
int IEpisodeCurrent(void);
int NPercentComplete(void *pgame);
void NotifyJobTaskState(struct JOB *pjob, struct TASK *ptask);
void *AllocateZeroedBackMemory(ALLOCREQ *);
void TryAutosave(SAVE *, int);
}
static inline ALLOCREQ *Aligned(ALLOCREQ *request)
{
    request->cbAlign = 0x10;
    return request;
}
static inline void *PvAllocStackClear(int cb)
{
    ALLOCREQ req;
    req.cb = cb;
    return AllocateZeroedBackMemory(Aligned(&req));
}
/* Sets a task's state. Going to 1, 2 or 3 first raises the prerequisites that are behind, each under this task's cause; then the task and
   its dependents are updated, the episode's percentage goes to the save, and a task that just became complete notifies its job or may
   autosave. B_002DEB28 guards against re-entry. */
extern "C" void SetTaskState(TASK *self, int state)
{
    int old = self->state;
    if (state == old) return;
    if (B_002DEB28 != 0) return;
    int statePrerequisite = -1;
    B_002DEB28 = 1;
    switch (state) {
    case 0:
        break;
    case 1:
    case 2:
        statePrerequisite = 2;
        break;
    case 3:
        statePrerequisite = 3;
        break;
    }
    if (statePrerequisite != -1) {
        CStackFrame frame;
        int ctask = 0;
        TASK **aptask = (TASK **)PvAllocStackClear(B_003DD490.ctask << 2);
        self->pending = state;
        CollectTaskPrerequisites(self, statePrerequisite, &ctask, aptask);
        for (int index = 0; index < ctask; index++) {
            TASK *task = aptask[index];
            CAUSESCOPE scope(task, self->cause, self->causeArg);
            SetTaskStateCascade(task, task->pending);
        }
        for (int index = 0; index < ctask; index++) {
            aptask[index]->pending = -1;
        }
        self->pending = -1;
    }
    SetTaskStateCascade(self, state);
    B_002DEB28 = 0;
    unsigned episode = IEpisodeCurrent();
    if (episode < 9) {
        SAVEPATH *path = B_003DD490.apsavepathEpisodePercent[episode];
        if (path != 0)
            B_003D4A60.SetInt(path, NPercentComplete(&B_002DEB30));
    }
    if (FTaskRunning(self) != 0 && old != -1 && old < 2 && self->state >= 2) {
        if (self->job != 0) {
            NotifyJobTaskState(self->job, self);
            if (self->job != 0) return;
        }
        if (self->cprereq != 0) {
            int allHaveJob = 1;
            for (int index = 0; index < self->cdep; index++) {
                if (self->adep[index]->job == 0) {
                    allHaveJob = 0;
                    break;
                }
            }
            if (allHaveJob == 0) return;
        }
        TryAutosave(&B_002E65E0, 0);
    }
}
