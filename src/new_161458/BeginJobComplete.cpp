// SPDX-License-Identifier: GPL-3.0-or-later
#include "job.h"

extern "C" {
void SetJobEndSequence(JOB *pjob, s32 sequence);

void BeginJobComplete(JOB *pjob) {
    if (pjob->pblotComplete != 0) {
        SetJobEndSequence(pjob, JOBEND_Complete);
        return;
    }
    PublishJobEnd(pjob);
    AdvanceAfterJobEnd(pjob);
}

}
