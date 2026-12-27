// SPDX-License-Identifier: GPL-3.0-or-later
#include "job.h"

extern "C" {
void AddTaskAnim(TASK *task, s32 nState, s32 oid, s32 oidSel, s32 oidAnim, s32 fGated, s32 nLevelRow) {
    if (task->field_0x50 == 0) {
        s32 canim = task->canim;
        if (canim < JOB_ENTRY_MAX) {
            task->canim = canim + 1;
            ANIMREC *anim = &task->aanim[canim];
            anim->nState = nState;
            anim->oid = oid;
            anim->oidSel = oidSel;
            anim->oidAnim = oidAnim;
            anim->fGated = fGated;
            anim->nLevelRow = nLevelRow;
        }
    }
}
}
