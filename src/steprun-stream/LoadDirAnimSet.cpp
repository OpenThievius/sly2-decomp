// SPDX-License-Identifier: GPL-3.0-or-later
#include "sly2.h"
#include "alo.h"
#include "asega.h"
#include "vu0inline.h"
#include "ps2inline.h"
#include "sw.h"
#include "diranim.h"
extern "C" SW B_003DD490;
extern "C" LO *PloFindSwObject_thunk(void *, int, int, LO *);
extern "C" ASEGCHN *PchnFindAseg(ASEG *, SO *, int, int);
extern "C" void LoadDirAnimSet(DIRANIMS *set, SO *scope)
{
    if (set->fLoaded)
        return;
    for (u32 index = 0; index < 4; index++) {
        DIRCHOICE *entry = &set->achoice[index];
        ASEG *paseg = (ASEG *)PloFindSwObject_thunk(&B_003DD490, 4, entry->oid, scope);
        entry->paseg = paseg;
        if (paseg) {
            ASEGCHN *channel = PchnFindAseg(paseg, scope, 1, 1);
            VectorHolder duration;
            VECTOR start, end;
            channel->panim->GetValues(0.0f, 1.0f, &start.x, 0);
            channel->panim->GetValues(paseg->tLength, 1.0f, &end.x, 0);
            duration = VectorHolderFromMemory(paseg->tLength);
            QW direction = ScaleByReciprocalX(VectorSub(*(QW *)&end, *(QW *)&start), duration.m_q);
            entry->direction = direction;
            *(u32 *)&entry->speed = VectorWordX(SqrtX(DotProduct(direction, direction)));
        }
    }
    set->fLoaded = 1;
}
