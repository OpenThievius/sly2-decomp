/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "sw.h"
#include "job.h"
extern SW B_003DD490;
extern "C" {

void RestartAtTask(struct TASK *ptask);

void bevy_jobs_162df8(struct JOB *pjob) {
    if (B_003DD490.ptaskRestart != 0) {
        RestartAtTask(B_003DD490.ptaskRestart);
        return;
    }
    RestartAtTask(pjob->ptaskStart);
}
}
