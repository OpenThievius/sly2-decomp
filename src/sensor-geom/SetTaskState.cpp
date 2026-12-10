// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "alloc.h"
#include "cref.h"
#include "sw.h"
#include "gamesave.h"
#include "job.h"
/* Saves a task's or a job's cause pair, sets a new one, and puts the old one back when the scope ends (as RequestTaskState's). */
struct CAUSESCOPE {
    JOB *job;
    TASK *task;
    int cause;
    int arg;
    CAUSESCOPE(TASK *target, int newCause, int newArg)
    {
        job = 0;
        task = target;
        if (task != 0) {
            cause = task->cause;
            task->cause = newCause;
            arg = task->causeArg;
            task->causeArg = newArg;
        }
    }
    ~CAUSESCOPE()
    {
        if (job != 0) {
            job->cause = cause;
            job->causeArg = arg;
        }
        if (task != 0) {
            task->cause = cause;
            task->causeArg = arg;
        }
    }
};
class CStackFrame {
public:
    int unknown_0x0;
    CStackFrame();
    ~CStackFrame();
};
struct ACT;
extern "C" {
extern int B_002DEB28;
extern ACT B_002DEB30;
extern SAVE B_002E65E0;
extern SW B_003DD490;
void CollectTaskPrerequisites(TASK *, int, int *, TASK **);
int FTaskRunning(TASK *);
int IEpisodeCurrent(void);
int NPercentComplete(ACT *);
void NotifyJobTaskState(JOB *, TASK *);
void *PvAllocStackClearImpl__Fi(ALLOCREQ *);
void SetTaskStateCascade(TASK *, int);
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
    return PvAllocStackClearImpl__Fi(Aligned(&req));
}
/* Sets a task's state: the prerequisites (state 1, 2) or dependents (3) are set first, each under the task's cause; then the episode's
   percentage goes to the save, and a task that just became complete notifies its job or autosaves. B_002DEB28 guards against re-entry. */
extern "C" void SetTaskState(TASK *self, int state)
{
    int old = self->state;
    if (state == old) return;
    if (B_002DEB28 != 0) return;
    int mode = -1;
    B_002DEB28 = 1;
    switch (state) {
    case 0:
        break;
    case 1:
    case 2:
        mode = 2;
        break;
    case 3:
        mode = 3;
        break;
    }
    if (mode != -1) {
        CStackFrame frame;
        int ctask;
        TASK **aptask;
        ctask = 0;
        aptask = (TASK **)PvAllocStackClear(B_003DD490.ctask << 2);
        self->pending = state;
        CollectTaskPrerequisites(self, mode, &ctask, aptask);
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
            int ok = 1;
            for (int index = 0; index < self->cdep; index++) {
                if (self->adep[index]->job == 0) {
                    ok = 0;
                    break;
                }
            }
            if (ok == 0) return;
        }
        TryAutosave(&B_002E65E0, 0);
    }
}
