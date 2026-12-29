// SPDX-License-Identifier: GPL-3.0-or-later
#include "job.h"

extern "C" void SetJobCompleteAseg(JOB *pjob, int oidBlot, int labelComplete, int labelClose)
{
    pjob->oidBlotComplete = oidBlot;
    pjob->labelComplete = labelComplete;
    pjob->labelClose = labelClose;
}
