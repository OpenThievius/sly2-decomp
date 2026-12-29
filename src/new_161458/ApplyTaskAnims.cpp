// SPDX-License-Identifier: GPL-3.0-or-later
#include "job.h"

extern "C" {
void ApplyTaskSmaGoal(void *owner, ANIMREC *anim, int state, int play);

void ApplyTaskAnims(JOB *pjob, s32 state, s32 canim, ANIMREC *aanim, s32 fPlay) {
    for (s32 ianim = 0; ianim < canim; ianim++) {
        ApplyTaskSmaGoal(pjob, &aanim[ianim], state, fPlay);
    }
}

}
