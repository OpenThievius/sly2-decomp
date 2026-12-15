// SPDX-License-Identifier: GPL-3.0-or-later
#include "alo.h"
#include "asega.h"
#include "vu0inline.h"
#include "ps2inline.h"
#include "sw.h"
struct DIRANIMENTRY {
    ASEG *paseg;
    QW direction;
    float speed;
};
struct DIRANIMS {
    DIRANIMENTRY entries[4];
    int loaded;
};
extern "C" SW B_003DD490;
extern "C" LO *PloFindSwObject_thunk(void *, int, int, LO *);
extern "C" ASEGCHN *PchnFindAseg(ASEG *, SO *, int, int);
extern "C" void LoadDirAnimSet(DIRANIMS *set, SO *scope)
{
    if (set->loaded)
        return;
    DIRANIMENTRY *entry = set->entries;
    do {
        ASEG *paseg = (ASEG *)PloFindSwObject_thunk(&B_003DD490, 4, (int)entry->paseg, scope);
        entry->paseg = paseg;
        if (paseg) {
            ASEGCHN *channel = PchnFindAseg(paseg, scope, 1, 1);
            VectorHolder duration;
            float start[4], end[4];
            channel->panim->GetValues(0.0f, 1.0f, start, 0);
            channel->panim->GetValues(paseg->tLength, 1.0f, end, 0);
            duration = VectorHolderFromMemory(paseg->tLength);
            QW direction = ScaleByReciprocalX(VectorSub(*(QW *)end, *(QW *)start), duration.m_q);
            entry->direction = direction;
            *(u32 *)&entry->speed = VectorWordX(SqrtX(SquaredLength(direction)));
        }
    } while (++entry < set->entries + 4);
    set->loaded = 1;
}
