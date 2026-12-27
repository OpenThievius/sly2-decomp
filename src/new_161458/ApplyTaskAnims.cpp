// SPDX-License-Identifier: GPL-3.0-or-later
#include "job.h"

extern "C" {
void func_00162250(JOB *pjob, ANIMREC *panim, s32 state, s32 fPlay);

void ApplyTaskAnims(JOB *pjob, s32 state, s32 canim, ANIMREC *aanim, s32 fPlay) {
    for (s32 ianim = 0; ianim < canim; ianim++) {
        func_00162250(pjob, &aanim[ianim], state, fPlay);
    }
}

}
