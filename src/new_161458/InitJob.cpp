// SPDX-License-Identifier: GPL-3.0-or-later
#include "job.h"

extern "C" {
extern "C" void InitLo(LO *plo);
void InitSl(SLLIST *psllist, s32 ibLink);

void InitJob(JOB *pjob) {
    InitLo(pjob);
    pjob->tRampStart = 480.0f;
    pjob->tRampEnd = 720.0f;
    pjob->field_0x6C = -1;
    pjob->field_0x70 = -1;
    pjob->oidBlotComplete = -1;
    pjob->labelComplete = -1;
    pjob->labelClose = -1;
    InitSl(&pjob->sllist, 0x84);
}

}
