/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "sw.h"
#include "types.h"
extern SW g_sw;
extern "C" {

struct JOB;

s32 FIsCurrentJob(struct JOB *pjob);
void StartJob(JOB *job);
void StopJobIfCurrent(struct JOB *pjob);

void SetCurrentJob(struct JOB *pjob) {
    if (FIsCurrentJob(pjob) == 0) {
        if (g_sw.pjobCurrent != 0) {
            StopJobIfCurrent(g_sw.pjobCurrent);
        }
        StartJob(pjob);
    }
}
}
