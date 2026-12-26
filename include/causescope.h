/* SPDX-License-Identifier: GPL-3.0-or-later */
/* CAUSESCOPE, a scope that saves the cause pair of a task or a job (job.h: cause, causeArg), sets a new one and puts the old one back when
   it ends: RequestTaskState, ForceTaskState, SetTaskState, VisitTaskInOrder. C++ only. */
#ifndef SLY2_CAUSESCOPE_H
#define SLY2_CAUSESCOPE_H
#include "job.h"

struct CAUSESCOPE {
    JOB *job;
    TASK *task;
    int cause;
    int arg;
    CAUSESCOPE(TASK *target, int newCause, int newArg)
    {
        job = 0;
        task = target;
        if (target) {
            cause = task->cause;
            task->cause = newCause;
            arg = task->causeArg;
            task->causeArg = newArg;
        }
    }
    CAUSESCOPE(JOB *target, int newCause, int newArg)
    {
        job = target;
        task = 0;
        if (target) {
            cause = job->cause;
            job->cause = newCause;
            arg = job->causeArg;
            job->causeArg = newArg;
        }
    }
    ~CAUSESCOPE()
    {
        if (job) {
            job->cause = cause;
            job->causeArg = arg;
        }
        if (task) {
            task->cause = cause;
            task->causeArg = arg;
        }
    }
};
#endif
