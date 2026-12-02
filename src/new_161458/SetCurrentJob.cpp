/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "sw.h"
#include "types.h"
extern SW B_003DD490;
extern "C" {

struct JOB;

s32 FIsCurrentJob(struct JOB *pjob);
void StartJob(struct JOB *pjob);
void StopJobIfCurrent(struct JOB *pjob);

void SetCurrentJob(struct JOB *pjob) {
    if (FIsCurrentJob(pjob) == 0) {
        if (B_003DD490.pjobCurrent != 0) {
            StopJobIfCurrent(B_003DD490.pjobCurrent);
        }
        StartJob(pjob);
    }
}
}
