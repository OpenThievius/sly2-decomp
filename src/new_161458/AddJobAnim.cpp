/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "types.h"
#include "job.h"

extern "C" void AddJobAnim(JOB *pjob, s32 nState, s32 oid, s32 oidSel, s32 oidAnim, s32 nLevelRow) {
    s32 count;
    ANIMREC *entry;

    if (pjob->disabled == 0) {
        count = pjob->canim;
        if (count < 0x20) {
            pjob->canim = count + 1;
            entry = &((ANIMREC *)pjob->aanim)[count];
            entry->nLevelRow = nLevelRow;
            entry->nState = nState;
            entry->oid = oid;
            entry->oidSel = oidSel;
            entry->oidAnim = oidAnim;
            entry->fGated = 0;
        }
    }
}
